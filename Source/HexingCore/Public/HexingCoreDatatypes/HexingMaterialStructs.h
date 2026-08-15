// written by @julia.hx - published under MIT license

#pragma once

#include "HexingCoreStructs.h"
#include "HexingMaterialStructs.generated.h"

// Realtime data for Scalar value animation using a ScalarAnimEvent.
USTRUCT(BlueprintType)
struct FHexingMaterialScalarAnimEvent
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingMaterialScalarAnimationEvent", meta = (ShowOnlyInnerProperties))
	FHexingScalarAnimEvent AnimEvent;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingMaterialScalarAnimationEvent")
	float Output = 0.0f;

	void Reset()
	{
		Output = 1.0f; //?
		AnimEvent.Reset();
	}

	void Play(float WorldTime)
	{
		AnimEvent.Play(WorldTime);
	}
};

// Realtime data for Color animation using a SignalAnimEvent.
USTRUCT(BlueprintType)
struct FHexingMaterialColorAnimEvent
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingMaterialColorAnimationEvent", meta = (ShowOnlyInnerProperties))
	FHexingSignalAnimEvent AnimEvent;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingMaterialColorAnimationEvent")
	FVector Output = FVector::ZeroVector;

	void Reset()
	{
		Output = FVector::ZeroVector;
		AnimEvent.Reset();
	}

	void Play(float WorldTime)
	{
		AnimEvent.Play(WorldTime);
	}
};

// Realtime data for Material Scalar fade.
// Applied to base Scalar so that Scalar animations can play on top off fade.
USTRUCT(BlueprintType)
struct FHexingMaterialScalarFade
{
	GENERATED_BODY()

	// Target Scalar value.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingMaterialScalarFade")
	float TargetValue = 0.0f;
	// Fade duration.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingMaterialScalarFade")
	float FadeDuration = 1.0f;
	// True when done.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingMaterialScalarFade")
	bool bIsFadeDone = false;
};

// Realtime data for Material Color fade.
// Applied to base color so that Color animations can play on top off fade.
USTRUCT(BlueprintType)
struct FHexingMaterialColorFade
{
	GENERATED_BODY()

	// Target Color value as Signal value - XYZ = RGB.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingMaterialColorFade")
	FVector TargetValue = FVector::ZeroVector;
	// Fade duration.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingMaterialColorFade")
	float FadeDuration = 1.0f;
	// True when done.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingMaterialColorFade")
	bool bIsFadeDone = false;
};
