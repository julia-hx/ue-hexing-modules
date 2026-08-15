// written by @julia.hx - published under MIT license

#pragma once

#include "HexingTokens/HexingSignalToken.h"
#include "HexingTokens/HexingScalarToken.h"
#include "HexingCoreDatatypes/HexingCoreEnums.h"

#include "GameFramework/Actor.h"
#include "HexingSignalJoiner.generated.h"

// Joins 3 input Scalars into an Output Signal X Y Z.
// Binds to Output Signal.
UCLASS()
class HEXINGCORE_API AHexingSignalJoiner : public AActor
{
	GENERATED_BODY()// Output Scalar for Signal X Component.
	
public:	
	// AActor override begin
	AHexingSignalJoiner();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	// AActor override end

protected:
	// Input Scalar for Signal X Component.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalJoiner")
	TObjectPtr<UHexingScalarToken> InputScalarTokenX;
	// Input Scalar for Signal Y Component.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalJoiner")
	TObjectPtr<UHexingScalarToken> InputScalarTokenY;
	// Input Scalar for Signal Z Component.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalJoiner")
	TObjectPtr<UHexingScalarToken> InputScalarTokenZ;

	// Output Signal created from joint Input Scalars.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalJoiner")
	TObjectPtr<UHexingSignalToken> OutputSignalToken;

	// Selected EasingMode will be applied to output Signal X Y Z.
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSignalJoiner")
	TEnumAsByte<EHexingEasingMode> EasingMode = EHexingEasingMode::NoEasing;
};
