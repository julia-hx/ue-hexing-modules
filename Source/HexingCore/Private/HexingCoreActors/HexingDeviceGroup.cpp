// written by @julia.hx - published under MIT license

#include "HexingCoreActors/HexingDeviceGroup.h"
#include "HexingTokens/HexingSpaceToken.h"

AHexingDeviceGroup::AHexingDeviceGroup()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHexingDeviceGroup::BeginPlay()
{
	Super::BeginPlay();

	CollectDevices();
	PropagateGroupToDevices();
	PropagateHexingSpaceToken();
}

void AHexingDeviceGroup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AHexingDeviceGroup::CollectDevices()
{
	Devices.Empty();
	TArray<AActor*> AttachedActors;
	GetAttachedActors(AttachedActors);
	for (AActor* AttachedActor : AttachedActors)
	{
		if (Cast<AHexingDevice>(AttachedActor))
		{
			Devices.Add(Cast<AHexingDevice>(AttachedActor));
		}
	}
}

void AHexingDeviceGroup::PropagateGroupToDevices()
{
	CollectDevicesIfEmpty();
	for (AHexingDevice* Device : Devices)
	{
		if(!IsValid(Device)) { continue; }
		Device->SetGroup(this);
	}
}

void AHexingDeviceGroup::PropagateHexingSpaceToken()
{
	CollectDevicesIfEmpty();
	for (AHexingDevice* Device : Devices)
	{
		if (!IsValid(Device)) { continue; }
		if (IsValid(HexingSpace)) { Device->HexingSpace = HexingSpace; }
	}
}

float AHexingDeviceGroup::ReadGroupScalar()
{
	return ReadInputScalar();
}

FVector AHexingDeviceGroup::ReadGroupSignal()
{
	return ReadInputSignal();
}

void AHexingDeviceGroup::CollectDevicesIfEmpty()
{
	if (Devices.Num() <= 0)
	{
		CollectDevices();
	}
}
