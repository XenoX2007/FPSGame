// Shared helper for tests that spawn the bare C++ AEnemyCharacter (no Blueprint child).

#pragma once

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_AUTOMATION_TESTS

namespace TTTEnemyTestUtils
{
	/**
	 * The template constructor attaches the camera to the "head" socket of FirstPersonMesh.
	 * The bare C++ enemy has no skeletal mesh (MyEnemyCharacter assigns it in Blueprint), so the
	 * engine warns "No SkeletalMesh for Component". Known test-only noise, not a gameplay bug.
	 * Occurrences = 0: must appear at least once, so this line fails loudly if the cause goes away.
	 */
	inline void ExpectBareEnemyMeshWarning(FAutomationTestBase& Test)
	{
		Test.AddExpectedMessagePlain(TEXT("No SkeletalMesh for Component"), ELogVerbosity::Warning,
			EAutomationExpectedMessageFlags::Contains, 0);
	}
}

#endif // WITH_AUTOMATION_TESTS
