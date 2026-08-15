// written by @julia.hx - published under MIT license

#include "HexingCoreActors/Util/HexingSignalSplitter.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingMathSubsystem.h"

AHexingSignalSplitter::AHexingSignalSplitter()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHexingSignalSplitter::BeginPlay()
{
	Super::BeginPlay();
	
	if(!IsValid(InputSignalToken)) { return; }

	UHexingCoreSubsystem* HexingCore = GetWorld()->GetSubsystem<UHexingCoreSubsystem>();

	if (IsValid(OutputScalarTokenX))
	{
		OutputScalarTokenX->Unbind();
		OutputScalarTokenX->Bind(this);
		if (IsValid(HexingCore))
		{
			HexingCore->RegisterActiveScalar(OutputScalarTokenX);
		}
	}

	if (IsValid(OutputScalarTokenY))
	{
		OutputScalarTokenY->Unbind();
		OutputScalarTokenY->Bind(this);
		if (IsValid(HexingCore))
		{
			HexingCore->RegisterActiveScalar(OutputScalarTokenY);
		}
	}

	if (IsValid(OutputScalarTokenZ))
	{
		OutputScalarTokenZ->Unbind();
		OutputScalarTokenZ->Bind(this);
		if (IsValid(HexingCore))
		{
			HexingCore->RegisterActiveScalar(OutputScalarTokenZ);
		}
	}
}

void AHexingSignalSplitter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(InputSignalToken)) { return; }

	FVector Signal = InputSignalToken->Read();

	if (EasingMode != EHexingEasingMode::NoEasing)
	{
		Signal = UHexingMathSubsystem::EaseSignalByMode(EasingMode, Signal);
	}

	if (IsValid(OutputScalarTokenX))
	{
		OutputScalarTokenX->Set(Signal.X, this);
	}
	if (IsValid(OutputScalarTokenY))
	{
		OutputScalarTokenY->Set(Signal.Y, this);
	}
	if (IsValid(OutputScalarTokenZ))
	{
		OutputScalarTokenZ->Set(Signal.Z, this);
	}
}
