// written by @julia.hx - published under MIT license

#pragma once

#include <Components/SceneComponent.h>
#include "HexingCoreDatatypes/HexingCoreEnums.h"
#include "HexingCoreDatatypes/HexingCoreStructs.h"
#include "HexingTransformComponent.generated.h"

class AActor;
class UHexingCoreSubsystem;
class UHexingDebugSubsystem;
class UHexingMathSubsystem;

#define HX_ROTATION_MAX 100.0f

// Procedurally animates its own Location, Rotation and Scale.
// Four sources of animation can be applied simultaneously:
// - Direct animation by Scalar value
// - Direct animation by Signal value
// - Scalar animation Event
// - Signal animation Event
// 
// // DIRECT INPUT METHODS:
// Takes continuous Signal or Scalar input to Location, Rotation and Scale each frame.
// Input data is expected to be normalized in -1.0 <-> 1.0 range. The Config data determines the effect of the input.
// Rotation input X Y Z is mapped to Roll, Pitch and Yaw.
// 
// ANIM EVENT METHODS:
// Two Anim Events (one using Scalar value input, one using Signal) such as "Pop" or "Pinch" can be played for Location, Rotation and Scale at the time.
// The Scalar Animation Event animates the same value on XYZ,
// while the Signal Animation Event can be configured with different behaviours per axis.
// Only one call is needed to start an event, it will then continuously update until done.
//
// By default, the 4 animations will be blended additively.
// Multiplicative blend mode can be toggled in Config.
// Animations are applied on top of a configurable Base Transform.
//
// UNITS:
// Location XYZ 1.0 = 1 meter
// Rotation XYZ 1.0 = 1 full turn (360 degrees / TAU radians)
// Scale XYZ = regular multiplier
//
// ROTATION AXES:
// Rotation XYZ axes map to Roll, Pitch and Yaw.

UCLASS( ClassGroup=(Hexing), meta=(BlueprintSpawnableComponent) )
class HEXINGCORE_API UHexingTransformComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Override UActorComponent start
	UHexingTransformComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	// Override UActorComponent end

	UFUNCTION(BlueprintCallable)
	void Reset();

	// Set Base Transform Location in Meters.
	UFUNCTION(BlueprintCallable)
	void SetBaseLocation(FVector LocationMeters);
	// Set Base Transform Rotation in Turns.
	UFUNCTION(BlueprintCallable)
	void SetBaseRotation(FVector RotationTurns);
	// Set Base Rotation to look at given Location.
	// Input units in full meters, in same local space as this HexingTransform.
	UFUNCTION(BlueprintCallable)
	void Lookat(FVector TargetLocation);
	// Set Base Transform Scale as multiplier.
	UFUNCTION(BlueprintCallable)
	void SetBaseScale(FVector ScaleMultiplier);
	// Set Base Transform data for Location / Rotation / Scale.
	UFUNCTION(BlueprintCallable)
	void SetBaseTransformData(FHexingTransformData TransformData);
	// Set Base Transform data, masked for Location / Rotation / Scale.
	UFUNCTION(BlueprintCallable)
	void SetBaseTransformDataMasked(FHexingTransformData TransformData, bool bSetLocation, bool bSetRotation, bool bSetScale);
	// Set Base Transform value by Scalar.
	UFUNCTION(BlueprintCallable)
	void SetBaseTransformValueByScalar(float Scalar, EHexingTransformValueType Target = EHexingTransformValueType::TransformLocation);
	// Set Base Transform value by Signal.
	UFUNCTION(BlueprintCallable)
	void SetBaseTransformValueBySignal(FVector Signal, EHexingTransformValueType Target = EHexingTransformValueType::TransformLocation);
	// Add to base rotation continuously using a Signal with XYZ rotation turns.
	UFUNCTION(BlueprintCallable)
	void AddBaseRotationBySignal(FVector Signal);
	// Add to base rotation continuously using a Scalar for all axes.
	UFUNCTION(BlueprintCallable)
	void AddBaseRotationByScalar(float Scalar);

	// Play a Scalar Transform Animation Event.
	UFUNCTION(BlueprintCallable)
	void PlayScalarAnimationEvent(const TEnumAsByte<EHexingTransformValueType> AnimTarget, const FHexingScalarAnimEventConfig& EventConfig);
	// Play a Signal Transform Animation Event.
	UFUNCTION(BlueprintCallable)
	void PlaySignalAnimationEvent(const TEnumAsByte<EHexingTransformValueType> AnimTarget, const FHexingSignalAnimEventConfig& EventConfig);
	// Animate Transform using direct Signal XYZ input.
	UFUNCTION(BlueprintCallable)
	void AnimateBySignal(FVector Signal,
		const TEnumAsByte<EHexingTransformValueType> AnimTarget = EHexingTransformValueType::TransformScale,
		const TEnumAsByte<EHexingEasingMode> EasingMode = EHexingEasingMode::NoEasing);
	// Animate Transform using direct Scalar input.
	UFUNCTION(BlueprintCallable)
	void AnimateByScalar(float Scalar,
		const TEnumAsByte<EHexingTransformValueType> AnimTarget = EHexingTransformValueType::TransformScale,
		const TEnumAsByte<EHexingEasingMode> EasingMode = EHexingEasingMode::NoEasing);

	// Get locally applied TransformData.
	UFUNCTION(BlueprintCallable)
	FHexingTransformData GetLocalTransformData();
	// Get Component World Transform as HexingTransformData.
	UFUNCTION(BlueprintCallable)
	FHexingTransformData GetWorldTransformData();

	// Behaviour Configuration for this HexingTransform.
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = "HexingTransform")
	FHexingTransformComponentConfig Config;
	// Current State for applied Scale, Location and Rotation on this HexingTransform.
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = "HexingTransform")
	FHexingTransformComponentState State;

protected:
	void TickAnimationEvents(FHexingTransformAnimData& OutAnimData);
	
	void ClampBaseRotation();
	float ClampRotationAxis(float Axis);

	void CalculateTargetLocation();
	void CalculateTargetRotation();
	void CalculateTargetScale();
	void ApplyTemporalSmoothing();
	void ApplyTransform();

	FHexingTransformAnimData& GetDataForAnimTarget(EHexingTransformValueType Target);

	float WorldTime = 0.0f;
	float FrameDeltaTime = 0.0f;

	UPROPERTY()
	TObjectPtr<UHexingCoreSubsystem> HexingCore = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingDebugSubsystem> HexingDebug = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingMathSubsystem> HexingMath = nullptr;
};
