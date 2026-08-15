// written by @julia.hx - published under MIT license

#include "HexingCoreActors/Util/HexingSignalJoiner.h"
#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingMathSubsystem.h"

AHexingSignalJoiner::AHexingSignalJoiner()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AHexingSignalJoiner::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(OutputSignalToken)) { return; }

	UHexingCoreSubsystem* HexingCore = GetWorld()->GetSubsystem<UHexingCoreSubsystem>();
	OutputSignalToken->Unbind();
	OutputSignalToken->Bind(this);
	HexingCore->RegisterActiveSignal(OutputSignalToken);

	if(IsValid(InputScalarTokenX)) { HexingCore->RegisterActiveScalar(InputScalarTokenX); }
	if(IsValid(InputScalarTokenY)) { HexingCore->RegisterActiveScalar(InputScalarTokenY); }
	if(IsValid(InputScalarTokenZ)) { HexingCore->RegisterActiveScalar(InputScalarTokenZ); }
}

void AHexingSignalJoiner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(!IsValid(OutputSignalToken)) { return; }

	float X = IsValid(InputScalarTokenX) ? InputScalarTokenX->Read() : 0.0f;
	float Y = IsValid(InputScalarTokenY) ? InputScalarTokenY->Read() : 0.0f;
	float Z = IsValid(InputScalarTokenZ) ? InputScalarTokenZ->Read() : 0.0f;

	FVector Signal = FVector(X, Y , Z);

	if (EasingMode != EHexingEasingMode::NoEasing)
	{
		Signal = UHexingMathSubsystem::EaseSignalByMode(EasingMode, Signal);
	}
	OutputSignalToken->Set(Signal, this);
}
