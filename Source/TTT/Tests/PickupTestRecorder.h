// Test helper: records APickupBase::OnPickedUp broadcasts.
// Dynamic delegates can only bind to a UFUNCTION on a UObject, so tests need this small class.
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PickupBase.h"
#include "PickupTestRecorder.generated.h"

UCLASS(Transient)
class UPickupTestRecorder : public UObject
{
	GENERATED_BODY()

public:
	int32 Count = 0;
	TObjectPtr<APickupBase> LastPickup;
	TObjectPtr<AActor> LastCollector;

	UFUNCTION()
	void Record(APickupBase* Pickup, AActor* Collector)
	{
		++Count;
		LastPickup = Pickup;
		LastCollector = Collector;
	}
};
