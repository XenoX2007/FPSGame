// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShooterBulletCounterUI.generated.h"

class UTextBlock;

/**
 *  Simple bullet counter UI widget for a first person shooter game
 */
UCLASS(abstract)
class TTT_API UShooterBulletCounterUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	/** Subscribes to the GameMode's countdown when the widget is added to the viewport */
	virtual void NativeConstruct() override;

	/** Shows the remaining time, rounded up to whole seconds */
	UFUNCTION()
	void HandleTimerUpdated(float RemainingTime);

	/** Allows Blueprint to update sub-widgets with the new bullet count */
	UFUNCTION(BlueprintImplementableEvent, Category="Shooter", meta=(DisplayName = "UpdateBulletCounter"))
	void BP_UpdateBulletCounter(int32 MagazineSize, int32 BulletCount);

	/** Allows Blueprint to update sub-widgets with the new life total and play a damage effect on the HUD */
	UFUNCTION(BlueprintImplementableEvent, Category="Shooter", meta=(DisplayName = "Damaged"))
	void BP_Damaged(float LifePercent);
	
	/** Allows Blueprint to update the armour bar (0..1) when armour changes */
	UFUNCTION(BlueprintImplementableEvent, Category="Shooter", meta=(DisplayName = "ArmourDamaged"))
	void BP_ArmourDamaged(float ArmourPercent);

protected:
	/** Countdown text; the Blueprint widget must contain a Text Block named TimerText. Readable in the graph for styling (e.g. low-time colour). */
	UPROPERTY(BlueprintReadOnly, Category = "Timer", meta = (BindWidget))
	TObjectPtr<UTextBlock> TimerText;
};


