// written by @julia.hx - published under MIT license

#pragma once

#include <Subsystems/WorldSubsystem.h>
#include <Misc/Build.h>
#include "HexingDebugSubsystem.generated.h"

#define HEXING_DEBUG (1 && !UE_BUILD_TEST && !UE_BUILD_SHIPPING)

#if HEXING_DEBUG
DECLARE_LOG_CATEGORY_EXTERN(LogHexing, Log, All);
#endif

// Debugging functions for AudioVisual Hexing.
UCLASS(meta = (DisplayName = "HexingDebug"))
class HEXINGCORE_API UHexingDebugSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// Print a Hexing Debug Message
	UFUNCTION(BlueprintCallable, Category = "HexingDebug")
	void LogMessage(FString Message);
	// Print a Hexing Debug Warning
	UFUNCTION(BlueprintCallable, Category = "HexingDebug")
	void LogWarning(FString Warning);
	// Print a Hexing Debug Error
	UFUNCTION(BlueprintCallable, Category = "HexingDebug")
	void LogError(FString Error);
	// Print a status update for a UObject
	UFUNCTION(BlueprintCallable, Category = "HexingDebug")
	void LogObjectStatus(UObject* Object, FString StatusMessage, bool bIsWarning = false);

	static void OnCVarVerboseChange(int32 Value);
	static bool bLogVerbose;
};
