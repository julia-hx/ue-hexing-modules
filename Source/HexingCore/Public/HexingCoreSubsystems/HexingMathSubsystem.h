// written by @julia.hx - published under MIT license

#pragma once

#include <Subsystems/WorldSubsystem.h>
#include "HexingCoreDatatypes/HexingCoreEnums.h"
#include "HexingMathSubsystem.generated.h"

#define HX_TAU 6.283185307f
#define HX_GOLDEN_RATIO 1.61803f
#define HX_GOLDEN_RATIO_INVERSE 0.61803f

// Math helpers for AudioVisual Hexing.
UCLASS(meta = (DisplayName = "HexingMath"))
class HEXINGCORE_API UHexingMathSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

#pragma region Scalar and Signal math
public:
	// Clamp Scalar in bipolar range.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float ClampScalar(const float Value);
	// Clamp Scalar in unipolar range.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float ClampScalarUnipolar(const float Value);
	// Clamps Scalar circularly - overflow maps back into range,
	// from the "opposite" side of the overflow.
	// Input can be in any range.
	// Output range is bipolar -1.0 <-> 1.0.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float ClampScalarCircular(float Value);
	// Clamp incoming value and map from -1.0 <-> 1.0 to 0.0 <-> 1.0.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float BipolarToUnipolarScalar(const float Value);
	// Clamp incoming value and map from 0.0 <-> 1.0 to -1.0 <-> 1.0.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float UnipolarToBipolarScalar(const float Value);
	// Map Value from In Range to Out Range.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float MapValueToRange(const float Value, const float InMin = 0.0f, const float InMax = 1.0f, const float OutMin = 0.0f, const float OutMax = 1.0f);
	// Special range mapping for normalized scalars - input range is always -1.0 <-> 1.0.
	// Input range -1.0 <-> 0.0 is mapped to OutMin <-> OutNeutral.
	// Input range 0.0 <-> 1.0 is mapped to OutNeutral <-> OutMax.
	// This allows for attenuation or amplification of values depending on input sign.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float MapScalarToRange(float Value, const float OutMin = -1.0f, const float OutNeutral = 0.0f, const float OutMax = 1.0f);
	// Spread a Scalar Value to Signal XYZ Values.
	// Expects normalized bipolar Scalar input, outputs normalized bipolar Signal.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector SignalFromScalar(float Value, float Spread);
	// Create a Signal value from 3 sine waves.
	// - X uses BaseSpeed as multiplier of Time
	// - Y uses BaseSpeed + SpeedOffset
	// - Z uses BaseSpeed + SpeedOffset * 2
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector SignalFromSines(const float Time, const float BaseSpeed = 1.0f, const float SpeedOffset = 0.25f);
	// Create a Signal value from:
	// - X: Sine of Time * Speed
	// - Y: Cosine of Time * Speed
	// - Z: Product of Sine and Cosine mapped to normalized range
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector SignalFromSineCosine(const float Time, const float Speed = 1.0f);
	// Clamp Signal to bipolar normalized range.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector ClampSignal(const FVector Value);
	// Clamp Signal to given range.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector ClampSignalToRange(const FVector Value, const float Min = 0.0f, const float Max = 1.0f);
	// Clamp Signal to unipolar normalized range.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector ClampSignalUnipolar(const FVector Value);
	// Clamp Signal and map from -1.0 <-> 1.0 to 0.0 <-> 1.0.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector BipolarToUnipolarSignal(const FVector Value);
	// Clamp Signal and map from 0.0 <-> 1.0 to -1.0 <-> 1.0.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector UnipolarToBipolarSignal(const FVector Value);
	// Lerp between two Signals - along X, Y and Z - with one Delta 0.0 <-> 1.0.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector LerpSignal(const FVector A, const FVector B, float Delta);
	// Get random Scalar value
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float GetRandomScalar();
	// Get random Signal value
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector GetRandomSignal();
	// Get a randomized variant of the given Scalar,
	// where VarianceRatio gives the range as a ratio of the original value.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static float GetRandomizedScalarVariant(const float OriginalValue, const float VarianceRatio);
	// Get a randomized variant of the given Signal,
	// where each axis is randomized individually.
	// VarianceRatio gives the randomization range as a ratio of each original axis.
	UFUNCTION(BlueprintPure, Category = "HexingMath")
	static FVector GetRandomizedSignalVariant(const FVector OriginalValue, const float VarianceRatio);
#pragma endregion

#pragma region Fancy Randomizers
	// Get a random float within given range,
	// with easing applied to the distribution.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EasedRandomRange(EHexingEasingMode EasingMode, float Min = 0.0f, float Max = 1.0f);
#pragma endregion

#pragma region Easing and Interpolation
	// Easing by Mode - normalized input -1.0 <-> 1.0.
	// Negative values are handled internally.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseScalarByMode(const EHexingEasingMode Mode, const float Value);
	// Ease X Y Z of a Signal by Mode - normalized input -1.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static FVector EaseSignalByMode(const EHexingEasingMode Mode, const FVector Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseBezier(const float Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseParametric(const float Value);
	
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseInSine(const float Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseOutSine(const float Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseInOutSine(const float Value);

	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseInQuad(const float Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseOutQuad(const float Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseInOutQuad(const float Value);

	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseInCubic(const float Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseOutCubic(const float Value);
	// Easing function - normalized input 0.0 <-> 1.0.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float EaseInOutCubic(const float Value);
	
	// First-order Hermite smoothing is applied to given Value, clamped to given range Min and Max.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float SmoothStep(float Value, const float Min = 0.0f, const float Max = 1.0f);
	// Second-order Hermite smoothing is applied to given Value, clamped to given range Min and Max.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float SmootherStep(float Value, const float Min = 0.0f, const float Max = 1.0f);
	// Inverse of SmoothStep, clamped to 0.0 <-> 1.0 range.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float InverseSmoothStep(float Value);
	// Framerate-independent lerp smoothing by Freya Holmér.
	// - Pass the current Value and the TargetValue to lerp towards
	// - Pass DeltaTime from Tick
	// - Half-Life is the time until half-way in seconds
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float LerpSmooth(const float Value, const float TargetValue, const float DeltaTime, const float HalfLife = 0.5f);
	// Framerate-independent lerp smoothing by Freya Holmér.
	// Applied to Signal X, Y and Z.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static FVector LerpSmoothSignal(const FVector Value, const FVector TargetValue, const float DeltaTime, const float HalfLife = 0.5f);
#pragma endregion

#pragma region Array Helpers
public:
	template<typename T>
	FORCEINLINE static void ShuffleArray(TArray<T>& InArray)
	{
		int32 LastIndex = InArray.Num() - 1;
		for (int32 i = 0; i <= LastIndex; ++i)
		{
			int32 Index = FMath::RandRange(i, LastIndex);
			if (i != Index)
			{
				InArray.Swap(i, Index);
			}
		}
	}

	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static void ShuffleIntArray(UPARAM(ref) TArray<int32>& InArray) { ShuffleArray<int32>(InArray); }
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static void ShuffleFloatArray(UPARAM(ref) TArray<float>& InArray) { ShuffleArray<float>(InArray); }
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static void ShuffleStringArray(UPARAM(ref) TArray<FString>& InArray) { ShuffleArray<FString>(InArray); }
#pragma endregion

#pragma region Colors
	// Value 0<->1 is translated to color spectrum. 
	UFUNCTION(BlueprintPure, meta = (Category = "HexingMath"))
	static FColor ColorFromFloat(const float Value);
	// Value 0<->1 is translated to color spectrum. 
	UFUNCTION(BlueprintPure, meta = (Category = "HexingMath"))
	static FLinearColor LinearColorFromFloat(const float Value);
	// Value 0<->1 is translated to color spectrum. 
	UFUNCTION(BlueprintPure, meta = (Category = "HexingMath"))
	static FVector ColorSignalFromFloat(const float Value);
	// Get Signal from FColor R G B values.
	UFUNCTION(BlueprintPure, meta = (Category = "HexingMath"))
	static FVector ColorToSignal(const FColor Color);
	// Get Signal from FColor R G B values.
	UFUNCTION(BlueprintPure, meta = (Category = "HexingMath"))
	static FVector LinearColorToSignal(const FLinearColor Color);
	// Get Color from Signal X Y Z values.
	UFUNCTION(BlueprintPure, meta = (Category = "HexingMath"))
	static FColor SignalToColor(const FVector Signal);
	// Get LinearColor from Signal X Y Z values.
	UFUNCTION(BlueprintPure, meta = (Category = "HexingMath"))
	static FLinearColor SignalToLinearColor(const FVector Signal);
#pragma endregion

#pragma region Spatial Utils
	// Translates an FRotator into X Y Z Rotation Turns.
	// Duplicate of HexingCore BP function, can only be called from C++.
	static FVector RotatorToTurns(const FRotator Rotator);
	// Translates X Y Z Rotation Turns into an FRotator.
	// Duplicate of HexingCore BP function, can only be called from C++.
	static FRotator TurnsToRotator(const FVector Turns);
	// Creates a Rotator looking from first given Location to the second.
	// Units depend on input.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static FRotator GetLookatRotator(const FVector LookFromLocation, const FVector LookTowardLocation);
#pragma endregion

#pragma region General Utils
	// Get distance between two vectors.
	UFUNCTION(BlueprintCallable, Category = "HexingMath")
	static float GetDistanceBetween(const FVector A, const FVector B);
#pragma endregion
};
