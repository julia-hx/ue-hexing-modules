// written by @julia.hx - published under MIT license

#include "HexingCoreSubsystems/HexingCoreSubsystem.h"

#include <Curves/CurveFloat.h>
#include <Components/AudioComponent.h>

#include "HexingCoreSubsystems/HexingMathSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"
#include "HexingCoreActors/HexingSpace.h"
#include "HexingCoreActors/HexingDevice.h"
#include "HexingTokens/HexingMessageToken.h"
#include "HexingTokens/HexingPulseToken.h"
#include "HexingTokens/HexingScalarToken.h"
#include "HexingTokens/HexingSignalToken.h"
#include "HexingTokens/HexingSpaceToken.h"
#include "HexingTokens/HexingModulatableToken.h"
#include "HexingCoreInterfaces/HexingMessageListener.h"
#include "HexingCoreInterfaces/HexingPulseListener.h"
#include "HexingCoreInterfaces/HexingTransportEvents.h"
#include "HexingCoreDatatypes/HexingCoreEnums.h"
#include "HexingCoreSettings.h"

void UHexingCoreSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	HexingDebug = GetWorld()->GetSubsystem<UHexingDebugSubsystem>();
	InitCollections();
	InitAnimationCurves();
	
	HexingDebug->LogMessage("HexingCore Init");
}

void UHexingCoreSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	TickTokenModulations(DeltaTime);
}

void UHexingCoreSubsystem::Deinitialize()
{
	Super::Deinitialize();
	InitCollections();
	
	HexingDebug->LogMessage("HexingCore De-Init");
}

bool UHexingCoreSubsystem::IsTickable() const
{
	return true;
}

TStatId UHexingCoreSubsystem::GetStatId() const
{
	return GetStatID();
}

void UHexingCoreSubsystem::InitCollections()
{
	ActiveScalars.Empty();
	ActiveSignals.Empty();
	ActivePulses.Empty();
	ActiveMessages.Empty();

	HexingPulseListeners.Empty();
	HexingMessageListeners.Empty();

	ModulationConfigs.Empty();
	ActiveModulatableTokens.Empty();
}

void UHexingCoreSubsystem::RegisterHexingSpace(UHexingSpaceToken* Token, AHexingSpace* HexingSpace)
{
	if (!Token || !HexingSpace) { return; }
	if (HexingSpaces.Contains(Token)) { return; }

	HexingSpaces.Add(Token, HexingSpace);
}

TArray<UHexingSpaceToken*> UHexingCoreSubsystem::GetRegisteredHexingSpaceTokens()
{
	TArray<UHexingSpaceToken*> RegisteredHexingTokens;

	for (TTuple<UHexingSpaceToken*, AHexingSpace*> TokenSpacePair : HexingSpaces)
	{
		if(!IsValid(TokenSpacePair.Key)) { continue; }
		RegisteredHexingTokens.Add(TokenSpacePair.Key);
	}

	return RegisteredHexingTokens;
}

AHexingSpace* UHexingCoreSubsystem::GetHexingSpaceActor(UHexingSpaceToken* Token)
{
	if(!HexingSpaces.Contains(Token)) { return nullptr; }

	return HexingSpaces[Token];
}

void UHexingCoreSubsystem::RegisterHexingDevice(UHexingSpaceToken* HexingSpace, AHexingDevice* HexingDevice)
{
	if (!HexingSpace || !HexingDevice) { return; }
	if (!HexingDevices.Contains(HexingSpace))
	{ 
		FHexingActorCollection DeviceCollection;
		HexingDevices.Add(HexingSpace, DeviceCollection);
	}
	if(HexingDevices[HexingSpace].Items.Contains(HexingDevice)) { return; }

	HexingDevices[HexingSpace].Items.Add(HexingDevice);
	RegisterTransportFollower(HexingSpace, HexingDevice);
}

int32 UHexingCoreSubsystem::GetHexingDeviceCount(UHexingSpaceToken* HexingSpace)
{
	if (!IsValid(HexingSpace) || !HexingDevices.Contains(HexingSpace))
	{
		return 0;
	}

	return HexingDevices[HexingSpace].Items.Num();
}

TArray<AHexingDevice*> UHexingCoreSubsystem::GetRegisteredDevices(UHexingSpaceToken* HexingSpace)
{
	TArray<AHexingDevice*> RegisteredDevices;
	
	if(!IsValid(HexingSpace) || !HexingDevices.Contains(HexingSpace))
	{ 
		return RegisteredDevices;
	}

	for (AActor* DeviceActor : HexingDevices[HexingSpace].Items)
	{
		if(!IsValid(DeviceActor) || !Cast<AHexingDevice>(DeviceActor)) { continue; }

		RegisteredDevices.Add(Cast<AHexingDevice>(DeviceActor));
	}

	return RegisteredDevices;
}

void UHexingCoreSubsystem::RegisterTransportFollower(UHexingSpaceToken* HexingSpace, AActor* Follower)
{
	if (!HexingSpace || !Follower) { return; }
	if (!Follower->Implements<UHexingTransportEvents>())
	{
		return;
	}
	if(!HexingTransportFollowers.Contains(HexingSpace))
	{ 
		FHexingActorCollection ActorCollection;
		HexingTransportFollowers.Add(HexingSpace, ActorCollection);
	}
	if(HexingTransportFollowers[HexingSpace].Items.Contains(Follower)) { return; }

	HexingTransportFollowers[HexingSpace].Items.Add(Follower);
}

bool UHexingCoreSubsystem::CheckIfHexingDevicesReady(UHexingSpaceToken* HexingSpace)
{
	if(!HexingSpace) { return false; }
	if(!HexingDevices.Contains(HexingSpace)) { return true; }

	for (AActor* Device: HexingDevices[HexingSpace].Items)
	{
		bool IsReady = Cast<AHexingDevice>(Device)->IsDeviceReady();
		if(!IsReady) { return false; } 
	}

	return true;
}

void UHexingCoreSubsystem::BroadcastTransportState(UHexingSpaceToken* HexingSpace)
{
	if(!HexingSpace || !HexingTransportFollowers.Contains(HexingSpace)) { return; }

	HexingTransportFollowers[HexingSpace].Prune();

	switch (HexingSpace->TransportState)
	{
		case EHexingTransportState::Init:
			for (AActor* Follower : HexingTransportFollowers[HexingSpace].Items)
			{
				Cast<IHexingTransportEvents>(Follower)->Execute_OnHexingInit(Follower);;
			}
			break;
		case EHexingTransportState::PreparePlay:
			for (AActor* Follower : HexingTransportFollowers[HexingSpace].Items)
			{
				Cast<IHexingTransportEvents>(Follower)->Execute_OnHexingPreparePlay(Follower);;
			}
			break;
		case EHexingTransportState::Play:
			for (AActor* Follower : HexingTransportFollowers[HexingSpace].Items)
			{
				Cast<IHexingTransportEvents>(Follower)->Execute_OnHexingPlay(Follower);
			}
			break;
		case EHexingTransportState::Stop:
			for (AActor* Follower : HexingTransportFollowers[HexingSpace].Items)
			{
				Cast<IHexingTransportEvents>(Follower)->Execute_OnHexingStop(Follower);
			}
			break;
		default:
			break;
	}
}

void UHexingCoreSubsystem::RegisterActiveSignal(UHexingSignalToken* SignalToken)
{
	if(!IsValid(SignalToken) || ActiveSignals.Contains(SignalToken)) { return; }
	ActiveSignals.Add(SignalToken);
	ActiveModulatableTokens.Add(SignalToken);
}

void UHexingCoreSubsystem::RegisterActiveScalar(UHexingScalarToken* ScalarToken)
{
	if (!IsValid(ScalarToken) || ActiveScalars.Contains(ScalarToken)) { return; }
	ActiveScalars.Add(ScalarToken);
	ActiveModulatableTokens.Add(ScalarToken);
}

FVector UHexingCoreSubsystem::ReadSignal(UHexingSignalToken* Token)
{
	if(!IsValid(Token)) { return FVector::ZeroVector; }
	return Token->Read();
}

float UHexingCoreSubsystem::ReadScalar(UHexingScalarToken* Token)
{
	if (!IsValid(Token)) { return 0.0f; }
	return Token->Read();
}

TArray<UHexingSignalToken*> UHexingCoreSubsystem::GetActiveSignalTokens()
{
	PruneArray<UHexingSignalToken*>(ActiveSignals);
	return ActiveSignals;
}

TArray<UHexingScalarToken*> UHexingCoreSubsystem::GetActiveScalarTokens()
{
	PruneArray<UHexingScalarToken*>(ActiveScalars);
	return ActiveScalars;
}

void UHexingCoreSubsystem::RegisterTokenModulation(FHexingTokenModulationConfig Config)
{
	if (!IsValid(Config.Source.Get()) || !IsValid(Config.Target.Get())) { return; }
	ModulationConfigs.Add(Config);
	if (!ActiveModulatableTokens.Contains(Config.Source)) { ActiveModulatableTokens.Add(Config.Source.Get()); }
	if (!ActiveModulatableTokens.Contains(Config.Target)) { ActiveModulatableTokens.Add(Config.Target.Get()); }
}

void UHexingCoreSubsystem::TickTokenModulations(float DeltaTime)
{
	for (const auto Token : ActiveModulatableTokens)
	{
		if (!IsValid(Token)) { continue; }
		Token->ResetModulationInputs();
		Token->TickModulationOutput(DeltaTime);
	}

	for (const auto Config : ModulationConfigs)
	{
		if (!IsValid(Config.Source.Get()) || !IsValid(Config.Target.Get())) { continue; }
		
		Config.Target->ApplyModulationInput(Config.Source->GetModulationOutputData(), Config.Weight, Config.bMultiplicative);
	}

	for (const auto Token : ActiveModulatableTokens)
	{
		if (!IsValid(Token)) { continue; }
		Token->TickValue(DeltaTime);
	}
}

void UHexingCoreSubsystem::RegisterPulseListener(UHexingPulseToken* PulseToken, AActor* Listener)
{
	if(!PulseToken || !IsValid(Listener)) { return; }
	if (!HexingPulseListeners.Contains(PulseToken))
	{
		FHexingActorCollection ListenerCollection;
		HexingPulseListeners.Add(PulseToken, ListenerCollection);
	}
	if (HexingPulseListeners[PulseToken].Items.Contains(Listener)) { return; }

	HexingPulseListeners[PulseToken].Items.Add(Listener);
}

void UHexingCoreSubsystem::BroadcastPulse(UHexingPulseToken* PulseToken, UObject* Broadcaster)
{
	if(!PulseToken || !PulseToken->CanManipulateFrom(Broadcaster)) { return; }
	
	// C++ delegate.
	PulseToken->OnPulseDelegate.Broadcast(PulseToken, PulseToken->Scalar, PulseToken->Signal);

	// BP Interface Listeners.
	if(!HexingPulseListeners.Contains(PulseToken)) { return; }
	HexingPulseListeners[PulseToken].Prune();
	for (AActor* Listener : HexingPulseListeners[PulseToken].Items)
	{
		Cast<IHexingPulseListener>(Listener)->Execute_OnHexingPulse(Listener, PulseToken, PulseToken->Scalar, PulseToken->Signal);
	}
}

TArray<AActor*> UHexingCoreSubsystem::GetPulseListenersForToken(UHexingPulseToken* PulseToken)
{
	TArray<AActor*> PulseListeners;
	
	if(!IsValid(PulseToken) || !HexingPulseListeners.Contains(PulseToken))
	{ 
		return PulseListeners;
	}

	for (AActor* Listener : HexingPulseListeners[PulseToken].Items)
	{
		if (!IsValid(Listener)) { continue; }
		PulseListeners.Add(Listener);
	}

	return PulseListeners;
}

void UHexingCoreSubsystem::RegisterMessageListener(UHexingMessageToken* MessageToken, AActor* Listener)
{
	if (!MessageToken || !IsValid(Listener)) { return; }
	if (!HexingMessageListeners.Contains(MessageToken))
	{
		FHexingActorCollection ListenerCollection;
		HexingMessageListeners.Add(MessageToken, ListenerCollection);
	}
	if (HexingMessageListeners[MessageToken].Items.Contains(Listener)) { return; }
	
	HexingMessageListeners[MessageToken].Items.Add(Listener);
}

void UHexingCoreSubsystem::BroadcastMessage(UHexingMessageToken* MessageToken, UObject* Broadcaster)
{
	if (!MessageToken || !MessageToken->CanManipulateFrom(Broadcaster)) { return; }

	// C++ delegate.
	MessageToken->OnMessageDelegate.Broadcast(MessageToken, MessageToken->Value);

	// BP Interface Listeners.
	if(!HexingMessageListeners.Contains(MessageToken)) { return; }
	HexingMessageListeners[MessageToken].Prune();
	for (AActor* Listener : HexingMessageListeners[MessageToken].Items)
	{
		Cast<IHexingMessageListener>(Listener)->Execute_OnHexingMessage(Listener, MessageToken, MessageToken->Value);
	}
}

TArray<AActor*> UHexingCoreSubsystem::GetMessageListenersForToken(UHexingMessageToken* MessageToken)
{
	TArray<AActor*> MessageListeners;

	if (!IsValid(MessageToken) || !HexingMessageListeners.Contains(MessageToken))
	{
		return MessageListeners;
	}

	for (AActor* Listener : HexingMessageListeners[MessageToken].Items)
	{
		if (!IsValid(Listener)) { continue; }
		MessageListeners.Add(Listener);
	}

	return MessageListeners;
}

void UHexingCoreSubsystem::RegisterActivePulse(UHexingPulseToken* PulseToken)
{
	if(!IsValid(PulseToken) || ActivePulses.Contains(PulseToken)) { return; }
	ActivePulses.Add(PulseToken);
}

void UHexingCoreSubsystem::RegisterActiveMessage(UHexingMessageToken* MessageToken)
{
	if(!IsValid(MessageToken) || ActiveMessages.Contains(MessageToken)) { return; }
	ActiveMessages.Add(MessageToken);
}

TArray<UHexingPulseToken*> UHexingCoreSubsystem::GetActivePulseTokens()
{
	PruneArray<UHexingPulseToken*>(ActivePulses);
	return ActivePulses;
}

TArray<UHexingMessageToken*> UHexingCoreSubsystem::GetActiveMessageTokens()
{
	PruneArray<UHexingMessageToken*>(ActiveMessages);
	return ActiveMessages;
}

void UHexingCoreSubsystem::PlayScalarAnimationEvent(UPARAM(ref)FHexingScalarAnimEvent& Event, UPARAM(ref)FHexingScalarAnimEventConfig Config, const float WorldTime)
{
	Event.Config = Config;
	Event.Play(WorldTime);
}

FHexingScalarAnimEventConfig UHexingCoreSubsystem::ModulateScalarAnimationConfig(FHexingScalarAnimEventConfig Config,
	const float AmplitudeModulation, const float DurationModulation, const bool Multiplicative)
{
	FHexingScalarAnimEventConfig ModulatedConfig;
	ModulatedConfig.Amplitude = Multiplicative ? Config.Amplitude * AmplitudeModulation : Config.Amplitude + AmplitudeModulation;
	ModulatedConfig.Duration = Multiplicative ? Config.Duration * DurationModulation : Config.Duration + DurationModulation;
	return ModulatedConfig;
}

float UHexingCoreSubsystem::ReadScalarAnimationEvent(FHexingScalarAnimEvent Event)
{
	return Event.Value;
}

void UHexingCoreSubsystem::PlaySignalAnimationEvent(UPARAM(ref)FHexingSignalAnimEvent& Event, UPARAM(ref)FHexingSignalAnimEventConfig Config, const float WorldTime)
{
	Event.Config = Config;
	Event.Play(WorldTime);
}

FHexingSignalAnimEventConfig UHexingCoreSubsystem::ModulateSignalAnimationConfig(FHexingSignalAnimEventConfig Config,
	const FVector AmplitudeModulation, const FVector DurationModulation, const bool Multiplicative)
{
	FHexingSignalAnimEventConfig ModulatedConfig;
	ModulatedConfig.ConfigX = ModulateScalarAnimationConfig(Config.ConfigX, AmplitudeModulation.X, DurationModulation.X, Multiplicative);
	ModulatedConfig.ConfigY = ModulateScalarAnimationConfig(Config.ConfigY, AmplitudeModulation.Y, DurationModulation.Y, Multiplicative);
	ModulatedConfig.ConfigZ = ModulateScalarAnimationConfig(Config.ConfigZ, AmplitudeModulation.Z, DurationModulation.Z, Multiplicative);
	return ModulatedConfig;
}

FVector UHexingCoreSubsystem::ReadSignalAnimationEvent(FHexingSignalAnimEvent Event)
{
	return Event.Value;
}

void UHexingCoreSubsystem::TickScalarAnimationEvent(UPARAM(ref)FHexingScalarAnimEvent& Event, const float WorldTime)
{
	float AnimEventValue = 0.0f;

	if (Event.Config.Duration < 0.1f) { Event.Config.Duration = 0.1f; }
	Event.Delta = FMath::Clamp((WorldTime - Event.StartTime) / Event.Config.Duration, 0.0f, 1.0f);
	if (Event.Config.EasingMode != EHexingEasingMode::NoEasing) { Event.Delta = UHexingMathSubsystem::EaseScalarByMode(Event.Config.EasingMode, Event.Delta); }

	if (Event.Delta >= 1.0f)
	{
		Event.Reset();
		return;
	}

	Event.Delta = Event.Config.bReverse ? 1.0f - Event.Delta : Event.Delta;

	if (Event.Config.EventType == EHexingAnimationType::AnimCurve && IsValid(Event.Config.Curve))
	{
		AnimEventValue = Event.Config.Curve->GetFloatValue(Event.Delta);
	}
	else
	{
		AnimEventValue = EvaluateAnimationCurve(Event.Config.EventType, Event.Delta);
	}

	AnimEventValue = FMath::Clamp(AnimEventValue, -1.0f, 1.0f);
	AnimEventValue = Event.Config.bInvert ? 1.0 - AnimEventValue : AnimEventValue;
	AnimEventValue *= Event.Config.Amplitude;
	Event.Value = AnimEventValue;
}

void UHexingCoreSubsystem::TickSignalAnimationEvent(UPARAM(ref)FHexingSignalAnimEvent& Event, const float WorldTime)
{
	float X = 0.0f;
	float Y = 0.0f;
	float Z = 0.0f;
	
	if (Event.bIsPlaying && !Event.AnimEventX.bIsPlaying && !Event.AnimEventY.bIsPlaying && !Event.AnimEventZ.bIsPlaying)
	{
		Event.Reset();
		return;
	}

	if (Event.AnimEventX.bIsPlaying)
	{
		TickScalarAnimationEvent(Event.AnimEventX, WorldTime);
		X = Event.AnimEventX.Value;
	}
	if (Event.AnimEventY.bIsPlaying)
	{
		TickScalarAnimationEvent(Event.AnimEventY, WorldTime);
		Y = Event.AnimEventY.Value;
	}
	if (Event.AnimEventZ.bIsPlaying)
	{
		TickScalarAnimationEvent(Event.AnimEventZ, WorldTime);
		Z = Event.AnimEventZ.Value;
	}

	Event.Value = FVector(X, Y, Z);
}

float UHexingCoreSubsystem::EvaluateAnimationCurve(EHexingAnimationType AnimationType, float Delta)
{
	Delta = FMath::Clamp(Delta, 0.0f, 1.0f);
	if(!HexingAnimationCurves.Contains(AnimationType) || !IsValid(HexingAnimationCurves[AnimationType])) { return Delta; }
	return HexingAnimationCurves[AnimationType]->GetFloatValue(Delta);
}

FHexingScalarAnimEventConfig UHexingCoreSubsystem::MakeScalarPopAnimConfig(const float Amplitude,
	const float Duration,
	const TEnumAsByte<EHexingEasingMode> EasingMode)
{
	FHexingScalarAnimEventConfig Config;
	Config.EventType = Pop;
	Config.Amplitude = Amplitude;
	Config.Duration = Duration;
	Config.EasingMode = EasingMode;
	
	return Config;
}

FHexingScalarAnimEventConfig UHexingCoreSubsystem::MakeScalarPinchAnimConfig(const float Amplitude,
	const float Duration,
	const TEnumAsByte<EHexingEasingMode> EasingMode)
{
	FHexingScalarAnimEventConfig Config;
	Config.EventType = Pinch;
	Config.Amplitude = Amplitude;
	Config.Duration = Duration;
	Config.EasingMode = EasingMode;
	return Config;
}

FHexingSignalAnimEventConfig UHexingCoreSubsystem::MakeSignalPopAnimConfig(const FVector& Amplitudes,
	const FVector& Durations,
	const TEnumAsByte<EHexingEasingMode> EasingMode)
{
	FHexingSignalAnimEventConfig Config;
	Config.ConfigX = MakeScalarPopAnimConfig(Amplitudes.X, Durations.X, EasingMode);
	Config.ConfigY = MakeScalarPopAnimConfig(Amplitudes.Y, Durations.Y, EasingMode);
	Config.ConfigZ = MakeScalarPopAnimConfig(Amplitudes.Z, Durations.Z, EasingMode);
	return Config;
}

FHexingSignalAnimEventConfig UHexingCoreSubsystem::MakeSignalPinchAnimConfig(const FVector& Amplitudes,
	const FVector& Durations,
	const TEnumAsByte<EHexingEasingMode> EasingMode)
{
	FHexingSignalAnimEventConfig Config;
	Config.ConfigX = MakeScalarPinchAnimConfig(Amplitudes.X, Durations.X, EasingMode);
	Config.ConfigY = MakeScalarPinchAnimConfig(Amplitudes.Y, Durations.Y, EasingMode);
	Config.ConfigZ = MakeScalarPinchAnimConfig(Amplitudes.Z, Durations.Z, EasingMode);

	return Config;
}

void UHexingCoreSubsystem::InitAnimationCurves()
{
	UHexingCoreSettings* Settings = UHexingCoreSettings::Get();
	if(!IsValid(Settings)) { return; }
	
	for (const TTuple<EHexingAnimationType, FSoftObjectPath> CurvePathMapping : Settings->AnimationCurves)
	{
		UCurveFloat* Curve = Cast<UCurveFloat>(CurvePathMapping.Value.TryLoad());
		if(!IsValid(Curve) || HexingAnimationCurves.Contains(CurvePathMapping.Key)) { continue; }
		HexingAnimationCurves.Add(CurvePathMapping.Key, Curve);
	}
}

void UHexingCoreSubsystem::SetHexingDeviceParameters(UAudioComponent* AudioComponent, const float ScalarValue,
	const FVector SignalValue)
{
	if (!IsValid(AudioComponent)) { return; }

	AudioComponent->SetFloatParameter("Hexing.Device.Scalar", ScalarValue);
	AudioComponent->SetFloatParameter("Hexing.Device.SignalX", SignalValue.X);
	AudioComponent->SetFloatParameter("Hexing.Device.SignalY", SignalValue.Y);
	AudioComponent->SetFloatParameter("Hexing.Device.SignalZ", SignalValue.Z);
}

void UHexingCoreSubsystem::SetHexingTransportParameters(UAudioComponent* AudioComponent,
	const UHexingSpaceToken* HexingSpace)
{
	if (!IsValid(AudioComponent) || !IsValid(HexingSpace)) { return; }

	AudioComponent->SetFloatParameter("Hexing.Transport.Bpm", HexingSpace->Bpm);
	AudioComponent->SetIntParameter("Hexing.Transport.Bar", HexingSpace->Bar);
	AudioComponent->SetIntParameter("Hexing.Transport.Beat", HexingSpace->Beat);
}

int UHexingCoreSubsystem::FindTokenInArray(UHexingToken* Token, const TArray<UHexingToken*>& TokenArray)
{
	if(!IsValid(Token)) { return -1; }
	
	for (int32 i = 0; i < TokenArray.Num(); i++)
	{
		if(!IsValid(TokenArray[i]) || !CompareToken(Token, TokenArray[i])) { continue; }
		// Return Token index in Array on successful comparison.
		return i;
	}
	
	return -1;
}

bool UHexingCoreSubsystem::CompareToken(UHexingToken* TokenA, UHexingToken* TokenB)
{
	return TokenA == TokenB;
}

FString UHexingCoreSubsystem::TransportStateToString(EHexingTransportState State)
{
	FString SpaceTransportState;

	switch (State)
	{
	case EHexingTransportState::Init:
		SpaceTransportState = "Init";
		break;
	case EHexingTransportState::PreparePlay:
		SpaceTransportState = "PreparePlay";
		break;
	case EHexingTransportState::Play:
		SpaceTransportState = "Play";
		break;
	case EHexingTransportState::Stop:
		SpaceTransportState = "Stop";
		break;
	default:
		break;
	}

	return SpaceTransportState;
}

FString UHexingCoreSubsystem::SignalToString(FVector Signal)
{
	return "X: " + FString::SanitizeFloat(Signal.X) + " Y: " + FString::SanitizeFloat(Signal.Y) + " Z: " + FString::SanitizeFloat(Signal.Z);
}

void UHexingCoreSubsystem::TickSelectionIndex(FHexingSelectionState& OutReaderState, EHexingSelectionMode Mode, UHexingScalarToken* ScalarToken)
{
	float ScalarValue = IsValid(ScalarToken) ? ScalarToken->Read() : 0.0f;
	return TickSelectionIndexNoPtr(OutReaderState, Mode, ScalarValue);
}

void UHexingCoreSubsystem::TickSelectionIndexNoPtr(FHexingSelectionState& OutReaderState, EHexingSelectionMode Mode, float ScalarValue)
{
	switch (Mode)
	{
	case EHexingSelectionMode::Static:
		OutReaderState.Index = 0;
		break;
	case EHexingSelectionMode::Cycle:
		OutReaderState.Index = OutReaderState.Index >= OutReaderState.Size - 1 ? 0 : OutReaderState.Index + 1;
		break;
	case EHexingSelectionMode::Sequence:
		if (OutReaderState.SequenceSize == 0)
		{
			OutReaderState.Index = 0;
			break;
		}
		OutReaderState.SequenceIndex = OutReaderState.SequenceIndex >= OutReaderState.SequenceSize - 1 ? 0 : OutReaderState.SequenceIndex + 1;
		OutReaderState.Index = OutReaderState.Sequence[OutReaderState.SequenceIndex];
		break;
	case EHexingSelectionMode::Random:
		OutReaderState.Index = FMath::RandRange(0, OutReaderState.Size - 1);
		break;
	case EHexingSelectionMode::Shuffle:
		if (OutReaderState.SequenceIndex >= OutReaderState.Size - 1)
		{
			OutReaderState.SequenceIndex = 0;
			UHexingMathSubsystem::ShuffleArray<int32>(OutReaderState.ShuffleSequence);
		}
		else
		{
			OutReaderState.SequenceIndex++;
		}
		OutReaderState.Index = OutReaderState.ShuffleSequence[OutReaderState.SequenceIndex];
		break;
	case EHexingSelectionMode::Scalar:
		float SelectionScalar = FMath::Clamp(ScalarValue, -1.0f, 1.0f);
		SelectionScalar = UHexingMathSubsystem::BipolarToUnipolarScalar(SelectionScalar);
		OutReaderState.Index = SelectionScalar >= 0.98f ? OutReaderState.Size - 1 : FMath::RoundHalfFromZero((float)OutReaderState.Size - 1) * SelectionScalar;
		break;
	}
}

FHexingTransformData UHexingCoreSubsystem::MakeHexingTransformData(const FVector Location, const FVector Rotation, const FVector Scale)
{
	return FHexingTransformData(Location, Rotation, Scale);
}

FHexingTransformData UHexingCoreSubsystem::MakeHexingTransformDataUniform(const float Location, const float Rotation, const float Scale)
{
	return FHexingTransformData(Location, Rotation, Scale);
}

FHexingTransformData UHexingCoreSubsystem::MakeHexingTransformDataFromUETransform(const FTransform& Transform)
{
	const FVector LocationMeters = Transform.GetLocation() / 100.0f;
	FRotator Rotator = Transform.GetRotation().Rotator();
	const FVector RotationTurns = RotatorToTurns(Transform.GetRotation().Rotator());
	const FVector Scale = Transform.GetScale3D();

	return FHexingTransformData(LocationMeters, RotationTurns, Scale);
}

FTransform UHexingCoreSubsystem::MakeUETransformFromHexingTransformData(FHexingTransformData TransformData)
{
	return FTransform(FQuat::MakeFromRotator(TransformData.GetRotator()), TransformData.GetLocationUnits(), TransformData.GetScale());
}

FVector UHexingCoreSubsystem::RotatorToTurns(const FRotator Rotator)
{
	return FVector(Rotator.Roll / 360.0f, Rotator.Pitch / 360.0f, Rotator.Yaw / 360.0f);
}

FRotator UHexingCoreSubsystem::TurnsToRotator(const FVector RotationTurns)
{
	FRotator Rotator;
	Rotator.Roll = RotationTurns.X * 360.0f;
	Rotator.Pitch = RotationTurns.Y * 360.0f;
	Rotator.Yaw = RotationTurns.Z * 360.0f;
	return Rotator;
}

void UHexingCoreSubsystem::SetHexingTransformLocation(UPARAM(ref)FHexingTransformData& TransformData, const FVector LocationMeters)
{
	TransformData.SetLocation(LocationMeters);
}

void UHexingCoreSubsystem::SetHexingTransformRotation(UPARAM(ref)FHexingTransformData& TransformData, const FVector RotationTurns)
{
	TransformData.SetRotation(RotationTurns);
}

void UHexingCoreSubsystem::SetHexingTransformScale(UPARAM(ref)FHexingTransformData& TransformData, const FVector ScaleMultiplier)
{
	TransformData.SetScale(ScaleMultiplier);
}
