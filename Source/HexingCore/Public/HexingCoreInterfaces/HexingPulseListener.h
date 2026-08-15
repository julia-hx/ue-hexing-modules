// written by @julia.hx - published under MIT license

#pragma once

#include <UObject/Interface.h>
#include "HexingTokens/HexingPulseToken.h"
#include "HexingPulseListener.generated.h"

// Use to receive OnPulse events for a HexingPulseToken.
UINTERFACE(MinimalAPI, Blueprintable)
class UHexingPulseListener : public UInterface
{
	GENERATED_BODY()
};

class IHexingPulseListener
{
	GENERATED_BODY()

public:
	// Use this to react to a Pulse in BP.
	// If registered to several Pulse Tokens, they will all call this same Event.
	// Compare Tokens to differentiate.
	UFUNCTION(BlueprintImplementableEvent, Category = "HexingPulseListener", meta = (DisplayName = "OnHexingPulse"))
	void OnHexingPulse(const UHexingPulseToken* Token, const float Scalar, const FVector& Signal);
};
