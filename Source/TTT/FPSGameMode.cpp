// Time-attack rules: countdown, collectible count, win/loss and the Pre-Game / In-Game / Post-Game phases.

#include "FPSGameMode.h"

#include "TTT.h"
#include "EngineUtils.h"
#include "CollectiblePickup.h"
#include "ShooterCharacter.h"
#include "Kismet/GameplayStatics.h"

AFPSGameMode::AFPSGameMode()
{
	// Single source of truth: start value comes from GameDuration (re-applied in BeginPlay for Blueprint overrides)
	RemainingTime = GameDuration;
}

void AFPSGameMode::BeginPlay()
{
	Super::BeginPlay();
	RemainingTime = GameDuration;
	OnTimerUpdated.Broadcast(RemainingTime);
	// Countdown no longer starts here: it waits for StartGameMatch() (Start button)

	// Count the win-condition collectibles and listen to each of them
	TotalCollectibles = 0;
	CollectedCount = 0;
	for (TActorIterator<ACollectiblePickup> It(GetWorld()); It; ++It)
	{
		It->OnCollected.AddUniqueDynamic(this, &AFPSGameMode::HandleCollectibleCollected);
		++TotalCollectibles;
	}
	OnCollectibleProgress.Broadcast(CollectedCount, TotalCollectibles);
}

void AFPSGameMode::HandleCollectibleCollected(ACollectiblePickup* Pickup)
{
	// Collecting after the round ended (win or loss) changes nothing
	if (CurrentPhase == EGamePhase::PostGame)
	{
		return;
	}

	++CollectedCount;
	OnCollectibleProgress.Broadcast(CollectedCount, TotalCollectibles);

	if (CollectedCount >= TotalCollectibles)
	{
		HandleGameWin();
	}
}

void AFPSGameMode::HandleGameWin()
{
	// Set the result before the phase change so phase listeners can read it
	bPlayerWon = true;
	GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
	SetGamePhase(EGamePhase::PostGame);

	OnGameWon.Broadcast();

	SchedulePauseAfterRoundEnd();
}

void AFPSGameMode::SchedulePauseAfterRoundEnd()
{
	// Pausing stops every world sound and effect, so wait until the death/win cues have played
	if (EndPauseDelay > 0.0f)
	{
		GetWorldTimerManager().SetTimer(EndPauseTimerHandle, this, &AFPSGameMode::PauseGame, EndPauseDelay, false);
	}
	else
	{
		PauseGame();
	}
}

void AFPSGameMode::PauseGame()
{
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->SetPause(true);
	}
}

void AFPSGameMode::SetPlayerDefaults(APawn* PlayerPawn)
{
	Super::SetPlayerDefaults(PlayerPawn);

	// Observer: the character only broadcasts that it died, the GameMode decides what that means
	if (AShooterCharacter* Player = Cast<AShooterCharacter>(PlayerPawn))
	{
		Player->OnDeath.AddUniqueDynamic(this, &AFPSGameMode::HandlePlayerDeath);
	}
}

void AFPSGameMode::HandlePlayerDeath(AShooterCharacter* DeadCharacter)
{
	// Dying after the round already ended (e.g. after a win) changes nothing
	if (CurrentPhase == EGamePhase::PostGame)
	{
		return;
	}

	bPlayerDied = true;
	HandleGameLoss();
}

bool AFPSGameMode::IsEndPausePending() const
{
	// TimerExists also covers a timer set this frame (still "pending" in the timer manager)
	return GetWorldTimerManager().TimerExists(EndPauseTimerHandle);
}

void AFPSGameMode::RestartRound()
{
	// Reloading the level resets every actor (timer, pickups, enemies, player) to its placed state
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

bool AFPSGameMode::ReadyToStartMatch_Implementation()
{
	// Call the parent's _Implementation directly (Super::ReadyToStartMatch() would re-dispatch the native event)
	return bManualStartRequested && Super::ReadyToStartMatch_Implementation();
}

void AFPSGameMode::StartGameMatch()
{
	// Start only works from Pre-Game: ignores repeated presses and presses after the round ended
	if (CurrentPhase != EGamePhase::PreGame)
	{
		return;
	}

	bManualStartRequested = true;
	SetGamePhase(EGamePhase::InGame);

	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &AFPSGameMode::UpdateTimer, 1.0f, true);
	OnMatchStarted.Broadcast();
}

void AFPSGameMode::SetGamePhase(EGamePhase NewPhase)
{
	if (NewPhase == CurrentPhase)
	{
		return;
	}

	CurrentPhase = NewPhase;
	bIsRoundOver = (NewPhase == EGamePhase::PostGame);

	// Keep the engine's MatchState in step (guarded: a bare test world has no GameSession / StartPlay)
	if (NewPhase == EGamePhase::InGame && GetMatchState() == MatchState::WaitingToStart)
	{
		StartMatch();
	}
	else if (NewPhase == EGamePhase::PostGame && IsMatchInProgress())
	{
		EndMatch();
	}

	OnGamePhaseChanged.Broadcast(NewPhase);
}

void AFPSGameMode::UpdateTimer()
{
	if (RemainingTime > 0.0f)
	{
		// Clamp so a fractional GameDuration (e.g. 2.5) never broadcasts a negative time
		RemainingTime = FMath::Max(RemainingTime - 1.0f, 0.0f);
		// Observer: the HUD listens and redraws the countdown
		OnTimerUpdated.Broadcast(RemainingTime);

		// The rule "time is nearly up" lives here; the HUD only decides how the warning looks/sounds
		if (RemainingTime > 0.0f && RemainingTime <= LowTimeThreshold)
		{
			OnLowTimeWarning.Broadcast(RemainingTime);
		}

		if (RemainingTime <= 0.0f)
		{
			// HandleGameLoss also clears the countdown timer
			HandleGameLoss();
		}
	}
}

void AFPSGameMode::HandleGameLoss()
{
	// Only one result per round (a win may already have ended it)
	if (CurrentPhase == EGamePhase::PostGame)
	{
		return;
	}

	GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
	SetGamePhase(EGamePhase::PostGame);
	UE_LOG(LogTTT, Log, TEXT("Game Over - %s"), bPlayerDied ? TEXT("player died") : TEXT("time ran out"));
	OnGameLost.Broadcast();

	SchedulePauseAfterRoundEnd();
}
