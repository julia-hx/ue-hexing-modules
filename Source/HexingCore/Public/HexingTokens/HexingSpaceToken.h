// written by @julia.hx - published under MIT license

#pragma once

#include "HexingToken.h"
#include "HexingCoreDatatypes/HexingCoreEnums.h"
#include "HexingSpaceToken.generated.h"

// Token for a Hexing Space.
// HexingDevices register to a HexingSpace to follow its
// internal Metronome (Clock) and Transport Events.
UCLASS(BlueprintType)
class HEXINGCORE_API UHexingSpaceToken : public UHexingToken
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "HexingSpace")
	void Reset()
	{
		Bar = 0;
		Beat = 0;
		TransportState = EHexingTransportState::None;
	}

public:
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSpace")
	FQuartzTimeSignature TimeSignature;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingSpace", meta = (ClampMin = 60.0f, ClampMax = 240.0f, UIMin = 60.0f, UIMax = 240.0f))
	float Bpm = 120.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingSpace")
	int32 Bar = 0;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingSpace")
	int32 Beat = 0;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingSpace")
	TEnumAsByte<EHexingTransportState> TransportState = EHexingTransportState::None;
};
