// written by @julia.hx - published under MIT license

#include "HexingCoreActors/HexingSpace.h"

#include "HexingCoreSettings.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"
#include "HexingCoreComponents/HexingPolyAudioComponent.h"

AHexingSpace::AHexingSpace()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHexingSpace::BeginPlay()
{
	Super::BeginPlay();
	
	if (!Token)
	{	
		return;
	}

	UWorld* World = GetWorld();
	HexingCore = World->GetSubsystem<UHexingCoreSubsystem>();
	HexingDebug = World->GetSubsystem<UHexingDebugSubsystem>();
	HexingMath = World->GetSubsystem<UHexingMathSubsystem>();

	HexingCore->RegisterHexingSpace(Token, this);
	Token->Reset();

	HexingCoreSettings = UHexingCoreSettings::Get();
}

void AHexingSpace::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!Token)
	{
		return;
	}

	switch (Token->TransportState)
	{
	case EHexingTransportState::None:
		SetTransportState(EHexingTransportState::Init);
		break;
	case EHexingTransportState::Init:
		if (bAutoplay)
		{
			SetTransportState(EHexingTransportState::PreparePlay);
		}
		break;
	case EHexingTransportState::PreparePlay:
		if(!bAutoplay) { break; }
		
		if (HexingCore->CheckIfHexingDevicesReady(Token) || PreparePlayTickCounter >= HexingCoreSettings->PreparePlayTickLimit)
		{
			SetTransportState(EHexingTransportState::Play);
		}
		else
		{
			PreparePlayTickCounter++;
			HexingDebug->LogMessage("Waiting for Hexing Devices..." + FString::FromInt(PreparePlayTickCounter));
		}
		break;
	default:
		break;
	}
}

void AHexingSpace::PreparePlay()
{
	PreparePlayTickCounter = 0;
	if (Token->TransportState != EHexingTransportState::PreparePlay)
	{
		SetTransportState(EHexingTransportState::PreparePlay);
	}
}

void AHexingSpace::Play()
{
	if (Token->TransportState != EHexingTransportState::Play)
	{
		SetTransportState(EHexingTransportState::Play);
	}
}

void AHexingSpace::Stop()
{
	if (Token->TransportState == EHexingTransportState::Play)
	{
		SetTransportState(EHexingTransportState::Stop);
	}
}

void AHexingSpace::UpdateToken(int32 Bar, int32 Beat)
{
	if(!IsValid(Token)) { return; }

	Token->Bar = Bar;
	Token->Beat = Beat;
}

void AHexingSpace::SetTransportState(EHexingTransportState State)
{
	Token->TransportState = State;
	switch (Token->TransportState)
	{
	case EHexingTransportState::Play:
		Execute_OnHexingPlay(this);
		break;
	case EHexingTransportState::Stop:
		Execute_OnHexingStop(this);
		break;
	default:
		break;
	}
	HexingCore->BroadcastTransportState(Token);
}
