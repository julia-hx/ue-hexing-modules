// written by @julia.hx - published under MIT license

#pragma once

#include "HexingToken.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingMessageToken.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnMessageSignature, UHexingMessageToken* /* Token */, const FString& /* Message */);

// Token for a Hexing Message Event with a single FString value.
// Can be used for commands, simple string messages, or JSON objects.
// Any IHexingMessageListener can receive Messages.
// If bound to a UObject, only that object can broadcast the Message.
UCLASS(BlueprintType)
class HEXINGCORE_API UHexingMessageToken : public UHexingToken
{
	GENERATED_BODY()

public:
	// Set the content of the Message to be broadcast via this Token.
	// Pass SetterObject to check whether this Token is bound to it.
	// Unbound Token can be set from anywhere.
	UFUNCTION(BlueprintCallable, Category = "HexingMessageToken")
	void Set(const FString& Message, UObject* SetterObject)
	{
		if (!CanManipulateFrom(SetterObject)) { return; }
		Value = Message;
	}
	
	// Read content of this Message.
	UFUNCTION(BlueprintCallable, Category = "HexingMessageToken")
	FString Read() const { return Value; }

	// Broadcast this Message if possible from Broadcaster.
	// Using HexingCore->BroadcastMessage() directly is slightly faster.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPulse"))
	void Broadcast(UObject* Broadcaster)
	{
		if (!CanManipulateFrom(Broadcaster)) { return; }
		UHexingCoreSubsystem* HexingCore = Broadcaster->GetWorld()->GetSubsystem<UHexingCoreSubsystem>();
		HexingCore->BroadcastMessage(this, Broadcaster);
	}

	// Use this to receive Messages from C++.
	// BPs use IMessageListener interface.
	FOnMessageSignature OnMessageDelegate;

	// Reset Message Value to default.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	void Reset() { Value = ""; }
	
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingMessageToken")
	FString Value = "";
};
