// written by @julia.hx - published under MIT license

#pragma once

#include <UObject/Interface.h>
#include "HexingTransportEvents.generated.h"

// Use to receive transport events from a HexingSpace.
UINTERFACE(MinimalAPI, Blueprintable)
class UHexingTransportEvents : public UInterface
{
	GENERATED_BODY()
};

class IHexingTransportEvents
{
	GENERATED_BODY()

public:
	// This is run as an additional init step after BeginPlay. 
	// Use this for setup that depends on things like HexingSpaces and other Devices to be registered to subsystems,
	// or any other BeginPlay setup having run.
	UFUNCTION(BlueprintImplementableEvent, meta = (Category = "HexingTransportEvents", DisplayName = "HexingInit"))
	void OnHexingInit();
	// This tells Hexing Transport Followers to do any Quartz setup they need before a HexingSpace starts playing.
	// HexingDevices can call FlagAsReady once they are done.
	UFUNCTION(BlueprintImplementableEvent, meta = (Category = "HexingTransportEvents", DisplayName = "HexingPreparePlay"))
	void OnHexingPreparePlay();
	// Fires after a HexingSpace has started playing.
	UFUNCTION(BlueprintImplementableEvent, meta = (Category = "HexingTransportEvents", DisplayName = "HexingPlay"))
	void OnHexingPlay();
	// Fires after a HexingSpace has stopped playing.
	UFUNCTION(BlueprintImplementableEvent, meta = (Category = "HexingTransportEvents", DisplayName = "HexingStop"))
	void OnHexingStop();
};
