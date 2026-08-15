// written by @julia.hx - published under MIT license

#include "HexingCoreActors/HexingDevice.h"
#include "HexingCoreActors/HexingDeviceGroup.h"
#include "HexingTokens/HexingMessageToken.h"
#include "HexingTokens/HexingPulseToken.h"
#include "HexingTokens/HexingSignalToken.h"
#include "HexingTokens/HexingScalarToken.h"
#include "HexingTokens/HexingSpaceToken.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"
#include "HexingCoreSubsystems/HexingMathSubsystem.h"

AHexingDevice::AHexingDevice()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AHexingDevice::BeginPlay()
{
	Super::BeginPlay();

	bDeviceReady = false;
	Init();
}

void AHexingDevice::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bDeviceActiveCache != bDeviceActive)
	{
		bDeviceActiveCache = bDeviceActive;
		OnDeviceActiveChanged(bDeviceActive);
	}
}

void AHexingDevice::Init()
{
	if (!IsValid(HexingSpace))
	{
		return;
	}

	UWorld* World = GetWorld();
	HexingCore = World->GetSubsystem<UHexingCoreSubsystem>();
	HexingDebug = World->GetSubsystem<UHexingDebugSubsystem>();
	HexingMath = World->GetSubsystem<UHexingMathSubsystem>();

	bDeviceReady = false;
	HexingCore->RegisterHexingDevice(HexingSpace, this);

	// Register configured HexingToken inputs.
	if (IsValid(InputScalar))
	{
		HexingCore->RegisterActiveScalar(InputScalar);
	}
	if (IsValid(InputSignal))
	{
		HexingCore->RegisterActiveSignal(InputSignal);
	}
	if (IsValid(InputPulse) && !bMultipleInputPulses)
	{
		HexingCore->RegisterPulseListener(InputPulse, this);
		HexingCore->RegisterActivePulse(InputPulse);

	}
	if (bMultipleInputPulses)
	{
		for (UHexingPulseToken* PulseToken : InputPulses)
		{
			if (!IsValid(PulseToken)) { continue; }
			HexingCore->RegisterPulseListener(PulseToken, this);
			HexingCore->RegisterActivePulse(PulseToken);
		}
	}
	if (IsValid(InputMessage) && !bMultipleInputMessages)
	{
		HexingCore->RegisterMessageListener(InputMessage, this);
		HexingCore->RegisterActiveMessage(InputMessage);
	}
	if (bMultipleInputMessages)
	{
		for (UHexingMessageToken* MessageToken : InputMessages)
		{
			if (!IsValid(MessageToken)) { continue; }
			HexingCore->RegisterMessageListener(MessageToken, this);
			HexingCore->RegisterActiveMessage(MessageToken);
		}
	}

	// Bind configured HexingToken outputs.
	if (IsValid(OutputScalar))
	{
		OutputScalar->Bind(this);
		HexingCore->RegisterActiveScalar(OutputScalar);
	}
	if (IsValid(OutputSignal))
	{
		OutputSignal->Bind(this);
		HexingCore->RegisterActiveSignal(OutputSignal);
	}
	if (IsValid(OutputPulse))
	{
		OutputPulse->Bind(this);
		HexingCore->RegisterActivePulse(OutputPulse);
		if (OutputPulse->CanManipulateFrom(this)) { OutputPulse->Reset(); }
	}
	if (IsValid(OutputMessage))
	{
		OutputMessage->Bind(this);
		HexingCore->RegisterActiveMessage(OutputMessage);
		if (OutputMessage->CanManipulateFrom(this)) { OutputMessage->Reset(); }
	}

	bDeviceActiveCache = bDeviceActive;
}

void AHexingDevice::SetGroup(AHexingDeviceGroup* DeviceGroup)
{
	if(!IsValid(DeviceGroup)) { return; }
	bDeviceGrouped = true;
	Group = DeviceGroup;
}

bool AHexingDevice::IsDeviceActive()
{
	if(!bDeviceGrouped) { return bDeviceActive; }
	if(!IsValid(Group)) 
	{ 
		bDeviceGrouped = false;
		return bDeviceActive;
	}
	return bDeviceActive && Group->IsDeviceActive();
}

FString AHexingDevice::GetDeviceName()
{
	FString DeviceNameString = DeviceName.ToString();
	return DeviceNameString == "HexingDevice" ? GetName() : DeviceNameString;
}

void AHexingDevice::SetInputTokensMask(const bool bShowScalar, const bool bShowSignal, const bool bShowPulse, const bool bShowMessage)
{
	bShowInputScalar = bShowScalar;
	bShowInputSignal = bShowSignal;
	bShowInputPulse = bShowPulse;
	bShowInputMessage = bShowMessage;
}

void AHexingDevice::SetOutputTokensMask(const bool bShowScalar, const bool bShowSignal, const bool bShowPulse, const bool bShowMessage)
{
	bShowOutputScalar = bShowScalar;
	bShowOutputSignal = bShowSignal;
	bShowOutputPulse = bShowPulse;
	bShowOutputMessage = bShowMessage;
}

float AHexingDevice::ReadInputScalar() const
{
	if(IsValid(InputScalar)) { return InputScalar->Read(); }
	if(bDeviceGrouped && IsValid(Group)) { return Group->ReadGroupScalar(); }
	return 0.0f;
}

FVector AHexingDevice::ReadInputSignal() const
{
	if (IsValid(InputSignal)) { return InputSignal->Read(); }
	if (bDeviceGrouped && IsValid(Group)) { return Group->ReadGroupSignal(); }
	return FVector::ZeroVector;
}

void AHexingDevice::SetOutputScalar(const float Value)
{
	if (!IsValid(OutputScalar)) { return; }
	OutputScalar->Set(Value, this);
}

float AHexingDevice::ReadOutputScalar() const
{
	if (!IsValid(OutputScalar)) { return 0.0f; }
	return OutputScalar->Read();
}

void AHexingDevice::SetOutputSignal(const FVector Value)
{
	if (!IsValid(OutputSignal)) { return; }
	OutputSignal->Set(Value, this);
}

FVector AHexingDevice::ReadOutputSignal() const
{
	if (!IsValid(OutputSignal)) { return FVector::ZeroVector; }
	return OutputSignal->Read();
}

void AHexingDevice::SetOutputPulse(const float Scalar, const FVector Signal)
{
	if (!IsValid(OutputPulse)) { return; }
	OutputPulse->Set(Scalar, Signal, this);
}

void AHexingDevice::SetOutputMessage(const FString Message)
{
	if(!IsValid(OutputMessage)) { return; }
	OutputMessage->Set(Message, this);
}

void AHexingDevice::BroadcastOutputPulse()
{
	if (!IsValid(OutputPulse)) { return; }
	HexingCore->BroadcastPulse(OutputPulse, this);
}

void AHexingDevice::BroadcastOutputMessage()
{
	if (!IsValid(OutputMessage)) { return; }
	HexingCore->BroadcastMessage(OutputMessage, this);
}
