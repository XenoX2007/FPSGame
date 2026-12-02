// Copyright Epic Games, Inc. All Rights Reserved.


#include "ShooterBulletCounterUI.h"
#include "Components/TextBlock.h"
#include "FPSGameMode.h"
#include "Kismet/GameplayStatics.h"

void UShooterBulletCounterUI::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (AFPSGameMode* GameMode = Cast<AFPSGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		// Unique: NativeConstruct runs again if the widget is re-added to the viewport
		GameMode->OnTimerUpdated.AddUniqueDynamic(this, &UShooterBulletCounterUI::HandleTimerUpdated);

		// Show the current value straight away instead of waiting for the next tick
		HandleTimerUpdated(GameMode->RemainingTime);
	}
}

void UShooterBulletCounterUI::HandleTimerUpdated(float RemainingTime)
{
	if (TimerText)
	{
		TimerText->SetText(FText::FromString(FString::FromInt(FMath::CeilToInt(RemainingTime))));
	}
}
