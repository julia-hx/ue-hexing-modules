// written by @julia.hx - published under MIT license

#include "HexingCoreComponents/HexingPolyAudioComponent.h"
#include "HexingCoreComponents/HexingMaterialComponent.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingMathSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"

#include <Components/AudioComponent.h>
#include <Sound/SoundBase.h>
#include <Sound/SoundClass.h>

UHexingPolyAudioComponent::UHexingPolyAudioComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UHexingPolyAudioComponent::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	HexingCore = World->GetSubsystem<UHexingCoreSubsystem>();
	HexingDebug = World->GetSubsystem<UHexingDebugSubsystem>();
	HexingMath = World->GetSubsystem<UHexingMathSubsystem>();
	
	InitVoices();
}

void UHexingPolyAudioComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	CalculateOutput(DeltaTime);
}

UHexingPolyAudioVoice* UHexingPolyAudioComponent::GetNextVoice()
{
	if(CurrentVoiceIndex >= Voices.Num() - 1) { CurrentVoiceIndex = 0; }
	else { CurrentVoiceIndex = CurrentVoiceIndex + 1; }
	
	if (IsValid(ActiveVoice)) { PreviousVoice = ActiveVoice; }

	UHexingPolyAudioVoice* Voice = Voices[CurrentVoiceIndex];
	ActiveVoice = Voice;

	return Voice;
}

UHexingPolyAudioVoice* UHexingPolyAudioComponent::GetNextVoiceWithSound(USoundBase* Sound, bool WatchOutput)
{
	UHexingPolyAudioVoice* Voice = GetNextVoice();
	if (Voice != nullptr)
	{
		Voice->SetSound(Sound);
		if (WatchOutput)
		{
			Voice->WatchOutput();
		}
	}
	return Voice;
}

void UHexingPolyAudioComponent::StopAll(const float FadeDuration)
{
	for (size_t i = 0; i < Voices.Num(); i++)
	{
		if (!Voices[i]->IsPlaying()) { continue; }
		Voices[i]->FadeOut(FadeDuration, 0.0f);
	}
}

void UHexingPolyAudioComponent::StopActiveVoice(const float FadeDuration)
{
	if (!IsValid(ActiveVoice)) { return; }
	ActiveVoice->FadeOut(FadeDuration, 0.0f);
}

void UHexingPolyAudioComponent::StopPreviousVoice(const float FadeDuration)
{
	if (!IsValid(PreviousVoice)) { return; }
	PreviousVoice->FadeOut(FadeDuration, 0.0f);
}

void UHexingPolyAudioComponent::SetHexingDeviceParameters(const float ScalarValue, const FVector SignalValue)
{
	for (size_t i = 0; i < PolyAudioConfig.VoiceCount; i++)
	{	
		if (!IsValid(Voices[i])) { continue; }
		UHexingCoreSubsystem::SetHexingDeviceParameters(Voices[i], ScalarValue, SignalValue);
	}
}

void UHexingPolyAudioComponent::SetHexingTransportParameters(UHexingSpaceToken* HexingSpace)
{
	for (size_t i = 0; i < PolyAudioConfig.VoiceCount; i++)
	{	
		if (!IsValid(Voices[i])) { continue; }
		UHexingCoreSubsystem::SetHexingTransportParameters(Voices[i], HexingSpace);
	}
}

void UHexingPolyAudioComponent::SetFloatParameter(const FName ParameterName, const float Value)
{
	for (size_t i = 0; i < PolyAudioConfig.VoiceCount; i++)
	{
		if (!IsValid(Voices[i])) { continue; }
		Voices[i]->SetFloatParameter(ParameterName, Value);
	}
}

void UHexingPolyAudioComponent::InitVoices()
{
	for (size_t i = 0; i < PolyAudioConfig.VoiceCount; i++)
	{	
		UHexingPolyAudioVoice* Voice = CreateNewVoice(i + 1);
		Voices.Add(Voice);
	}
}

UHexingPolyAudioVoice* UHexingPolyAudioComponent::CreateNewVoice(int VoiceIndex)
{
	const FString Name = "PolyAudioVoice_" + FString::FromInt(VoiceIndex);
	
	UHexingPolyAudioVoice* Voice = NewObject<UHexingPolyAudioVoice>(GetOwner(), UHexingPolyAudioVoice::StaticClass(), FName(Name));
	Voice->CreationMethod = EComponentCreationMethod::Instance;
	Voice->RegisterComponent();
	Voice->AttachToComponent(this, FAttachmentTransformRules::SnapToTargetNotIncludingScale);

	Voice->VolumeMultiplier = PolyAudioConfig.Volume;
	Voice->PitchMultiplier = PolyAudioConfig.Pitch;
	Voice->bAllowSpatialization = PolyAudioConfig.bIsSpatialized;
	Voice->SetFollowerThreshold(PolyAudioConfig.FollowerThreshold);

	if (IsValid(PolyAudioConfig.DefaultSound))
	{
		Voice->Sound = PolyAudioConfig.DefaultSound;
	}
	if (IsValid(PolyAudioConfig.Attenuation))
	{
		Voice->AttenuationSettings = PolyAudioConfig.Attenuation;
	}
	if (IsValid(PolyAudioConfig.SoundClass))
	{
		Voice->SoundClassOverride = PolyAudioConfig.SoundClass;
	}
	
	return Voice;
}

void UHexingPolyAudioComponent::CalculateOutput(float DeltaTime)
{
	float Mono = 0.0f;
	float Left = 0.0f;
	float Right = 0.0f;
	
	for (size_t i = 0; i < PolyAudioConfig.VoiceCount; i++)
	{
		Mono += Voices[i]->GetMonoOutput();
		Left += Voices[i]->GetLeftOutput();
		Right += Voices[i]->GetRightOutput();
	}

	Mono *= PolyAudioConfig.FollowerMultiplier;
	Left *= PolyAudioConfig.FollowerMultiplier;
	Right *= PolyAudioConfig.FollowerMultiplier;
	
	float MonoLag = Mono > MonoOutput ? PolyAudioConfig.FollowerLagUp : PolyAudioConfig.FollowerLagDown;
	float LeftLag = Left > LeftOutput ? PolyAudioConfig.FollowerLagUp : PolyAudioConfig.FollowerLagDown;
	float RightLag = Right > RightOutput ? PolyAudioConfig.FollowerLagUp : PolyAudioConfig.FollowerLagDown;
	
	MonoOutput = HexingMath->LerpSmooth(MonoOutput, Mono, DeltaTime, MonoLag * 0.5f);
	LeftOutput = HexingMath->LerpSmooth(LeftOutput, Left, DeltaTime, LeftLag * 0.5f);
	RightOutput = HexingMath->LerpSmooth(RightOutput, Right, DeltaTime, RightLag * 0.5f);
}
