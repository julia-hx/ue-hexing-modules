// written by @julia.hx - published under MIT license

#include "HexingCoreComponents/HexingTransformComponent.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"
#include "HexingCoreSubsystems/HexingMathSubsystem.h"

#include <Math/UnrealMathUtility.h>

UHexingTransformComponent::UHexingTransformComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UHexingTransformComponent::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	HexingCore = World->GetSubsystem<UHexingCoreSubsystem>();
	HexingDebug = World->GetSubsystem<UHexingDebugSubsystem>();
	HexingMath = World->GetSubsystem<UHexingMathSubsystem>();
	
	Reset();
}

void UHexingTransformComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	FrameDeltaTime = DeltaTime;

	for (int32 i = 0; i < 3; i++)
	{
		TickAnimationEvents(GetDataForAnimTarget((EHexingTransformValueType)i));
	}

	CalculateTargetLocation();
	CalculateTargetRotation();
	CalculateTargetScale();
	ApplyTemporalSmoothing();
	ApplyTransform();
}

void UHexingTransformComponent::Reset()
{	
	SetRelativeLocation(FVector::ZeroVector);
	SetRelativeRotation(FRotator::MakeFromEuler(FVector::ZeroVector));
	SetRelativeScale3D(Config.BaseTransform.GetScale());
}

void UHexingTransformComponent::SetBaseLocation(FVector LocationMeters)
{
	Config.BaseTransform.SetLocation(LocationMeters);
}

void UHexingTransformComponent::SetBaseRotation(FVector RotationTurns)
{
	Config.BaseTransform.SetRotation(RotationTurns);
}

void UHexingTransformComponent::Lookat(FVector TargetLocation)
{
	Config.BaseTransform.Lookat(TargetLocation);
}

void UHexingTransformComponent::SetBaseScale(FVector ScaleMultiplier)
{
	Config.BaseTransform.SetScale(ScaleMultiplier);
}

void UHexingTransformComponent::SetBaseTransformData(FHexingTransformData TransformData)
{
	Config.BaseTransform = TransformData;
}

void UHexingTransformComponent::SetBaseTransformDataMasked(FHexingTransformData TransformData, bool bSetLocation, bool bSetRotation, bool bSetScale)
{
	if(bSetLocation) { Config.BaseTransform.SetLocation(TransformData.GetLocation()); }
	if(bSetRotation) { Config.BaseTransform.SetRotation(TransformData.GetRotation()); }
	if(bSetScale) { Config.BaseTransform.SetScale(TransformData.GetScale()); }
}

void UHexingTransformComponent::SetBaseTransformValueByScalar(float Scalar, EHexingTransformValueType Target)
{
	switch (Target)
	{
	case TransformLocation:
		Config.BaseTransform.SetLocationUniform(Scalar);
		break;
	case TransformRotation:
		Config.BaseTransform.SetRotationUniform(Scalar);
		ClampBaseRotation();
		break;
	case TransformScale:
		Config.BaseTransform.SetScaleUniform(Scalar);
		break;
	default:
		break;
	}
}

void UHexingTransformComponent::SetBaseTransformValueBySignal(FVector Signal, EHexingTransformValueType Target)
{
	switch (Target)
	{
	case TransformLocation:
		Config.BaseTransform.SetLocation(Signal);
		break;
	case TransformRotation:
		Config.BaseTransform.SetRotation(Signal);
		ClampBaseRotation();
		break;
	case TransformScale:
		Config.BaseTransform.SetScale(Signal);
		break;
	default:
		break;
	}
}

void UHexingTransformComponent::AddBaseRotationBySignal(FVector Signal)
{
	Config.BaseTransform.SetRotation(Config.BaseTransform.GetRotation() += Signal);
	ClampBaseRotation();
}

void UHexingTransformComponent::AddBaseRotationByScalar(float Scalar)
{
	Config.BaseTransform.SetRotationUniform(Config.BaseTransform.GetRotation().X + Scalar);
	ClampBaseRotation();
}

void UHexingTransformComponent::PlayScalarAnimationEvent(const TEnumAsByte<EHexingTransformValueType> AnimTarget, const FHexingScalarAnimEventConfig& EventConfig)
{
	FHexingScalarAnimEvent& TargetEvent = GetDataForAnimTarget(AnimTarget).ScalarAnimEvent;
	// Set data and play referenced event.
	TargetEvent.Config = EventConfig;
	TargetEvent.Play(GetWorld()->GetRealTimeSeconds());
}

void UHexingTransformComponent::PlaySignalAnimationEvent(const TEnumAsByte<EHexingTransformValueType> AnimTarget, const FHexingSignalAnimEventConfig& EventConfig)
{
	FHexingSignalAnimEvent& TargetEvent = GetDataForAnimTarget(AnimTarget).SignalAnimEvent;
	// Set data and play referenced event.
	TargetEvent.Config = EventConfig;
	TargetEvent.Play(GetWorld()->GetRealTimeSeconds());
}

void UHexingTransformComponent::AnimateBySignal(FVector Signal,
		const TEnumAsByte<EHexingTransformValueType> AnimTarget,
		const TEnumAsByte<EHexingEasingMode> EasingMode)
{
	if (EasingMode != EHexingEasingMode::NoEasing)
	{
		Signal = HexingMath->EaseSignalByMode(EasingMode, Signal);
	}
	GetDataForAnimTarget(AnimTarget).SignalValue = Signal;
}

void UHexingTransformComponent::AnimateByScalar(float Scalar,
		const TEnumAsByte<EHexingTransformValueType> AnimTarget,
		const TEnumAsByte<EHexingEasingMode> EasingMode)
{
	if (EasingMode != EHexingEasingMode::NoEasing)
	{
		Scalar = HexingMath->EaseScalarByMode(EasingMode, Scalar);
	}
	GetDataForAnimTarget(AnimTarget).ScalarValue = FVector(Scalar);
}

FHexingTransformData UHexingTransformComponent::GetLocalTransformData()
{
	return State.AppliedTransform;
}

FHexingTransformData UHexingTransformComponent::GetWorldTransformData()
{
	return UHexingCoreSubsystem::MakeHexingTransformDataFromUETransform(GetComponentTransform());
}

void UHexingTransformComponent::TickAnimationEvents(FHexingTransformAnimData& OutAnimData)
{
	WorldTime = GetWorld()->GetRealTimeSeconds();
	
	for (int32 i = 0; i < 3; i++)
	{
		if (OutAnimData.ScalarAnimEvent.bIsPlaying)
		{
			HexingCore->TickScalarAnimationEvent(OutAnimData.ScalarAnimEvent, WorldTime);
			OutAnimData.ScalarEventValue = FVector(OutAnimData.ScalarAnimEvent.Value);
		} else { OutAnimData.ScalarEventValue = FVector::ZeroVector; }
		if (OutAnimData.SignalAnimEvent.bIsPlaying)
		{
			HexingCore->TickSignalAnimationEvent(OutAnimData.SignalAnimEvent, WorldTime);
			OutAnimData.SignalEventValue = OutAnimData.SignalAnimEvent.Value;
		}
		else { OutAnimData.SignalEventValue = FVector::ZeroVector; }
	}
}

void UHexingTransformComponent::ClampBaseRotation()
{
	if (Config.BaseTransform.IsRotationUniform())
	{
		Config.BaseTransform.SetRotationUniform(ClampRotationAxis(Config.BaseTransform.GetRotation().X));
		return;
	}

	FVector Rotation = Config.BaseTransform.GetRotation();
	Config.BaseTransform.SetRotation(FVector(
		ClampRotationAxis(Rotation.X),
		ClampRotationAxis(Rotation.Y),
		ClampRotationAxis(Rotation.Z)
	));
}

float UHexingTransformComponent::ClampRotationAxis(float x)
{
	if (FMath::Abs(x) >= HX_ROTATION_MAX)
	{
		x = x > 0.0f ? x - HX_ROTATION_MAX : x + HX_ROTATION_MAX;
	}
	return x;
}

void UHexingTransformComponent::CalculateTargetLocation()
{
	// Apply blend and clamp.
	FHexingTransformAnimData& Data = State.LocationAnimData;
	Data.OutputValue = Config.bMultiplicativeBlendMode ? Data.ScalarValue * Data.SignalValue * Data.ScalarEventValue * Data.SignalEventValue : Data.ScalarValue + Data.SignalValue + Data.ScalarEventValue + Data.SignalEventValue;
	Data.OutputValue = HexingMath->ClampSignal(Data.OutputValue);
	// Apply with base and weights.
	State.TargetTransform.SetLocation(Config.BaseTransform.GetLocation() + Data.OutputValue * Config.AnimationWeights.GetLocation());
}

void UHexingTransformComponent::CalculateTargetRotation()
{
	// Apply blend and clamp.
	FHexingTransformAnimData& Data = State.RotationAnimData;
	Data.OutputValue = Config.bMultiplicativeBlendMode ? Data.ScalarValue * Data.SignalValue * Data.ScalarEventValue * Data.SignalEventValue : Data.ScalarValue + Data.SignalValue + Data.ScalarEventValue + Data.SignalEventValue;
	Data.OutputValue = HexingMath->ClampSignal(Data.OutputValue);
	// Apply with base and weights.
	State.TargetTransform.SetRotation(Config.BaseTransform.GetRotation() + Data.OutputValue * Config.AnimationWeights.GetRotation());
}

void UHexingTransformComponent::CalculateTargetScale()
{
	// Apply blend and clamp.
	FHexingTransformAnimData& Data = State.ScaleAnimData;
	Data.OutputValue = Config.bMultiplicativeBlendMode ? Data.ScalarValue * Data.SignalValue * Data.ScalarEventValue * Data.SignalEventValue : Data.ScalarValue + Data.SignalValue + Data.ScalarEventValue + Data.SignalEventValue;
	Data.OutputValue = HexingMath->ClampSignal(Data.OutputValue);
	// Apply with base and weights.
	State.TargetTransform.SetScale(Config.BaseTransform.GetScale() + Data.OutputValue * Config.AnimationWeights.GetScale());
}

void UHexingTransformComponent::ApplyTemporalSmoothing()
{
	const float LocationSmoothing = Config.bUniformSmoothing ? Config.TemporalSmoothingUniform : Config.TemporalSmoothing.X;
	const float RotationSmoothing = Config.bUniformSmoothing ? Config.TemporalSmoothingUniform : Config.TemporalSmoothing.Y;
	const float ScaleSmoothing = Config.bUniformSmoothing ? Config.TemporalSmoothingUniform : Config.TemporalSmoothing.Z;
	
	const FVector Location = LocationSmoothing > 0.0f ? HexingMath->LerpSmoothSignal(State.AppliedTransform.GetLocation(), State.TargetTransform.GetLocation(), FrameDeltaTime, LocationSmoothing * 0.5f) : State.TargetTransform.GetLocation();
	const FVector Rotation = RotationSmoothing > 0.0f ? HexingMath->LerpSmoothSignal(State.AppliedTransform.GetRotation(), State.TargetTransform.GetRotation(), FrameDeltaTime, RotationSmoothing * 0.5f) : State.TargetTransform.GetRotation();
	const FVector Scale = ScaleSmoothing > 0.0f ? HexingMath->LerpSmoothSignal(State.AppliedTransform.GetScale(), State.TargetTransform.GetScale(), FrameDeltaTime, ScaleSmoothing * 0.5f) : State.TargetTransform.GetScale();

	State.AppliedTransform.SetLocation(Location);
	State.AppliedTransform.SetRotation(Rotation);
	State.AppliedTransform.SetScale(Scale);
}

void UHexingTransformComponent::ApplyTransform()
{
	State.AppliedTransform.ApplyRanges(Config.ClampRanges);
	
	SetRelativeLocation(State.AppliedTransform.GetLocationUnits());
	SetRelativeRotation(State.AppliedTransform.GetRotator());
	SetRelativeScale3D(State.AppliedTransform.GetScale());
}

FHexingTransformAnimData& UHexingTransformComponent::GetDataForAnimTarget(EHexingTransformValueType Target)
{
	return Target == EHexingTransformValueType::TransformLocation ? State.LocationAnimData : Target == EHexingTransformValueType::TransformRotation ? State.RotationAnimData : State.ScaleAnimData;
}
