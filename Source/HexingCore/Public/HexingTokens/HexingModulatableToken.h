// written by @julia.hx - published under MIT license

#pragma once

#include "HexingToken.h"
#include "HexingModulatableToken.generated.h"

USTRUCT()
struct FHexingTokenModulationData
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere, Category = "HexingModulatableToken", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	float Scalar = 0.0f;
	UPROPERTY(VisibleAnywhere, Category = "HexingModulatableToken", meta = (ClampMin = -1.0f, ClampMax = 1.0f, UIMin = -1.0f, UIMax = 1.0f))
	FVector Signal = FVector::ZeroVector;

	FHexingTokenModulationData operator*(const float Multiplier) const
	{
		FHexingTokenModulationData Result;
		Result.Scalar = Scalar * Multiplier;
		Result.Signal = Signal * Multiplier;
		return Result;
	};
};

UCLASS(BlueprintType)
class HEXINGCORE_API UHexingModulatableToken : public UHexingToken
{
	GENERATED_BODY()

public:
	void ResetModulationInputs()
	{
		ModulationInputAdditive.Scalar = 0.0f;
		ModulationInputAdditive.Signal = FVector::ZeroVector;
		ModulationInputMultiplicative.Scalar = 1.0f;
		ModulationInputMultiplicative.Signal = FVector::OneVector;
	}

	void ResetModulationOutput()
	{
		ModulationOutput.Scalar = 0.0f;
		ModulationOutput.Signal = FVector::ZeroVector;
	}
	
	const FHexingTokenModulationData& GetModulationOutputData() const { return ModulationOutput; }
	void ApplyModulationInput(const FHexingTokenModulationData& Data, const float Weight = 1.0f, const bool bMultiplicative = false)
	{
		if (bMultiplicative)
		{
			const float A = ModulationInputMultiplicative.Scalar *= Data.Scalar;
			const FVector XYZ = ModulationInputMultiplicative.Signal *= Data.Signal;
			ModulationInputMultiplicative.Scalar = FMath::Lerp(ModulationInputAdditive.Scalar, A, Weight);
			ModulationInputMultiplicative.Signal = FMath::Lerp(ModulationInputMultiplicative.Signal, XYZ, Weight);
		}
		else
		{
			ModulationInputAdditive.Scalar += Data.Scalar * Weight;
			ModulationInputAdditive.Signal += Data.Signal * Weight;
		}
	}

	virtual void TickModulationOutput(float DeltaTime) {}
	virtual void TickValue(float DeltaTime) {}

	const FHexingTokenModulationData& GetModulationOutput() const { return ModulationOutput; }
	const FHexingTokenModulationData& GetModulationInputMultiplicative() const { return ModulationInputMultiplicative; }
	const FHexingTokenModulationData& GetModulationInputAdditive() const { return ModulationInputAdditive; }

protected:
	UPROPERTY(VisibleAnywhere, Category = "HexingModulatableToken")
	FHexingTokenModulationData ModulationInputAdditive;
	UPROPERTY(VisibleAnywhere, Category = "HexingModulatableToken")
	FHexingTokenModulationData ModulationInputMultiplicative;
	UPROPERTY(VisibleAnywhere, Category = "HexingModulatableToken")
	FHexingTokenModulationData ModulationOutput;
};
