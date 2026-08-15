// written by @julia.hx - published under MIT license

#pragma once

#include "HexingModulatableToken.h"
#include "HexingScalarToken.generated.h"

// HexingToken for a realtime variable float value (x).
// Can be read from anywhere.
// If bound to a UObject, only that object can set values.
// Value range is -1.0 <-> 1.0 by convention,
// but can be overdriven with Set().
UCLASS(BlueprintType)
class HEXINGCORE_API UHexingScalarToken : public UHexingModulatableToken
{
	GENERATED_BODY()

public:
	// Read realtime value with modulation applied.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	float Read() const
	{ 
		return bManualOverride ? ManualOverrideValue : Value;
	}
	
	// Read realtime value without modulation applied.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	float ReadBaseValue() const
	{
		return bManualOverride ? ManualOverrideValue : BaseValue;
	}
	
	// Set float Value of this ScalarToken.
	// Pass SetterObject to check whether this Token is bound to it.
	// Unbound Token can be set from anywhere.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingScalar"))
	void Set(const float NewValue, UObject* SetterObject)
	{
		if (!CanManipulateFrom(SetterObject)) { return; }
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
		Value = 0.0f;
		BaseValue = 0.0f;
		ManualOverrideValue = 0.0f;
		bManualOverride = false;

		ResetModulationInputs();
		ResetModulationOutput();
	}

	virtual void TickModulationOutput(float DeltaTime) override
	{
		const float X = Read();
		ModulationOutput.Scalar = X;
		ModulationOutput.Signal = FVector(X);
	}

	virtual void TickValue(float DeltaTime) override
	{
		Value = BaseValue * ModulationInputMultiplicative.Scalar + ModulationInputAdditive.Scalar;
	}

protected:
	// The realtime value of this Scalar Token.
	UPROPERTY(VisibleAnywhere, Category = "HexingScalar", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	float Value = 0.0f;
	// The Scalar value excluding modulations.
	UPROPERTY(VisibleAnywhere, Category = "HexingScalar", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	float BaseValue = 0.0f;

public:
	UPROPERTY(EditAnywhere, Category = "HexingScalar")
	// Toggle to manually override value.
	bool bManualOverride = false;
	// When active, this manual override value is returned on Token Read() instead of the actual realtime value.
	// Intended for debugging the effects of this Hexing Scalar by manipulating Token directly.
	UPROPERTY(EditAnywhere, Category = "HexingScalar", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f, EditCondition = "bManualOverride", EditConditionHides))
	float ManualOverrideValue = 0.0f;
};
