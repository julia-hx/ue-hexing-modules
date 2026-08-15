// written by @julia.hx - published under MIT license

#pragma once

#include "HexingCoreActors/HexingDevice.h"
#include "HexingTokens/HexingScalarToken.h"
#include "HexingDeviceActivator.generated.h"

UCLASS()
class HEXINGCORE_API AHexingDeviceActivator : public AHexingDevice
{
	GENERATED_BODY()
	
public:
	// Override AActor begin
	AHexingDeviceActivator();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	// Override AActor end
	
	// Configure affected Hexing Devices.
	// X = Active Range Min.
	// Y = Active Range Max.
	// When the Activators Input Scalar is within configured range, Device will be active.
	// When the Activators Input Scalar is outside configured range, Device will be inactive.
	UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = "Hexing Device Activator", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	TMap<TObjectPtr<AHexingDevice>, FVector2D> Devices;

protected:
	UFUNCTION(BlueprintCallable, Category = "Hexing Device Activator")
	void EvaluateDevices();

private:
	void EvaluateDeviceRange(AHexingDevice* Device, FVector2D Range, float ScalarValue);
};
