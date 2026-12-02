// Armour that soaks up part of incoming damage before it reaches health; refilled by shield pickups.

#include "ShooterArmourComponent.h"

UShooterArmourComponent::UShooterArmourComponent()
{
	// Event-driven: armour only changes on damage or pickup, never per frame
	PrimaryComponentTick.bCanEverTick = false;
}

void UShooterArmourComponent::BeginPlay()
{
	Super::BeginPlay();

	// Blueprint defaults (MaxArmour/StartingArmour) are applied after the constructor, so read them here
	CurrentArmour = FMath::Clamp(StartingArmour, 0.0f, MaxArmour);
	OnArmourChanged.Broadcast(CurrentArmour, MaxArmour);
}

void UShooterArmourComponent::AddArmour(float Amount)
{
	CurrentArmour = FMath::Clamp(CurrentArmour + Amount, 0.0f, MaxArmour);
	OnArmourChanged.Broadcast(CurrentArmour, MaxArmour);
}

float UShooterArmourComponent::MitigateDamage(float IncomingDamage)
{
	// No armour left: all damage goes to health
	if (CurrentArmour <= 0.0f)
	{
		return IncomingDamage;
	}

	// Armour takes its share, health takes the rest
	const float DamageToArmour = IncomingDamage * DamageAbsorption;
	float RemainingDamage = IncomingDamage - DamageToArmour;

	if (CurrentArmour >= DamageToArmour)
	{
		CurrentArmour -= DamageToArmour;
	}
	else
	{
		// Armour breaks: the part it could not absorb also goes to health
		RemainingDamage += DamageToArmour - CurrentArmour;
		CurrentArmour = 0.0f;
	}

	OnArmourChanged.Broadcast(CurrentArmour, MaxArmour);
	return RemainingDamage;
}
