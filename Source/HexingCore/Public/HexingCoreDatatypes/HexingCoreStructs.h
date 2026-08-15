// written by @julia.hx - published under MIT license

#pragma once

#include <GameFramework/Actor.h>
#include "HexingCoreSubsystems/HexingMathSubsystem.h"
#include "HexingCoreStructs.generated.h"

// Wrapper for a TArray<AActor*> with added utility functions.
USTRUCT(BlueprintType)
struct FHexingActorCollection
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadWrite, Category = "HexingActorCollection")
	TArray<AActor*> Items;

	// Add an Item to Collection.
	void AddItem(AActor* Actor)
	{
		if(!IsValid(Actor)) { return; }
		Items.Add(Actor);
	}

	// Prune outdated pointers from Items.
	void Prune()
	{
		TArray<int> IndexesToPrune;
		for (int32 i = 0; i < Items.Num(); i++)
		{
			if(!IsValid(Items[i])) { IndexesToPrune.Add(i); }
		}
		for (int32 i = IndexesToPrune.Num() - 1; i >= 0; i--)
		{
			Items.RemoveAt(IndexesToPrune[i]);
		}
	}

	// Shuffle Items.
	void Shuffle()
	{
		UHexingMathSubsystem::ShuffleArray<AActor*>(Items);
	}

	// Remove all Items.
	void Flush()
	{
		Items.Empty();
	}
};

// Hexing Scalar Animation Event configuration for procedural animations.
USTRUCT(BlueprintType)
struct FHexingScalarAnimEventConfig
{
	GENERATED_BODY()

public:
	// Scales the amplitude of this event.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	float Amplitude = 1.0f;
	// Anim Event duration in Seconds.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	float Duration = 1.0f;
	// Select the type of this Anim Event.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	TEnumAsByte<EHexingAnimationType> EventType = EHexingAnimationType::Pop;
	// Curve used if EventType is set to AnimCurve.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent", meta = (EditCondition = "EventType == EHexingAnimationType::AnimCurve", EditConditionHides))
	TObjectPtr<UCurveFloat> Curve = nullptr;
	// Reverse animation horizontally.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	bool bReverse = false;
	// Invert animation vertically.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	bool bInvert = false;
	// Optional easing of Anim Event output.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	TEnumAsByte<EHexingEasingMode> EasingMode = EHexingEasingMode::NoEasing;
};

// Hexing Scalar Animation Event data for procedural animations of a single float value.
USTRUCT(BlueprintType)
struct FHexingScalarAnimEvent
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	bool bIsPlaying = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	FHexingScalarAnimEventConfig Config;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent", meta = (ClampMin = 0.0f, ClampMax = 1.0f, UIMin = 0.0f, UIMax = 1.0f))
	float Delta = 0.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	float StartTime = 0.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	float Value = 0.0f;

	void Play(float WorldTime)
	{
		bIsPlaying = true;
		Delta = 0.0f;
		StartTime = WorldTime;
		Value = 0.0f;
	}

	void Reset()
	{
		bIsPlaying = false;
		Delta = 0.0f;
		StartTime = 0.0f;
		Value = 0.0f;
	}
};

// Hexing Signal Animation Event configuration for procedural animations.
USTRUCT(BlueprintType)
struct FHexingSignalAnimEventConfig
{
	GENERATED_BODY()

public:
	// When toggled on, ConfigX is used for output Signal XYZ.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	bool bUseXConfigOnly = false;
	// Config for Signal Anim X.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	FHexingScalarAnimEventConfig ConfigX;
	// Config for Signal Anim Y.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	FHexingScalarAnimEventConfig ConfigY;
	// Config for Signal Anim Z.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingAnimEvent")
	FHexingScalarAnimEventConfig ConfigZ;

	// 0 = X, 1 = Y, 2 = Z axis
	FHexingScalarAnimEventConfig GetAxisConfig(const uint32 AxisIndex)
	{ 
		if (bUseXConfigOnly) { return ConfigX; }

		switch (const uint32 Axis = FMath::Clamp(AxisIndex, 0, 3))
		{
			case 0:
				return ConfigX;
			case 1:
				return ConfigY;
			case 2:
				return ConfigZ;
			default:
				return ConfigX;
		}
	};
};

// Hexing Signal Animation Event data for procedural animations of Signal XYZ values.
USTRUCT(BlueprintType)
struct FHexingSignalAnimEvent
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	bool bIsPlaying = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	FHexingSignalAnimEventConfig Config;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	FHexingScalarAnimEvent AnimEventX;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	FHexingScalarAnimEvent AnimEventY;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	FHexingScalarAnimEvent AnimEventZ;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingAnimEvent")
	FVector Value = FVector::ZeroVector;

	void Play(const float WorldTime)
	{
		bIsPlaying = true;
		AnimEventX.Config = Config.GetAxisConfig(0);
		AnimEventY.Config = Config.GetAxisConfig(1);
		AnimEventZ.Config = Config.GetAxisConfig(2);
		AnimEventX.Play(WorldTime);
		AnimEventY.Play(WorldTime);
		AnimEventZ.Play(WorldTime);
	}

	void Reset()
	{
		bIsPlaying = false;
		AnimEventX.Reset();
		AnimEventY.Reset();
		AnimEventZ.Reset();
		Value = FVector::ZeroVector;
	}
};

// Configures ranges to clamp a HexingTransformData object to.
// Ranges X = min, Range Y = max.
// Boolean flags to toggle clamping for Location, Rotation and Scale.
USTRUCT(BlueprintType)
struct FHexingTransformRanges
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformRange", meta = (InlineEditConditionToggle))
	bool bClampLocation = false;
	// Location range, where 1.0 = 1 Meter.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformRange", meta = (EditCondition = "bClampLocation"))
	FVector2D LocationRange = FVector2D(0.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformRange", meta = (InlineEditConditionToggle))
	bool bClampRotation = false;
	// Rotation range, where 1.0 = 1 full rotation.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformRange", meta = (EditCondition = "bClampRotation"))
	FVector2D RotationRange = FVector2D(0.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformRange", meta = (InlineEditConditionToggle))
	bool bClampScale = false;
	// Scale range, as regular multipliers.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformRange", meta = (EditCondition = "bClampScale"))
	FVector2D ScaleRange = FVector2D(0.0f, 1.0f);
};

// Generic Transform Data container for Hexing Logic.
//
// For Location, 1.0 equals 1 Meter.
// 
// For Rotation, 1.0 equals 1 full Rotation Turn of TAU radians/360 degrees.
// Rotation X axis = Roll
// Rotation Y axis = Pitch
// Rotation Z axis = Yaw
// 
// Scale works as a regular multiplier.
//
// Each Transform component can be set as a Signal/Vector or a uniform Scalar/float.
USTRUCT(BlueprintType)
struct FHexingTransformData
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData")
	bool bUniformLocation = false;
	// 1.0 equals 1 Meter.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData", meta = (EditCondition = "!bUniformLocation", EditConditionHides))
	FVector Location = FVector::ZeroVector;
	// 1.0 equals 1 Meter.
	// Sets uniform value on all axes.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData", meta = (EditCondition = "bUniformLocation", EditConditionHides))
	float LocationUniform = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData")
	bool bUniformRotation = false;
	// 1.0 equals 1 full Rotation Turn (TAU radians / 360 degrees).
	// X-axis = Roll
	// Y-axis = Pitch
	// Z-axis = Yaw
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData", meta = (EditCondition = "!bUniformRotation", EditConditionHides))
	FVector Rotation = FVector::ZeroVector;
	// 1.0 equals 1 full Rotation Turn (TAU radians / 360 degrees).
	// Sets uniform value on all axes.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData", meta = (EditCondition = "bUniformRotation", EditConditionHides))
	float RotationUniform = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData")
	bool bUniformScale = false;
	// Scale works as a regular multiplier.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData", meta = (EditCondition = "!bUniformScale", EditConditionHides))
	FVector Scale = FVector::OneVector;
	// Scale works as a regular multiplier.
	// Sets uniform value on all axes.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformData", meta = (EditCondition = "bUniformScale", EditConditionHides))
	float ScaleUniform = 1.0f;
	
public:
	// Basic Constructor.
	FHexingTransformData()
	{
		bUniformLocation = false;
		bUniformRotation = false;
		bUniformScale = false;

		LocationUniform = 0.0f;
		RotationUniform = 0.0f;
		ScaleUniform = 1.0f;

		Location = FVector::ZeroVector;
		Rotation = FVector::ZeroVector;
		Scale = FVector::OneVector;
	}

	// Constructor with init values.
	FHexingTransformData(const FVector& InitLocation, const FVector& InitRotation, const FVector& InitScale)
	{
		bUniformLocation = false;
		bUniformRotation = false;
		bUniformScale = false;

		LocationUniform = 0.0f;
		RotationUniform = 0.0f;
		ScaleUniform = 1.0f;

		Location = InitLocation;
		Rotation = InitRotation;
		Scale = InitScale;
	}

	// Constructor with uniform init values.
	FHexingTransformData(const float InitLocationUniform, const float InitRotationUniform, const float InitScaleUniform)
	{
		bUniformLocation = true;
		bUniformRotation = true;
		bUniformScale = true;

		LocationUniform = InitLocationUniform;
		RotationUniform = InitRotationUniform;
		ScaleUniform = InitScaleUniform;

		Location = FVector::ZeroVector;
		Rotation = FVector::ZeroVector;
		Scale = FVector::OneVector;
	}

	// Set uniform Location on XYZ axes.
	// 1.0 = 1.0 Meter.
	void SetLocationUniform(float LocationMeters)
	{
		bUniformLocation = true;
		LocationUniform = LocationMeters;
	}
	// Set Location with 1.0 = 1.0 Meter.
	void SetLocation(const FVector& LocationMeters)
	{
		bUniformLocation = false;
		Location = LocationMeters;
	}
	// Set Location with UE units where 1.0 = 1.0 Centimeter.
	void SetLocationUnits(const FVector& LocationCentimeters)
	{
		bUniformLocation = false;
		Location = LocationCentimeters * 100.0f;
	}
	// Set uniform Rotation on XYZ axes.
	// 1.0 = 1 Turn (full Rotation).
	void SetRotationUniform(const float RotationTurns)
	{
		bUniformRotation = true;
		RotationUniform = RotationTurns;
	}
	// Set Rotation with 1.0 = 1.0 Turn (full Rotation).
	// - X = Roll
	// - Y = Pitch
	// - Z = Yaw
	void SetRotation(const FVector& RotationTurns)
	{
		bUniformRotation = false;
		Rotation = RotationTurns;
	}
	// Set Rotation from UE Rotator.
	void SetRotationFromRotator(const FRotator& Rotator)
	{
		SetRotation(UHexingMathSubsystem::RotatorToTurns(Rotator));
	}
	// Set uniform Scale multiplier on XYZ axes.
	void SetScaleUniform(const float ScaleMultiplier)
	{
		bUniformScale = true;
		ScaleUniform = ScaleMultiplier;
	}
	// Set Scalar multiplier.
	void SetScale(const FVector& ScaleMultiplier)
	{
		bUniformScale = false;
		Scale = ScaleMultiplier;
	}

	// Rotate to look at given Location.
	// Input in units of whole meters, in same local space as this TransformData.
	void Lookat(const FVector& TargetLocation)
	{
		FVector X_Forward = TargetLocation - GetLocation();
		X_Forward.Normalize();
		FVector Y_Side = FVector::CrossProduct(X_Forward, FVector(0.0f, 0.0f, 1.0f));
		Y_Side.Normalize();
		FVector Z_Up = FVector::CrossProduct(X_Forward, Y_Side);
		FMatrix RotationMatrix = FMatrix(X_Forward, Y_Side, Z_Up, FVector::ZeroVector);
		FRotator Rotator = FRotator(FQuat(RotationMatrix));
		SetRotationFromRotator(Rotator);
	}

	// Get Location for Hexing logic.
	// 1.0 = 1 Meter.
	FVector GetLocation() const { return bUniformLocation ? FVector(LocationUniform) : Location; }
	// Get Location in UE Units (cm).
	FVector GetLocationUnits() const { return GetLocation() * 100.0f; }

	// Get Roation for Hexing logic.
	// 1.0 = 1 full Rotation.
	FVector GetRotation() const { return bUniformRotation ? FVector(RotationUniform) : Rotation; }
	// Get Rotation in Radians.
	FVector GetRotationRadians() const { return GetRotation() * HX_TAU; }
	// Get Rotation in Degrees.
	FVector GetRotationDegrees() const { return GetRotation() * 360.0f; }
	// Get Rotation in Degrees as Rotator.
	FRotator GetRotator() const
	{
		const FVector RotationDegrees = GetRotationDegrees();
		// Swizzle XYZ to YZX to set Pitch, Yaw and Roll.
		// (UE XYZ is YZX in a lot of other 3D software).
		return FRotator(RotationDegrees.Y, RotationDegrees.Z, RotationDegrees.X);
	}

	// Get Scale multiplier.
	FVector GetScale() const
	{ 
		return bUniformScale ? FVector(ScaleUniform) : Scale;
	}

	// Apply data to a Transform struct.
	// Hides Transform if Scale Magnitude is beneath Hide Threshold to avoid render warnings.
	void ApplyToTransform(FTransform& OutTransform) const
	{
		if (GetScale().Length() < 0.1f)
		{
			OutTransform.SetScale3D(FVector(0.1f));
			OutTransform.SetLocation(FVector(-100000.0f, 0.0f, 0.0f)); // TODO: move hide threshold and location to Settings.
			return;
		}
		
		OutTransform.SetLocation(GetLocationUnits());
		OutTransform.SetRotation(FQuat::MakeFromRotator(GetRotator()));
		OutTransform.SetScale3D(GetScale());
	}

	// Applies HexingTransformRanges to Transform data.
	void ApplyRanges(const FHexingTransformRanges& Ranges)
	{
		if (Ranges.bClampLocation)
		{
			Location = UHexingMathSubsystem::ClampSignalToRange(Location, Ranges.LocationRange.X, Ranges.LocationRange.Y);
		}
		if (Ranges.bClampRotation)
		{
			Rotation = UHexingMathSubsystem::ClampSignalToRange(Rotation, Ranges.RotationRange.X, Ranges.RotationRange.Y);
		}
		if (Ranges.bClampScale)
		{
			Scale = UHexingMathSubsystem::ClampSignalToRange(Scale, Ranges.ScaleRange.X, Ranges.ScaleRange.Y);
		}
	}

	// Reset values to origin.
	void Reset()
	{
		Location = FVector::ZeroVector;
		LocationUniform = 0.0f;
		Rotation = FVector::ZeroVector;
		RotationUniform = 0.0f;
		Scale = FVector::OneVector;
		ScaleUniform = 1.0f;
	}

	// Reset values with scale set to 0 (hidden).
	void ResetHidden()
	{
		Location = FVector::ZeroVector;
		LocationUniform = 0.0f;
		Rotation = FVector::ZeroVector;
		RotationUniform = 0.0f;
		Scale = FVector::ZeroVector;
		ScaleUniform = 0.0f;
	}
	
	// Getters to check wether Transform component is currently configured as uniform.
	bool IsLocationUniform() const { return bUniformLocation; }
	bool IsRotationUniform() const { return bUniformRotation; }
	bool IsScaleUniform() const { return bUniformScale; }
};

// Behaviour config for HexingTransform Component.
USTRUCT(BlueprintType)
struct FHexingTransformComponentConfig
{
	GENERATED_BODY()
	
public:
	// Base values for Location, Rotation and Scale.
	// Transform animations will be applied on top of these base values.
	// For Location, a value of 1.0 equals 1 Meter.
	// For Rotation, a value of 1.0 equals a full rotation of 360 degrees.
	// Scale is a regular multiplier.
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = "HexingTransformConfig", meta = (ShowInnerProperties))
	FHexingTransformData BaseTransform = FHexingTransformData();
	// Location, Rotation and Scale Animation Weights.
	// A weight determines how much a Scalar or Signal animation value will affect this HexingTransform.
	// Can be set per axis or uniform.
	// For Location, a value of 1.0 equals 1 Meter.
	// For Rotation, a value of 1.0 equals a full rotation of 360 degrees.
	// Scale is a regular multiplier.
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = "HexingTransformConfig", meta = (ShowInnerProperties))
	FHexingTransformData AnimationWeights = FHexingTransformData(FVector(1.0f), FVector(1.0f), FVector(1.0f));
	// Optional Location, Rotation and Scale animation Clamp Ranges.
	// Range clamping is toggled on or off per target.
	// X = min, Y = max range.
	// For Location, a value of 1.0 equals 1 Meter.
	// For Rotation, a value of 1.0 equals a full rotation of 360 degrees.
	// Scale is a regular multiplier.
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = "HexingTransformConfig", meta = (ShowInnerProperties))
	FHexingTransformRanges ClampRanges;

	// When toggled on, temporal smoothing will be applied using a single smoothing value for both Location, Rotation and Scale.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformConfig")
	bool bUniformSmoothing = false;
	// Temporal lerp smoothing applied to Transform animations.
	// Lerp smoothing is continuous/temporal - animation value easing curves are applied per animation.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformConfig", meta = (ClampMin = 0.0f, ClampMax = 10.0f, UIMin = 0.0f, UIMax = 10.0f, EditCondition = "bUniformSmoothing", EditConditionHides))
	float TemporalSmoothingUniform = 0.0f;
	// Temporal lerp smoothing applied to Transform animations.
	// X = Location smoothing, Y = Rotation smoothing, Z = Scale smoothing.
	// Lerp smoothing is continuous/temporal - animation value easing curves are applied per animation.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformConfig", meta = (ClampMin = 0.0f, ClampMax = 10.0f, UIMin = 0.0f, UIMax = 10.0f, EditCondition = "bUniformSmoothing == false", EditConditionHides))
	FVector TemporalSmoothing = FVector::ZeroVector;
	
	// Event and Direct Input values are blended additively by default. Toggle this to multiply instead.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingTransformConfig")
	bool bMultiplicativeBlendMode = false;
};

// Data for a single Transform Animation target (Scale, Location or Rotation).
USTRUCT(BlueprintType)
struct FHexingTransformAnimData
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformAnimData")
	FHexingScalarAnimEvent ScalarAnimEvent;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformAnimData")
	FHexingSignalAnimEvent SignalAnimEvent;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformAnimData", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector ScalarEventValue = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformAnimData", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector SignalEventValue = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformAnimData", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector ScalarValue = FVector::ZeroVector;	
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformAnimData", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector SignalValue = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformAnimData", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector OutputValue = FVector::ZeroVector;
};

// State data for HexingTransform Component.
USTRUCT(BlueprintType)
struct FHexingTransformComponentState
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformComponentState")
	FHexingTransformAnimData LocationAnimData;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformComponentState")
	FHexingTransformAnimData RotationAnimData;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformComponentState")
	FHexingTransformAnimData ScaleAnimData;

	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformComponentState")
	FHexingTransformData TargetTransform = FHexingTransformData();
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingTransformComponentState")
	FHexingTransformData AppliedTransform = FHexingTransformData();
};

// State data for selecting the next Index for a target Array,
// using an EHexingSelectionMode.
USTRUCT(BlueprintType)
struct FHexingSelectionState
{
	GENERATED_BODY()

public:
	int32 Index = 0;
	int32 SequenceIndex = 0;
	int32 Size = 0;
	int32 SequenceSize = 0;

	// Store Sequence SelectionMode data
	UPROPERTY()
	TArray<int32> Sequence;
	// Store Shuffle SelectionMode data
	UPROPERTY()
	TArray<int32> ShuffleSequence;

	void Reset(const int32 TargetArraySize, const TArray<int32>& IndexSequence)
	{
		Index = -1;
		SequenceIndex = -1;
		Size = TargetArraySize;
		SequenceSize = IndexSequence.Num();
		Sequence.Empty();
		ShuffleSequence.Empty();
		// Fill Shuffle array with all indexes available in target Array.
		for (int32 i = 0; i < Size; i++)
		{
			ShuffleSequence.Add(i);
		}
		// Fill Sequence.
		for (int32 i = 0; i < IndexSequence.Num(); i++)
		{
			Sequence.Add(IndexSequence[i]);
		}
		UHexingMathSubsystem::ShuffleArray<int32>(ShuffleSequence);
	}
};

// Used in example Sequencer
USTRUCT(BlueprintType)
struct FHexingSequencerStep
{
	GENERATED_BODY()

public:
	// Toggle this step on or off.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingSequencerStep")
	bool bActive = false;
	// This steps chance of playing where 1.0 = 100%.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingSequencerStep", meta = (ClampMin = 0.0f, ClampMax = 1.0f, UIMin = 0.0f, UIMax = 1.0f))
	float Chance = 1.0f;
	// Intensity Scalar for this step - propagated to Metasounds.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingSequencerStep", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	float Scalar = 0.0f;
	// Control values Signal for this step - propagated to Metasounds.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingSequencerStep", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector Signal = FVector::ZeroVector;
	// Swing for this step, set as a ratio of the step length.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingSequencerStep", meta = (ClampMin = 0.0f, ClampMax = 0.8f, UIMin = 0.0f, UIMax = 0.8f))
	float Swing = 0.0f;
};
