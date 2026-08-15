// written by @julia.hx - published under MIT license

#include "HexingCoreComponents/HexingMaterialComponent.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingMathSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"

#include <Materials/MaterialInstanceDynamic.h>
#include <Materials/MaterialInterface.h>
#include <Engine/Texture.h>

UHexingMaterialComponent::UHexingMaterialComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UHexingMaterialComponent::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	HexingCore = World->GetSubsystem<UHexingCoreSubsystem>();
	HexingDebug = World->GetSubsystem<UHexingDebugSubsystem>();
	HexingMath = World->GetSubsystem<UHexingMathSubsystem>();
	
	InstantiateDynamicMaterial();

	if (!IsValid(DynamicMaterial)) { return; }

	for (const TTuple<FName, float>& BaseScalar : BaseScalars)
	{
		SetScalarParam(BaseScalar.Key, BaseScalar.Value);
	}
	for (const TTuple<FName, FLinearColor>& BaseColor : BaseColors)
	{
		SetColorParam(BaseColor.Key, BaseColor.Value);
	}
	for (const TTuple<FName, UTexture*>& TextureOverride : TextureOverrides)
	{
		if(!IsValid(TextureOverride.Value)) { continue; }
		SetTextureParam(TextureOverride.Key, TextureOverride.Value);
	}
}

void UHexingMaterialComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TickFades(DeltaTime);
	TickAnimationEvents();
}

UMaterialInstanceDynamic* UHexingMaterialComponent::GetDynamicMaterial()
{
	if (!IsValid(DynamicMaterial))
	{
		InstantiateDynamicMaterial();
	}

	return DynamicMaterial;
}

void UHexingMaterialComponent::SetBaseScalar(const FName ScalarName, float Value)
{
	if (!BaseScalars.Contains(ScalarName))
	{
		BaseScalars.Add(ScalarName);
	}
	BaseScalars[ScalarName] = Value;

	if (ActiveScalarAnimEvents.Contains(ScalarName) && ActiveScalarAnimEvents[ScalarName].AnimEvent.bIsPlaying) { return; }
	SetScalarParam(ScalarName, Value);
}

void UHexingMaterialComponent::SetBaseColorBySignal(const FName ColorName, FVector Value)
{
	if (!BaseColors.Contains(ColorName))
	{
		BaseColors.Add(ColorName);
	}
	BaseColors[ColorName] = UHexingMathSubsystem::SignalToColor(Value);

	if (ActiveColorAnimEvents.Contains(ColorName) && ActiveColorAnimEvents[ColorName].AnimEvent.bIsPlaying) { return; }
	SetColorParamBySignal(ColorName, Value);
}

void UHexingMaterialComponent::SetBaseColor(const FName ColorName, FLinearColor Color)
{
	if (!BaseColors.Contains(ColorName))
	{
		BaseColors.Add(ColorName);
	}
	BaseColors[ColorName] = Color;

	if (ActiveColorAnimEvents.Contains(ColorName) && ActiveColorAnimEvents[ColorName].AnimEvent.bIsPlaying) { return; }
	SetColorParam(ColorName, Color);
}

void UHexingMaterialComponent::StartBaseScalarFade(const FName ScalarName, float TargetValue, float Duration)
{
	if (!BaseScalarFades.Contains(ScalarName)) { BaseScalarFades.Add(ScalarName); }
	FHexingMaterialScalarFade Fade;
	Fade.bIsFadeDone = false;
	Fade.TargetValue = TargetValue;
	Fade.FadeDuration = Duration;
	BaseScalarFades[ScalarName] = Fade;
}

void UHexingMaterialComponent::StartBaseColorFade(const FName ColorName, FLinearColor TargetValue, float Duration)
{
	StartBaseColorFadeBySignal(ColorName, UHexingMathSubsystem::LinearColorToSignal(TargetValue), Duration);
}

void UHexingMaterialComponent::StartBaseColorFadeBySignal(const FName ColorName, FVector TargetValue, float Duration)
{
	if (!BaseColorFades.Contains(ColorName)) { BaseColorFades.Add(ColorName); }
	FHexingMaterialColorFade Fade;
	Fade.bIsFadeDone = false;
	Fade.TargetValue = TargetValue;
	Fade.FadeDuration = Duration;
	BaseColorFades[ColorName] = Fade;
}

void UHexingMaterialComponent::SetScalarParam(const FName ScalarName, float Value)
{
	if (!IsValid(DynamicMaterial))
	{
		return;
	}

	DynamicMaterial->SetScalarParameterValue(ScalarName, Value);
}

void UHexingMaterialComponent::SetTextureParam(const FName TextureName, UTexture* Texture)
{
	if (!IsValid(DynamicMaterial) || !IsValid(Texture))
	{
		return;
	}

	DynamicMaterial->SetTextureParameterValue(TextureName, Texture);
}

void UHexingMaterialComponent::SetColorParam(const FName ColorName, const FLinearColor& Color)
{
	SetColorParamBySignal(ColorName, UHexingMathSubsystem::LinearColorToSignal(Color));
}

void UHexingMaterialComponent::SetColorParamBySignal(const FName ColorName, const FVector& Value)
{
	if (!IsValid(DynamicMaterial))
	{
		return;
	}

	const FVector4 Color = FVector4(Value.X, Value.Y, Value.Z, 1.0f);
	DynamicMaterial->SetVectorParameterValue(ColorName, Color);
}

void UHexingMaterialComponent::PlayScalarParamAnimationEvent(const FName ScalarName, const FHexingScalarAnimEventConfig& EventConfig)
{
	if (!ActiveScalarAnimEvents.Contains(ScalarName))
	{
		ActiveScalarAnimEvents.Add(ScalarName);
	}
	FHexingMaterialScalarAnimEvent& ScalarAnimEvent = ActiveScalarAnimEvents[ScalarName];
	ScalarAnimEvent.AnimEvent.Config = EventConfig;
	ScalarAnimEvent.Reset();
	ScalarAnimEvent.Play(GetWorld()->GetRealTimeSeconds());
}

void UHexingMaterialComponent::PlayColorParamAnimationEvent(const FName ColorName, const FHexingSignalAnimEventConfig EventConfig)
{
	if (!ActiveColorAnimEvents.Contains(ColorName))
	{
		ActiveColorAnimEvents.Add(ColorName);
	}
	FHexingMaterialColorAnimEvent& ColorAnimEvent = ActiveColorAnimEvents[ColorName];
	ColorAnimEvent.AnimEvent.Config = EventConfig;
	ColorAnimEvent.Reset();
	ColorAnimEvent.Play(GetWorld()->GetRealTimeSeconds());
}

void UHexingMaterialComponent::InstantiateDynamicMaterial()
{
	if(!IsValid(Material))
	{ 
		return;
	}

	DynamicMaterial = UMaterialInstanceDynamic::Create(Material, this);
}

void UHexingMaterialComponent::TickAnimationEvents()
{
	float WorldTime = GetWorld()->GetRealTimeSeconds();

	for (const TTuple<FName, FHexingMaterialScalarAnimEvent>& ActiveScalarAnim : ActiveScalarAnimEvents)
	{
		FHexingMaterialScalarAnimEvent& EventRef = ActiveScalarAnimEvents[ActiveScalarAnim.Key];
		if (!EventRef.AnimEvent.bIsPlaying) { continue; }
		HexingCore->TickScalarAnimationEvent(EventRef.AnimEvent, WorldTime);
		float BaseScalar =  BaseScalars.Contains(ActiveScalarAnim.Key) ? BaseScalars[ActiveScalarAnim.Key] : 1.0f; // ?
		EventRef.Output = EventRef.AnimEvent.Value + BaseScalar;
		SetScalarParam(ActiveScalarAnim.Key, EventRef.Output);
	}
	for (const TTuple<FName, FHexingMaterialColorAnimEvent>& ActiveColorAnim : ActiveColorAnimEvents)
	{
		FHexingMaterialColorAnimEvent& EventRef = ActiveColorAnimEvents[ActiveColorAnim.Key];
		if(!EventRef.AnimEvent.bIsPlaying) { continue; }
		HexingCore->TickSignalAnimationEvent(EventRef.AnimEvent, WorldTime);
		FVector BaseColor = BaseColors.Contains(ActiveColorAnim.Key) ? UHexingMathSubsystem::LinearColorToSignal(BaseColors[ActiveColorAnim.Key]) : FVector::ZeroVector;
		EventRef.Output = EventRef.AnimEvent.Value + BaseColor;;
		SetColorParamBySignal(ActiveColorAnim.Key, EventRef.Output);
	}
}

void UHexingMaterialComponent::TickFades(float DeltaTime)
{
	for (TTuple<FName, FHexingMaterialScalarFade>& ScalarFade : BaseScalarFades)
	{
		FHexingMaterialScalarFade& Fade = ScalarFade.Value;
		if(Fade.bIsFadeDone) { continue; }

		float CurrentValue = BaseScalars.Contains(ScalarFade.Key) ? BaseScalars[ScalarFade.Key] : 0.0f;
		float NewValue = UHexingMathSubsystem::LerpSmooth(CurrentValue, Fade.TargetValue, DeltaTime, Fade.FadeDuration * 0.5f);
		SetBaseScalar(ScalarFade.Key, NewValue);
		if(FMath::IsNearlyEqual(CurrentValue, Fade.TargetValue)) { Fade.bIsFadeDone = true; }
	}
	for (TTuple<FName, FHexingMaterialColorFade>& ColorFade : BaseColorFades)
	{
		FHexingMaterialColorFade& Fade = ColorFade.Value;
		if (Fade.bIsFadeDone) { continue; }

		FVector CurrentValue = BaseColors.Contains(ColorFade.Key) ? UHexingMathSubsystem::LinearColorToSignal(BaseColors[ColorFade.Key]) : FVector::ZeroVector;
		FVector NewValue = UHexingMathSubsystem::LerpSmoothSignal(CurrentValue, Fade.TargetValue, DeltaTime, Fade.FadeDuration * 0.5f);
		SetBaseColorBySignal(ColorFade.Key, NewValue);
		if (CurrentValue.Equals(Fade.TargetValue, 0.01f)) { Fade.bIsFadeDone = true; }
	}
}
