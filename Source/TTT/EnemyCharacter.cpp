// Enemy that the Behaviour Tree moves and fires; health lives in a UHealthComponent.

#include "EnemyCharacter.h"

#include "ShooterWeapon.h"
#include "HealthComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AEnemyCharacter::AEnemyCharacter()
{
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	// Movement, AI and shooting are driven by components, the Behaviour Tree and weapon timers: no per-frame C++ work
	PrimaryActorTick.bCanEverTick = false;

	// Same component the player uses (default Max Health 100)
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void AEnemyCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	HealthComponent->OnHealthDepleted.AddUniqueDynamic(this, &AEnemyCharacter::HandleHealthDepleted);
}

void AEnemyCharacter::HandleHealthDepleted(AActor* DeadActor)
{
	Die();
}

void AEnemyCharacter::StartFiring(AActor* ActorToShoot)
{
	CurrentAimTarget = ActorToShoot;
	if (Weapon)
	{
		Weapon->StartFiring();
	}
}

void AEnemyCharacter::StopFiring()
{
	CurrentAimTarget = nullptr;
	if (Weapon)
	{
		Weapon->StopFiring();
	}
}

void AEnemyCharacter::OnSemiWeaponRefire()
{
	// Keep shooting until StopFiring clears the target
	if (Weapon && IsValid(CurrentAimTarget))
	{
		Weapon->StartFiring();
	}
}

float AEnemyCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
                                  class AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	// At 0 the component broadcasts OnHealthDepleted -> HandleHealthDepleted -> Die()
	return HealthComponent->ApplyDamage(ActualDamage);
}

void AEnemyCharacter::AttachWeaponMeshes(AShooterWeapon* WeaponToAttach)
{
	const FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, true);
	WeaponToAttach->AttachToActor(this, AttachmentRule);
	WeaponToAttach->GetThirdPersonMesh()->AttachToComponent(GetMesh(), AttachmentRule, FName("HandGrip_R"));
}

FVector AEnemyCharacter::GetWeaponTargetLocation()
{
	// Aim at the current target if we have one, otherwise straight ahead
	if (IsValid(CurrentAimTarget))
	{
		return CurrentAimTarget->GetActorLocation();
	}
	return GetActorLocation() + (GetActorForwardVector() * DefaultAimDistance);
}

void AEnemyCharacter::BeginPlay()
{
	// HealthComponent resets its own health in its BeginPlay (inside Super)
	Super::BeginPlay();

	if (IsValid(WeaponClass))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		// The weapon's own BeginPlay calls back AttachWeaponMeshes (IShooterWeaponHolder), so no attach here
		Weapon = GetWorld()->SpawnActor<AShooterWeapon>(WeaponClass, GetActorTransform(), SpawnParams);
	}
}

void AEnemyCharacter::Die()
{
	StopFiring();
	OnPawnDeath.Broadcast();

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCharacterMovement()->StopMovementImmediately();
	Destroy();
}
