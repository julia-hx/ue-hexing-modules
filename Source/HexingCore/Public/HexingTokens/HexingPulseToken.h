// written by @julia.hx - published under MIT license

#pragma once

#include "HexingToken.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingPulseToken.generated.h"

DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnPulseSignature, UHexingPulseToken* /* Token */, float /* Scalar */, FVector /* Signal */);

// Token for a Hexing Pulse Event that contains discrete Scalar and Signal values.
// Any IHexingPulseListener can receive Pulses.
// If bound to a UObject, only that object can broadcast the Pulse.
UCLASS(BlueprintType)
class HEXINGCORE_API UHexingPulseToken : public UHexingToken
{
	GENERATED_BODY()

public:
	// Set Pulse Signal and Scalar Values.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPulse"))
	void Set(const float PulseScalar, const FVector PulseSignal, UObject* SetterObject)
	{
		if(!CanManipulateFrom(SetterObject)) { return; }

		Scalar = PulseScalar;
		Signal = PulseSignal;
	}

	// Reset Pulse Values to default.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPulse"))
	void Reset()
	{
		Scalar = 0.0f;
		Signal = FVector::ZeroVector;
	}

	// Broadcast this Pulse if possible from Broadcaster.
	// Using HexingCore->BroadcastPulse() directly is slightly faster.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPulse"))
	void Broadcast(UObject* Broadcaster)
	{
		if(!CanManipulateFrom(Broadcaster)) { return; }
		UHexingCoreSubsystem* HexingCore = Broadcaster->GetWorld()->GetSubsystem<UHexingCoreSubsystem>();
		HexingCore->BroadcastPulse(this, Broadcaster);
	}

	// Use this to receive pulses from C++.
	// BPs use IPulseListener interface.
	FOnPulseSignature OnPulseDelegate;

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, meta = (Category = "HexingPulse"))
	float Scalar = 0.0f;
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, meta = (Category = "HexingPulse"))
	FVector Signal = FVector::ZeroVector;
};
