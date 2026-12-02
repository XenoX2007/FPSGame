// Test helper: records AFPSGameMode::OnLowTimeWarning broadcasts.
// Dynamic delegates can only bind to a UFUNCTION on a UObject, so tests need this small class.
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "TimerTestRecorder.generated.h"

UCLASS(Transient)
class UTimerTestRecorder : public UObject
{
	GENERATED_BODY()

public:
	TArray<float> Values;

	UFUNCTION()
	void Record(float RemainingTime) { Values.Add(RemainingTime); }
};
