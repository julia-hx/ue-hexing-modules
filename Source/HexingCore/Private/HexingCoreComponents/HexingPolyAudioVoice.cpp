// written by @julia.hx - published under MIT license

#include "HexingCoreComponents/HexingPolyAudioVoice.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"

UHexingPolyAudioVoice::UHexingPolyAudioVoice()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UHexingPolyAudioVoice::BeginPlay()
{
	Super::BeginPlay();

	MonoOutput = 0.0f;
	LeftOutput = 0.0f;
	RightOutput = 0.0f;

	MetasoundOutput = GetWorld()->GetSubsystem<UMetaSoundOutputSubsystem>();
	HexingCore = GetWorld()->GetSubsystem<UHexingCoreSubsystem>();
	HexingMath = GetWorld()->GetSubsystem<UHexingMathSubsystem>();
	HexingDebug = GetWorld()->GetSubsystem<UHexingDebugSubsystem>();
	
	OnMonoOutputChangedDelegate.BindUFunction(this, FName("OnMonoOutputChanged"));
	OnLeftOutputChangedDelegate.BindUFunction(this, FName("OnLeftOutputChanged"));
	OnRightOutputChangedDelegate.BindUFunction(this, FName("OnRightOutputChanged"));
}

void UHexingPolyAudioVoice::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsPlaying())
	{
		MonoOutput = 0.0f;
		LeftOutput = 0.0f;
		RightOutput = 0.0f;
	}
	else
	{
		MonoOutput = HexingMath->LerpSmooth(MonoOutput, MonoFollower, DeltaTime, HalfLife);
		LeftOutput = HexingMath->LerpSmooth(LeftOutput, LeftFollower, DeltaTime, HalfLife);
		RightOutput = HexingMath->LerpSmooth(RightOutput, RightFollower, DeltaTime, HalfLife);
	}
}

void UHexingPolyAudioVoice::WatchOutput()
{
	MetasoundOutput->WatchOutput(this, "UE.OutputFormat.Mono.Audio:0", OnMonoOutputChangedDelegate, "UE.Audio.EnvelopeFollower", "EnvelopeValue");
	MetasoundOutput->WatchOutput(this, "UE.OutputFormat.Stereo.Audio:0", OnLeftOutputChangedDelegate, "UE.Audio.EnvelopeFollower", "EnvelopeValue");
	MetasoundOutput->WatchOutput(this, "UE.OutputFormat.Stereo.Audio:1", OnRightOutputChangedDelegate, "UE.Audio.EnvelopeFollower", "EnvelopeValue");
}

void UHexingPolyAudioVoice::OnMonoOutputChanged(FName Name, const FMetaSoundOutput& Output)
{
	float Value;
	Output.Get(Value);
	MonoFollower = Value > Threshold ? Value : 0.0f;
}

void UHexingPolyAudioVoice::OnLeftOutputChanged(FName Name, const FMetaSoundOutput& Output)
{
	float Value;
	Output.Get(Value);
	LeftFollower = Value > Threshold ? Value : 0.0f;
}

void UHexingPolyAudioVoice::OnRightOutputChanged(FName Name, const FMetaSoundOutput& Output)
{
	float Value;
	Output.Get(Value);
	RightFollower = Value > Threshold ? Value : 0.0f;
}
