// Armour that soaks up part of incoming damage before it reaches health; refilled by shield pickups.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ShooterArmourComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FArmourChangedDelegate, float, CurrentArmour, float, MaxArmour);

/**
 * Holds an actor's armour. The owner passes incoming damage through MitigateDamage()
 * and applies only what is returned to its health.
 */
UCLASS(ClassGroup = (TTT), meta = (BlueprintSpawnableComponent))
class TTT_API UShooterArmourComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UShooterArmourComponent();

	/** Fired whenever armour changes (damage or pickup). Bind this in the HUD to update the armour bar. */
	UPROPERTY(BlueprintAssignable, Category = "Armour|Events")
	FArmourChangedDelegate OnArmourChanged;

	/** Absorbs part of IncomingDamage with armour and returns the damage left over for health. */
	UFUNCTION(BlueprintCallable, Category = "Armour")
	float MitigateDamage(float IncomingDamage);

	/** Adds armour, clamped to MaxArmour. */
	UFUNCTION(BlueprintCallable, Category = "Armour")
	void AddArmour(float Amount);

	UFUNCTION(BlueprintPure, Category = "Armour")
	float GetCurrentArmour() const { return CurrentArmour; }

	UFUNCTION(BlueprintPure, Category = "Armour")
	float GetMaxArmour() const { return MaxArmour; }

	UFUNCTION(BlueprintPure, Category = "Armour")
	bool IsArmourFull() const { return CurrentArmour >= MaxArmour; }

protected:
	virtual void BeginPlay() override;

	/** Highest armour the player can have. Shield pickups cannot go above this. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Armour", meta = (ClampMin = 1))
	float MaxArmour = 100.0f;

	/** Armour at BeginPlay (clamped to MaxArmour). Lower it to make shield pickups matter. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Armour", meta = (ClampMin = 0))
	float StartingArmour = 100.0f;

	/** Armour left right now (runtime only). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Armour")
	float CurrentArmour = 0.0f;

	/** Share of incoming damage the armour soaks up (0.5 = half). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Armour", meta = (ClampMin = 0, ClampMax = 1))
	float DamageAbsorption = 0.5f;
};
