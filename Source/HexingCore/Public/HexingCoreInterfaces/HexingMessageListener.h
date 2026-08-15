// written by @julia.hx - published under MIT license

#pragma once

#include <UObject/Interface.h>
#include "HexingTokens/HexingMessageToken.h"
#include "HexingMessageListener.generated.h"

// Use to receive OnMessage events for a HexingMessageToken.
UINTERFACE(MinimalAPI, Blueprintable)
class UHexingMessageListener : public UInterface
{
	GENERATED_BODY()
};

class IHexingMessageListener
{
	GENERATED_BODY()

public:
	// Use this to receive Message in BP.
	// If registered to several Message Tokens, they will all call this same Event.
	// Compare Tokens to differentiate.
	UFUNCTION(BlueprintImplementableEvent, Category = "HexingMessageListener", meta = (DisplayName = "OnHexingMessage"))
	void OnHexingMessage(const UHexingMessageToken* Token, const FString& Message);
};
