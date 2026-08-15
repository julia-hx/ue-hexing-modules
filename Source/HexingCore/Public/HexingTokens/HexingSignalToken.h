// written by @julia.hx - published under MIT license

#pragma once

#include "HexingModulatableToken.h"
#include "HexingSignalToken.generated.h"

// HexingToken for a realtime variable FVector value (XYZ).
// Can be read from anywhere.
// If bound to a UObject, only that object can set values.
// XYZ Value ranges are -1.0 <-> 1.0 by convention,
// but can be overdriven with Set().
UCLASS(BlueprintType)
class HEXINGCORE_API UHexingSignalToken : public UHexingModulatableToken
{
	GENERATED_BODY()

public:
	// Read the current value with modulation applied.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	FVector Read() const
	{ 
		return bManualOverride ? ManualOverrideValue : Value;
	}
	
	// Read a median of realtime XYZ values as single float, with modulation applied.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	float ReadMedian() const
	{
		const FVector Signal = Read();
		return (Signal.X + Signal.Y + Signal.Z) / 3;
	}
	
	// Read current value without modulation applied.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	FVector ReadBaseValue() const
	{
		return bManualOverride ? ManualOverrideValue : BaseValue;
	}

	// Set FVector (XYZ) Value of this SignalToken.
	// Pass SetterObject to check whether this Token is bound to it.
	// Unbound Token can be set from anywhere.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	void Set(FVector NewValue, UObject* SetterObject)
	{
		if(!CanManipulateFrom(SetterObject)) { return; }
		BaseValue = NewValue;
		if (!bManualOverride)
		{
			ManualOverrideValue = BaseValue;
		}
	}

	// Reset Value to default.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	void Reset()
	{ 
		Value = FVector::ZeroVector;
		BaseValue = FVector::ZeroVector;
		ManualOverrideValue = FVector::ZeroVector;
		bManualOverride = false;

		ResetModulationInputs();
		ResetModulationOutput();
	}

	virtual void TickModulationOutput(float DeltaTime) override
	{
		ModulationOutput.Scalar = ReadMedian();
		ModulationOutput.Signal = Read();
	}
	
	virtual void TickValue(float DeltaTime) override
	{
		Value = BaseValue * ModulationInputMultiplicative.Signal + ModulationInputAdditive.Signal;
	}

protected:
	UPROPERTY(VisibleAnywhere, Category = "HexingSignal", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector Value = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, Category = "HexingSignal", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector BaseValue = FVector::ZeroVector;

public:
	UPROPERTY(EditAnywhere, Category = "HexingSignal")
	// Toggle to manually override value.
	bool bManualOverride = false;
	// When active, this manual override value is returned on Token Read() instead of the actual realtime value.
	// Intended for debugging the effects of this Hexing Signal by manipulating Token directly.
	UPROPERTY(EditAnywhere, Category = "HexingSignal", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f, EditCondition = "bManualOverride", EditConditionHides))
	FVector ManualOverrideValue = FVector::ZeroVector;
};
