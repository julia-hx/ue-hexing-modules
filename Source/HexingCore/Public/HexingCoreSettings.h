// written by @julia.hx - published under MIT license

#pragma once
#include <Engine/DeveloperSettings.h>

#include "HexingTokens/HexingMessageToken.h"
#include "HexingTokens/HexingPulseToken.h"
#include "HexingTokens/HexingScalarToken.h"
#include "HexingTokens/HexingSignalToken.h"
#include "HexingTokens/HexingSpaceToken.h"
#include "HexingCoreDatatypes/HexingCoreStructs.h"

#include "HexingCoreSettings.generated.h"

UCLASS(MinimalAPI, Config = Engine, Defaultconfig, meta = (DisplayName = "HexingCore"))
class UHexingCoreSettings : public UDeveloperSettings
{
	

	GENERATED_BODY()


public:
	UHexingCoreSettings(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	static UHexingCoreSettings* Get();

	// Maximum amount of Ticks spent by a HexingSpace waiting for TransportFollowers to flag themselves as ready.
	UPROPERTY(Config, EditDefaultsOnly, Category = "HexingTransport", meta = (ClampMin = 10, ClampMax = 120, UIMin = 10, UIMax = 120))
	int PreparePlayTickLimit = 60;

	UPROPERTY(Config, EditDefaultsOnly, Category = "HexingAnimationCurves", EditFixedSize, meta = (AllowedClasses = "/Script/Engine.CurveFloat"))
	TMap<TEnumAsByte<EHexingAnimationType>, FSoftObjectPath> AnimationCurves =
	{
		{ EHexingAnimationType::Pop, FSoftObjectPath("/HexingModules/Curves/HexingAnimationCurves/FC_HX_Pop")},
		{ EHexingAnimationType::Pinch, FSoftObjectPath("/HexingModules/Curves/HexingAnimationCurves/FC_HX_Pinch") },
		{ EHexingAnimationType::Wiggle, FSoftObjectPath("/HexingModules/Curves/HexingAnimationCurves/FC_HX_Wiggle") },
	};
};
