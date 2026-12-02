// Enemy that the Behaviour Tree moves and fires; health lives in a UHealthComponent.

#pragma once

#include "CoreMinimal.h"
#include "ShooterWeaponHolder.h"
#include "TTTCharacter.h"
#include "EnemyCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSimplePawnDeathDelegate);

class AShooterWeapon;
class UHealthComponent;

/**
 * AI-controlled enemy. Reuses the Variant_Shooter weapon through IShooterWeaponHolder,
 * dies when its HealthComponent reaches 0 and tells listeners (spawner) through OnPawnDeath.
 */
UCLASS()
class TTT_API AEnemyCharacter : public ATTTCharacter, public IShooterWeaponHolder
{
	GENERATED_BODY()

public:
	AEnemyCharacter();

	/** Health of the enemy (set Max Health on this component). The enemy dies when it reaches 0. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> HealthComponent;

	/** Weapon Blueprint the enemy spawns holding (attached to the HandGrip_R socket). */
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<AShooterWeapon> WeaponClass;

	/** With no target, the enemy aims at a point this far straight ahead. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = 0, Units = "cm"))
	float DefaultAimDistance = 1000.0f;

	/** Fired once when HP reaches zero, just before the enemy is destroyed (the spawner listens to respawn). */
	UPROPERTY(BlueprintAssignable, Category = "Damage|Events")
	FSimplePawnDeathDelegate OnPawnDeath;

	// Starts shooting at ActorToShoot (called by the Shoot BT task)
	void StartFiring(AActor* ActorToShoot);

	// Stops shooting and forgets the target (target lost, task aborted or death)
	void StopFiring();

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	//~Begin IShooterWeaponHolder interface

	/** Attaches the weapon to the HandGrip_R socket */
	virtual void AttachWeaponMeshes(AShooterWeapon* WeaponToAttach) override;

	/** Calculates and returns the aim location for the weapon */
	virtual FVector GetWeaponTargetLocation() override;

	/** Semi-auto weapons fire one shot per StartFiring; re-trigger while we still have a target */
	virtual void OnSemiWeaponRefire() override;

	// Not needed by an AI enemy (no animation montage, recoil, HUD or inventory)
	virtual void PlayFiringMontage(UAnimMontage* Montage) override {}
	virtual void AddWeaponRecoil(float Recoil) override {}
	virtual void UpdateWeaponHUD(int32 CurrentAmmo, int32 MagazineSize) override {}
	virtual void AddWeaponClass(const TSubclassOf<AShooterWeapon>& InWeaponClass) override {}
	virtual void OnWeaponActivated(AShooterWeapon* InWeapon) override {}
	virtual void OnWeaponDeactivated(AShooterWeapon* InWeapon) override {}

	//~End IShooterWeaponHolder interface

protected:
	// Spawns and attaches WeaponClass
	virtual void BeginPlay() override;

	// Binds to the HealthComponent before BeginPlay
	virtual void PostInitializeComponents() override;

	// HealthComponent reached 0
	UFUNCTION()
	void HandleHealthDepleted(AActor* DeadActor);

	void Die();

private:
	/** Weapon spawned from WeaponClass (it destroys itself when this enemy is destroyed) */
	UPROPERTY()
	TObjectPtr<AShooterWeapon> Weapon;

	/** Actor currently being shot at; null when the enemy has no target */
	UPROPERTY()
	TObjectPtr<AActor> CurrentAimTarget;
};
