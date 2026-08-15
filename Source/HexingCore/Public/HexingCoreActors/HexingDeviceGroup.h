// written by @julia.hx - published under MIT license

#pragma once

#include "HexingDevice.h"
#include "HexingDeviceGroup.generated.h"

// Collects HexingDevices into a group, with shared transport state.
// Propagates HexingSpace Token.
// Grouped Devices will read the Groups Input Tokens when not overriden/configured per Device.
UCLASS()
class HEXINGCORE_API AHexingDeviceGroup : public AHexingDevice
{
	GENERATED_BODY()
	
public:
	// AHexingDevice override begin
	AHexingDeviceGroup();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	// AHexingDevice override end

	// Collect attached Devices into this Group.
	UFUNCTION(BlueprintCallable)
	void CollectDevices();
	// Set this group on the grouped Devices.
	UFUNCTION(BlueprintCallable)
	void PropagateGroupToDevices();
	// Propagate HexingSpace Token to Instruments.
	UFUNCTION(BlueprintCallable)
	void PropagateHexingSpaceToken();

	UFUNCTION(BlueprintCallable)
	float ReadGroupScalar();
	UFUNCTION(BlueprintCallable)
	FVector ReadGroupSignal();

protected:
	void CollectDevicesIfEmpty();

	UPROPERTY()
	TArray<AHexingDevice*> Devices;
};
