// written by @julia.hx - published under MIT license

#pragma once

#include "HexingTokens/HexingSignalToken.h"
#include "HexingTokens/HexingScalarToken.h"
#include "HexingCoreDatatypes/HexingCoreEnums.h"

#include "GameFramework/Actor.h"
#include "HexingSignalSplitter.generated.h"

// Splits an Input HexingSignal into three Output HexingScalars for X, Y, Z.
// Binds to Output Scalars.
UCLASS()
class HEXINGCORE_API AHexingSignalSplitter : public AActor
{
	GENERATED_BODY()
	
public:	
	// AActor override begin
	AHexingSignalSplitter();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	// AActor override end

	// The Signal to split into X Y Z Scalars.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalSplitter")
	TObjectPtr<UHexingSignalToken> InputSignalToken;

	// Output Scalar for Signal X Component.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalSplitter")
	TObjectPtr<UHexingScalarToken> OutputScalarTokenX;
	// Output Scalar for Signal Y Component.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalSplitter")
	TObjectPtr<UHexingScalarToken> OutputScalarTokenY;
	// Output Scalar for Signal Z Component.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalSplitter")
	TObjectPtr<UHexingScalarToken> OutputScalarTokenZ;

	// Selected EasingMode will be applied to all output Scalars.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalSplitter")
	TEnumAsByte<EHexingEasingMode> EasingMode = EHexingEasingMode::NoEasing;
};
