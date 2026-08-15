// written by @julia.hx - published under MIT license

#include "HexingCoreActors/Util/HexingDeviceActivator.h"

AHexingDeviceActivator::AHexingDeviceActivator()
{
	PrimaryActorTick.bCanEverTick = true;
	
}

void AHexingDeviceActivator::BeginPlay()
{
	Super::BeginPlay();

}

void AHexingDeviceActivator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Device evaluation implemented in BP
}

void AHexingDeviceActivator::EvaluateDevices()
{
	const float ScalarValue = ReadInputScalar();

	for (const TTuple<AHexingDevice*, FVector2D> Range : Devices)
	{
		if (!IsValid(Range.Key)) { continue; }
		EvaluateDeviceRange(Range.Key, Range.Value, ScalarValue);
	}
}

void AHexingDeviceActivator::EvaluateDeviceRange(AHexingDevice* Device, FVector2D Range, float ScalarValue)
{
	const bool bShouldBeActive = ScalarValue >= Range.X && ScalarValue <= Range.Y;
	if (const bool bIsActive = Device->IsDeviceActive(); bShouldBeActive == bIsActive) { return; }
	Device->SetDeviceActive(bShouldBeActive);
}
