// written by @julia.hx - published under MIT license

#pragma once

#include "HexingCoreGuiStructs.generated.h"

USTRUCT(BlueprintType)
struct FHexingEventGuiData
{
	GENERATED_BODY()

	// Show Details panel for this Event
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingEventGuiData")
	bool bShowDetails = false;
	// Will be set to 1.0 when a new broadcast of this Event is received. 
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingEventGuiData")
	float BroadcastFreshness = 0.0f;
};
