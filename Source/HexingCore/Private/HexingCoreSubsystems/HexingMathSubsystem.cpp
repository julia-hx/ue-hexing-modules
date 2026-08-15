// written by @julia.hx - published under MIT license

#include "HexingCoreSubsystems/HexingMathSubsystem.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include <Math/UnrealMathUtility.h>

// Internal naming conventions:
// - single float (Scalar) variable lowerCase, x y z
// - Vector (Signal) or Matrix variable UpperCase, V S M
// - Named variables UpperCase, Value Delta InMin

float UHexingMathSubsystem::ClampScalar(const float Value)
{
	return FMath::Clamp(Value, -1.0f, 1.0f);
}

float UHexingMathSubsystem::ClampScalarUnipolar(const float Value)
{
	return FMath::Clamp(Value, 0.0f, 1.0f);
}

float UHexingMathSubsystem::ClampScalarCircular(float Value)
{
	if(FMath::IsNearlyEqual(Value, 0.0f, 0.001f)) { return 0.0f; }
	
	// Move the window from -1 <-> 1 to 0 <-> 2.
	Value += 1.0f;
	// Get modulo within new window.
	Value = FMath::Fmod(Value, 2.0f);
	// Wrap around negative range by removing it from window maximum.
	Value = Value < 0.0f ? 2.0f + Value : Value;
	// Move back down to -1 <-> 1 window.
	Value -= 1.0f;

	return Value;
}

float UHexingMathSubsystem::BipolarToUnipolarScalar(const float Value)
{
	return Value * 0.5f + 0.5f;
}

float UHexingMathSubsystem::UnipolarToBipolarScalar(const float Value)
{
	return Value * 2.0f - 1.0f;
}

float UHexingMathSubsystem::MapValueToRange(const float Value, const float InMin, const float InMax, const float OutMin, const float OutMax)
{
	return (Value - InMin) / (InMax - InMin) * (OutMax - OutMin) + OutMin;
}

float UHexingMathSubsystem::MapScalarToRange(float Value, const float OutMin, const float OutNeutral, const float OutMax)
{
	Value = ClampScalar(Value);
	if(FMath::IsNearlyEqual(Value, OutNeutral)) { return OutNeutral; }
	
	Value = Value < OutNeutral ?
		MapValueToRange(Value, -1.0f, 0.0f, OutMin, OutNeutral) :
		MapValueToRange(Value, 0.0f, 1.0f, OutNeutral, OutMax);

	return Value;
}

FVector UHexingMathSubsystem::SignalFromScalar(float Value, float Spread)
{
	Value = FMath::Clamp(Value, -1.0f, 1.0f);
	Spread = FMath::Clamp(Spread, -1.0f, 1.0f);
	
	float x = Value - Spread;
	const float y = Value;
	float z = Value + Spread;

	// Always do this step with bipolar values.
	x = ClampScalarCircular(x);
	z = ClampScalarCircular(z);

	return FVector(x, y, z);
}

FVector UHexingMathSubsystem::SignalFromSines(const float Time, const float BaseSpeed, const float SpeedOffset)
{
	const float x = FMath::Sin(Time * BaseSpeed);
	const float y = FMath::Sin(Time * (BaseSpeed + SpeedOffset));
	const float z = FMath::Sin(Time * (BaseSpeed + SpeedOffset * 2));
	return FVector(x, y, z);
}

FVector UHexingMathSubsystem::SignalFromSineCosine(const float Time, const float Speed)
{
	const float t = Time * Speed;
	const float x = FMath::Sin(t);
	const float y = FMath::Cos(t);
	const float z = x * y * 2;
	return FVector(x, y, z);
}

FVector UHexingMathSubsystem::ClampSignal(const FVector Value)
{
	constexpr float Min = -1.0f;
	constexpr float Max = 1.0f;
	return FVector(
		FMath::Clamp(Value.X, Min, Max),
		FMath::Clamp(Value.Y, Min, Max),
		FMath::Clamp(Value.Z, Min, Max)
	);
}

FVector UHexingMathSubsystem::ClampSignalToRange(const FVector Value, const float Min, const float Max)
{
	const float x = FMath::Clamp(Value.X, Min, Max);
	const float y = FMath::Clamp(Value.Y, Min, Max);
	const float z = FMath::Clamp(Value.Z, Min, Max);
	
	return FVector(x, y, z);
}

FVector UHexingMathSubsystem::ClampSignalUnipolar(const FVector Value)
{
	constexpr float Min = 0.0f;
	constexpr float Max = 1.0f;
	return FVector(
		FMath::Clamp(Value.X, Min, Max),
		FMath::Clamp(Value.Y, Min, Max),
		FMath::Clamp(Value.Z, Min, Max)
	);
}

FVector UHexingMathSubsystem::BipolarToUnipolarSignal(const FVector Value)
{
	FVector S = ClampSignal(Value);
	return FVector(
		S.X * 0.5f + 0.5f,
		S.Y * 0.5f + 0.5f,
		S.Z * 0.5f + 0.5f
	);
}

FVector UHexingMathSubsystem::UnipolarToBipolarSignal(const FVector Value)
{
	FVector S = ClampSignalUnipolar(Value);
	return FVector(
		S.X * 2.0f - 1.0f,
		S.Y * 2.0f - 1.0f,
		S.Z * 2.0f - 1.0f
	);
}

FVector UHexingMathSubsystem::LerpSignal(const FVector A, const FVector B, float Delta)
{
	Delta = FMath::Clamp(Delta, 0.0f, 1.0f);
	return FMath::Lerp(A, B, Delta);
}

float UHexingMathSubsystem::GetRandomScalar()
{
	return FMath::FRandRange(-1.0f, 1.0f);
}

FVector UHexingMathSubsystem::GetRandomSignal()
{
	float x = GetRandomScalar();
	float y = GetRandomScalar();
	float z = GetRandomScalar();
	return FVector(x, y, z);
}

float UHexingMathSubsystem::GetRandomizedScalarVariant(const float OriginalValue, const float VarianceRatio)
{
	return OriginalValue + OriginalValue * VarianceRatio * FMath::RandRange(-1.0f, 1.0f);
}

FVector UHexingMathSubsystem::GetRandomizedSignalVariant(const FVector OriginalValue, const float VarianceRatio)
{
	float x = OriginalValue.X + OriginalValue.X * VarianceRatio * FMath::RandRange(-1.0f, 1.0f);
	float y = OriginalValue.Y + OriginalValue.Y * VarianceRatio * FMath::RandRange(-1.0f, 1.0f);
	float z = OriginalValue.Z + OriginalValue.Z * VarianceRatio * FMath::RandRange(-1.0f, 1.0f);
	return FVector(x, y, z);
}

float UHexingMathSubsystem::EasedRandomRange(const EHexingEasingMode EasingMode, const float Min, const float Max)
{
	float EasedDelta = EaseScalarByMode(EasingMode, FMath::FRandRange(0.0f, 1.0f));
	return MapValueToRange(EasedDelta, 0.0f, 1.0f, Min, Max);
}

float UHexingMathSubsystem::EaseScalarByMode(const EHexingEasingMode Mode, const float Value)
{
	float x = FMath::Clamp(Value, -1.0f, 1.0f);
	bool bNegativeInput = x < 0.0f;
	x = FMath::Abs(x);

	switch (Mode)
	{
	case Bezier:
		x = EaseBezier(x);
		break;
	case Parametric:
		x = EaseParametric(x);
		break;
	case InSine:
		x = EaseInSine(x);
		break;
	case OutSine:
		x = EaseOutSine(x);
		break;
	case InOutSine:
		x = EaseInOutSine(x);
		break;
	case InQuad:
		x = EaseInQuad(x);
		break;
	case OutQuad:
		x = EaseOutQuad(x);
		break;
	case InOutQuad:
		x = EaseInOutQuad(x);
		break;
	case InCubic:
		x = EaseInCubic(x);
		break;
	case OutCubic:
		x = EaseOutCubic(x);
		break;
	case InOutCubic:
		x = EaseInOutCubic(x);
		break;
	default:
		break;
	}

	return bNegativeInput ? x * -1.0f : x;
}

FVector UHexingMathSubsystem::EaseSignalByMode(const EHexingEasingMode Mode, const FVector Value)
{
	float x = EaseScalarByMode(Mode, Value.X);
	float y = EaseScalarByMode(Mode, Value.Y);
	float z = EaseScalarByMode(Mode, Value.Z);
	return FVector(x, y, z);
}

float UHexingMathSubsystem::EaseBezier(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return x * x * (3.0f - 2.0f * x);
}

float UHexingMathSubsystem::EaseParametric(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	float sqr = x * x;
	return sqr / (2.0f * (sqr - x) + 1.0f);
}

// Ease In / Out / InOut functions adapted to UE cpp from easing.net

float UHexingMathSubsystem::EaseInSine(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return 1.0f - FMath::Cos(x * PI * 0.5f);
}

float UHexingMathSubsystem::EaseOutSine(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return FMath::Sin(x * PI * 0.5f);
}

float UHexingMathSubsystem::EaseInOutSine(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return -(FMath::Cos(PI * x) - 1.0f) * 0.5f;
}

float UHexingMathSubsystem::EaseInQuad(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return x * x;
}

float UHexingMathSubsystem::EaseOutQuad(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return 1 - (1 - x) * (1 - x);
}

float UHexingMathSubsystem::EaseInOutQuad(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return x < 0.5 ? 2 * x * x : 1 - FMath::Pow(-2 * x + 2, 2) / 2;
}

float UHexingMathSubsystem::EaseInCubic(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return x * x * x;
}

float UHexingMathSubsystem::EaseOutCubic(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return 1.0f - FMath::Pow(1.0f - x, 3);
}

float UHexingMathSubsystem::EaseInOutCubic(const float Value)
{
	float x = FMath::Clamp(Value, 0.0f, 1.0f);
	return x < 0.5f ? 4 * x * x * x : 1.0f - FMath::Pow(-2.0f * x + 2.0f, 3) * 0.5f;
}

float UHexingMathSubsystem::SmoothStep(float x, const float Edge0, const float Edge1)
{
	x = FMath::Clamp((x - Edge0) / (Edge1 - Edge0), 0.0f, 1.0f);
	return x * x * (3.0 - 2.0 * x);
}

float UHexingMathSubsystem::SmootherStep(float x, const float Edge0, const float Edge1)
{
	x = FMath::Clamp((x - Edge0) / (Edge1 - Edge0), 0.0f, 1.0f);
	return x * x * x * (x * (6.0f * x - 15.0f) + 10.0f);
}

float UHexingMathSubsystem::InverseSmoothStep(float x)
{
	x = FMath::Clamp(x, 0.0f, 1.0f);
	return 0.5f - FMath::Sin(FMath::Asin(1.0f - 2.0f * x) / 3.0f);
}

// Framerate-independent lerp smoothing by Freya Holmér.

float UHexingMathSubsystem::LerpSmooth(const float a, const float b, const float dt, const float h)
{
	return b+(a-b)*FMath::Pow(2.0f, (-dt/h));
}

FVector UHexingMathSubsystem::LerpSmoothSignal(const FVector Value, const FVector TargetValue, const float DeltaTime, const float HalfLife)
{
	float X = FMath::IsNearlyEqual(Value.X, TargetValue.X, 0.001f) ? TargetValue.X : LerpSmooth(Value.X, TargetValue.X, DeltaTime, HalfLife);
	float Y = FMath::IsNearlyEqual(Value.Y, TargetValue.Y, 0.001f) ? TargetValue.Y : LerpSmooth(Value.Y, TargetValue.Y, DeltaTime, HalfLife);
	float Z = FMath::IsNearlyEqual(Value.Z, TargetValue.Z, 0.001f) ? TargetValue.Z : LerpSmooth(Value.Z, TargetValue.Z, DeltaTime, HalfLife);
	return FVector(X, Y, Z);
}

FColor UHexingMathSubsystem::ColorFromFloat(const float Value)
{
	return SignalToColor(ColorSignalFromFloat(Value));
}

FLinearColor UHexingMathSubsystem::LinearColorFromFloat(const float Value)
{
	return SignalToLinearColor(ColorSignalFromFloat(Value));
}

FVector UHexingMathSubsystem::ColorSignalFromFloat(const float Value)
{
	// Value flip to go from violet at 0.0 to red at 1.0
	float x = 1.0f - FMath::Clamp(Value, 0.0f, 1.0f);
	float r, g, b = 0.0f;

	// Could be done more elegantly? But simple and effective.
	if (x <= 0.2f)
	{
		r = 1.0f;
		g = x / 0.2f;
		b = 0.0f;
	}
	else if (x <= 0.4f)
	{
		r = 1.0f - ((x - 0.2f) / 0.2f);
		g = 1.0f;
		b = 0.0f;
	}
	else if (x <= 0.6f)
	{
		r = 0.0f;
		g = 1.0f;
		b = (x - 0.4f) / 0.2f;
	}
	else if (x <= 0.8f)
	{
		r = 0.0f;
		g = 1.0f - ((x - 0.6f) / 0.2f);
		b = 1.0f;
	}
	else
	{
		r = (x - 0.8f) / 0.2f;
		g = 0.0f;
		b = 1.0f;
	}

	return FVector(r, g, b);
}

FVector UHexingMathSubsystem::ColorToSignal(const FColor Color)
{
	return FVector(Color.R / 255.0f, Color.G / 255.0f, Color.B / 255.0f);
}

FVector UHexingMathSubsystem::LinearColorToSignal(const FLinearColor Color)
{
	return FVector(Color.R, Color.G, Color.B);
}

FColor UHexingMathSubsystem::SignalToColor(const FVector Signal)
{
	return FColor(FMath::Max(Signal.X * 255, 0), FMath::Max(Signal.Y * 255, 0), FMath::Max(Signal.Z * 255, 0));
}

FLinearColor UHexingMathSubsystem::SignalToLinearColor(const FVector Signal)
{
	return FLinearColor(FMath::Max(Signal.X, 0.0f), FMath::Max(Signal.Y, 0.0f), FMath::Max(Signal.Z, 0.0f));
}


FVector UHexingMathSubsystem::RotatorToTurns(const FRotator Rotator)
{
	return FVector(Rotator.Roll / 360.0f, Rotator.Pitch / 360.0f, Rotator.Yaw / 360.0f);
}

FRotator UHexingMathSubsystem::TurnsToRotator(const FVector Turns)
{
	FRotator rotator;
	rotator.Roll = Turns.X * 360.0f;
	rotator.Pitch = Turns.Y * 360.0f;
	rotator.Yaw = Turns.Z * 360.0f;
	return rotator;
}

FRotator UHexingMathSubsystem::GetLookatRotator(const FVector LookFromLocation, const FVector LookTowardLocation)
{
	FVector X_Forward = LookTowardLocation - LookFromLocation;
	X_Forward.Normalize();
	FVector Y_Side = FVector::CrossProduct(X_Forward, FVector(0.0f, 0.0f, 1.0f));
	Y_Side.Normalize();
	FVector Z_Up = FVector::CrossProduct(X_Forward, Y_Side);
	FMatrix RotationMatrix = FMatrix(X_Forward, Y_Side, Z_Up, FVector::ZeroVector);
	FRotator Rotator = FRotator(FQuat(RotationMatrix));
	return Rotator;
}

float UHexingMathSubsystem::GetDistanceBetween(const FVector A, const FVector B)
{
	const FVector Distance = A - B;
	return Distance.Length();
}
