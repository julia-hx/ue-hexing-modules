// written by @julia.hx - published under MIT license

#pragma once

#include <GameFramework/Actor.h>
#include "HexingCoreInterfaces/HexingTransportEvents.h"
#include "HexingCoreInterfaces/HexingMessageListener.h"
#include "HexingCoreInterfaces/HexingPulseListener.h"
#include "HexingDevice.generated.h"

class UHexingCoreSubsystem;
class UHexingDebugSubsystem;
class UHexingMathSubsystem;
class AHexingDeviceGroup;
class UHexingSpaceToken;
class UHexingScalarToken;
class UHexingSignalToken;
class UHexingPulseToken;
class UHexingMessageToken;

// A HexingDevice is a HexingActor that follows HexingTransport events from a HexingSpace.
// Optional Token slots for inputs and outputs are available,
// as well as simplified methods for reading, setting and broadcasting configured Tokens.
UCLASS()
class HEXINGCORE_API AHexingDevice : public AActor, 
	public IHexingTransportEvents, public IHexingPulseListener, public IHexingMessageListener
{

	GENERATED_BODY()
	
	friend class UHexingDeviceGroup;

public:	
	// AHexingActor override start
	AHexingDevice();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	// AHexingActor override end

	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void Init();
	// Set the HexingDeviceGroup for this Device.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetGroup(AHexingDeviceGroup* DeviceGroup);
	// Returns true if Device is Active, false if Bypassed.
	// If this Device is grouped, it returns true if both Device and Group are active.
	UFUNCTION(BlueprintPure, Category = "HexingDevice")
	bool IsDeviceActive();
	// Returns true if Device is ready to start playing.
	UFUNCTION(BlueprintPure, Category = "HexingDevice")
	bool IsDeviceReady() { return bDeviceReady; }
	// Toggle Device between Active and Bypassed state.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void ToggleDeviceActive() { bDeviceActive = !bDeviceActive; }
	// Pass true to set to Active, false to set to Inactive.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetDeviceActive(bool IsActive)
	{ 
		bDeviceActive = IsActive;
		bDeviceActiveCache = IsActive;
		OnDeviceActiveChanged(IsActive);
	}
	// Get human-readable Name for this Hexing Device.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	FString GetDeviceName();

	// The HexingSpace this Device belongs to.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice")
	TObjectPtr<UHexingSpaceToken> HexingSpace = nullptr;

protected:
	// Human-readable name for this Device.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingDevice")
	FName DeviceName = "HexingDevice";
	// Device can be Active or Bypassed. Effect depends on implementation.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HexingDevice")
	bool bDeviceActive = true;
	// Tells configured HexingSpace whether this Device is ready to start playing.
	UPROPERTY(VisibleAnywhere, Category = "HexingDevice")
	bool bDeviceReady = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingDevice")
	bool bDeviceGrouped = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, Category = "HexingDevice", meta = (EditCondition = "bDeviceGrouped", EditConditionHides))
	TObjectPtr<AHexingDeviceGroup> Group;

public:
	// Optional HexingScalar to read from.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Inputs", meta = (EditCondition = "bShowInputScalar", EditConditionHides))
	TObjectPtr<UHexingScalarToken> InputScalar = nullptr;
	// Optional HexingSignal to read from.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Inputs", meta = (EditCondition = "bShowInputSignal", EditConditionHides))
	TObjectPtr<UHexingSignalToken> InputSignal = nullptr;
	
	// Optional HexingPulse to listen to.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Inputs", meta = (EditCondition = "bShowInputPulse && !bMultipleInputPulses", EditConditionHides))
	TObjectPtr<UHexingPulseToken> InputPulse = nullptr;
	// Optional HexingPulses to listen to.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Inputs", meta = (EditCondition = "bShowInputPulse && bMultipleInputPulses", EditConditionHides))
	TArray<UHexingPulseToken*> InputPulses;
	// Optional HexingMessage to listen to.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Inputs", meta = (EditCondition = "bShowInputMessage && !bMultipleInputMessages", EditConditionHides))
	TObjectPtr<UHexingMessageToken> InputMessage = nullptr;
	// Optional HexingMessages to listen to.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Inputs", meta = (EditCondition = "bShowInputMessage && bMultipleInputMessages", EditConditionHides))
	TArray<UHexingMessageToken*> InputMessages;

	// Optional HexingScalar to bind to and set from this Device .
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Outputs", meta = (EditCondition = "bShowOutputScalar", EditConditionHides))
	TObjectPtr<UHexingScalarToken> OutputScalar = nullptr;
	// Optional HexingSignal to bind to and set from this Device.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Outputs", meta = (EditCondition = "bShowOutputSignal", EditConditionHides))
	TObjectPtr<UHexingSignalToken> OutputSignal = nullptr;
	
	// Optional HexingPulse to bind to and broadcast.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Outputs", meta = (EditCondition = "bShowOutputPulse", EditConditionHides))
	TObjectPtr<UHexingPulseToken> OutputPulse = nullptr;
	// Optional HexingMessage to bind to and broadcast.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingDevice|Outputs", meta = (EditCondition = "bShowOutputMessage", EditConditionHides))
	TObjectPtr<UHexingMessageToken> OutputMessage = nullptr;

protected:
	// Edit to show or hide Input and Output Tokens for this Device,
	// and to toggle between single or multiple input Pulses and Messages.
	// Should be set on Actor construction using available setter methods.
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask")
	bool bEditDeviceTokenMask = false;

	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowInputScalar = true;
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowInputSignal = true;

	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowInputPulse = true;
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bMultipleInputPulses = false;
	
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowInputMessage = true;
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bMultipleInputMessages = false;

	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowOutputScalar = true;
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowOutputSignal = true;
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowOutputPulse = true;
	UPROPERTY(EditAnywhere, Category = "HexingDevice|TokenMask", meta = (EditCondition = "bEditDeviceTokenMask", EditConditionHides))
	bool bShowOutputMessage = true;

	UPROPERTY()
	TObjectPtr<UHexingCoreSubsystem> HexingCore = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingDebugSubsystem> HexingDebug = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingMathSubsystem> HexingMath = nullptr;

	// In-editor notes for this HexingDevice.
	UPROPERTY(EditAnywhere, meta = (Category = "HexingDevice|Notes", Multiline = "true"))
	FText Notes = FText::FromString("");

	// Utility to set Token Mask booleans in BP construction scripts. Not intended for use from cpp, there booleans should be set directly.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetInputTokensMask(const bool bShowScalar, const bool bShowSignal, const bool bShowPulse, const bool bShowMessage);
	// Utility to set Token Mask booleans in BP construction scripts. Not intended for use from cpp, there booleans should be set directly.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetOutputTokensMask(const bool bShowScalar, const bool bShowSignal, const bool bShowPulse, const bool bShowMessage);
	// Use to enable configuration of single vs multiple Input Pulses.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetMultipleInputPulses(const bool bEnableMultiple) { bMultipleInputPulses = bEnableMultiple; }
	// Use to enable configuration of single vs multiple Input Messages.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetMultipleInputMessages(const bool bEnableMultiple) { bMultipleInputMessages = bEnableMultiple; }

	// Set ReadyToPlay to true.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void FlagAsReady() { bDeviceReady = true; }
	// Set ReadyToPlay to false.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void ResetReadyFlag() { bDeviceReady = false; }

	// Read HexingScalar Value if Token configured.
	UFUNCTION(BlueprintPure, Category = "HexingDevice")
	float ReadInputScalar() const;
	// Read HexingSignal Value if Token configured.
	UFUNCTION(BlueprintPure, Category = "HexingDevice")
	FVector ReadInputSignal() const;

	// Input Pulse and Message are handled in BP interface.

	// Set Output Scalar value.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetOutputScalar(const float Value);
	// Read Output Scalar.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	float ReadOutputScalar() const;
	// Set Output Signal value.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetOutputSignal(const FVector Value = FVector::ZeroVector);
	// Read Output Signal.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	FVector ReadOutputSignal() const;
	// Set Output Pulse Scalar and Signal values.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetOutputPulse(const float Scalar, const FVector Signal = FVector::ZeroVector);
	// Set Output Message content.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void SetOutputMessage(const FString Message = "");
	// Broadcast Output Pulse.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void BroadcastOutputPulse();
	// Broadcast Output Message.
	UFUNCTION(BlueprintCallable, Category = "HexingDevice")
	void BroadcastOutputMessage();

	// Fires when the Active state of this Device is changed,
	// either from external call to public function or internally.
	UFUNCTION(BlueprintImplementableEvent, Category = "HexingDevice", meta = (DisplayName = "DeviceActiveChanged"))
	void OnDeviceActiveChanged(bool bIsActive);

private:
	bool bDeviceActiveCache = false;
};
