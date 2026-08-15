// written by @julia.hx - published under MIT license

#pragma once

#include <Components/ActorComponent.h>

#include "HexingCoreDatatypes/HexingMaterialStructs.h"
#include "HexingMaterialComponent.generated.h"

class UMaterialInterface;
class UMaterialInstanceDynamic;
class UTexture;
class UHexingCoreSubsystem;
class UHexingDebugSubsystem;
class UHexingMathSubsystem;


// Creates a Dynamic Instance of the configured Material, which is gettable with GetDynamicMaterial().
// API for setting Parameter data on the dynamic material,
// as well as Fades and Animations.
//
// Base Scalar and Color param values for the animations and fades to play on top off can be configured on Component or set runtime.
//
// Texture param overrides can be configured on Component or set realtime.
//
// Animations and Fades need only be started and will self-update until done.
UCLASS( ClassGroup=(Hexing), meta=(BlueprintSpawnableComponent) )
class HEXINGCORE_API UHexingMaterialComponent : public UActorComponent
{


	GENERATED_BODY()


public:	
	// UHexingActorComponent override begin
	UHexingMaterialComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	// UHexingActorComponent override end

	// Get the dynamic material instance for this component.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	UMaterialInstanceDynamic* GetDynamicMaterial();

	// Assign base Scalar value to Material that animations will play on top off.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void SetBaseScalar(const FName ScalarName, float Value);
	// Assign base Color value to Material that animations will play on top off,
	// using Signal value XYZ => RGB.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void SetBaseColorBySignal(const FName ColorName, FVector Value);
	// Assign base Color value to Material that animations will play on top off.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void SetBaseColor(const FName ColorName, FLinearColor Color);

	// Start a fade from current value for this BaseScalar to target value over duration.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void StartBaseScalarFade(const FName ScalarName, float TargetValue, float Duration = 1.0f);
	// Start a fade from current value for this BaseColor to target value over duration.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void StartBaseColorFade(const FName ColorName, FLinearColor TargetValue, float Duration = 1.0f);
	// Start a fade from current value for this BaseColor to target value over duration.
	// Signal XYZ to Color RGB.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void StartBaseColorFadeBySignal(const FName ColorName, FVector TargetValue, float Duration = 1.0f);

	// Set and forget material Scalar by name
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void SetScalarParam(const FName ScalarName, float Value);
	// Set material Texture by name
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void SetTextureParam(const FName TextureName, UTexture* Texture);
	// Set and forget material Color
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void SetColorParam(const FName ColorName, const FLinearColor& Color);
	// Set and forget material Color by Signal value XYZ => RGB.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void SetColorParamBySignal(const FName ColorName, const FVector& Value);

	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void PlayScalarParamAnimationEvent(const FName ScalarName, const FHexingScalarAnimEventConfig& EventConfig);
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingMaterial"))
	void PlayColorParamAnimationEvent(const FName ColorName, const FHexingSignalAnimEventConfig EventConfig);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (Category = "HexingMaterial"))
	TObjectPtr<UMaterialInterface> Material;

protected:
	// Dynamic Material will be created on BeginPlay.
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial"))
	TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial;

	// Base Scalar values for DynamicMaterial that animations will play on top off.
	UPROPERTY(EditAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial|Config"))
	TMap<FName, float> BaseScalars;
	// Base Color values for DynamicMaterial that animations will play on top off.
	UPROPERTY(EditAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial|Config"))
	TMap<FName, FLinearColor> BaseColors;
	// Override Material instance Textures on BeginPlay.
	UPROPERTY(EditAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial|Config"))
	TMap<FName, UTexture*> TextureOverrides;

	// Base Scalar fades.
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial|Anim"))
	TMap<FName, FHexingMaterialScalarFade> BaseScalarFades;
	// Base Color fades.
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial|Anim"))
	TMap<FName, FHexingMaterialColorFade> BaseColorFades;
	// Scalar anim events playing on this HexingMaterial.
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial|Anim"))
	TMap<FName, FHexingMaterialScalarAnimEvent> ActiveScalarAnimEvents;
	// Color anim events playing on this HexingMaterial.
	UPROPERTY(VisibleAnywhere, BlueprintReadonly, meta = (Category = "HexingMaterial|Anim"))
	TMap<FName, FHexingMaterialColorAnimEvent> ActiveColorAnimEvents;

	UPROPERTY()
	TObjectPtr<UHexingCoreSubsystem> HexingCore = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingDebugSubsystem> HexingDebug = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingMathSubsystem> HexingMath = nullptr;

private:
	void InstantiateDynamicMaterial();
	void TickAnimationEvents();
	void TickFades(float DeltaTime);
};
