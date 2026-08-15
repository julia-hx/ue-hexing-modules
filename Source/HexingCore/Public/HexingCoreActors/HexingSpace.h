// written by @julia.hx - published under MIT license

#pragma once

#include <GameFramework/Actor.h>
#include "HexingTokens/HexingSpaceToken.h"
#include "HexingCoreInterfaces/HexingTransportEvents.h"
#include "HexingCoreDatatypes/HexingCoreEnums.h"
#include "HexingSpace.generated.h"

class UHexingCoreSettings;
class UHexingCoreSubsystem;
class UHexingDebugSubsystem;
class UHexingMathSubsystem;
class UHexingPolyAudioComponent;

// Represents a space to fill with HexingDevices and other actors.
// Drives Transport events for follower HexingDevices,
// and ticks a Quartz metronome.
UCLASS()
class HEXINGCORE_API AHexingSpace : public AActor, public IHexingTransportEvents
{
	GENERATED_BODY()
	
public:	
	AHexingSpace();

	// Override AHexingActor start
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	// Override AHexingActor end
	UFUNCTION(BlueprintCallable, Category = "HexingSpace")
	void PreparePlay();
	UFUNCTION(BlueprintCallable, Category = "HexingSpace")
	void Play();
	UFUNCTION(BlueprintCallable, Category = "HexingSpace")
	void Stop();
	UFUNCTION(BlueprintCallable, Category = "HexingSpace")
	void UpdateToken(int32 Bar, int32 Beat);

	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSpace")
	TObjectPtr<UHexingSpaceToken> Token = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingSpace")
	bool bAutoplay = false;

protected:
	UPROPERTY()
	TObjectPtr<UHexingCoreSubsystem> HexingCore = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingDebugSubsystem> HexingDebug = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingMathSubsystem> HexingMath = nullptr;

private:
	void SetTransportState(EHexingTransportState State);
	UPROPERTY()
	TObjectPtr<UHexingCoreSettings> HexingCoreSettings = nullptr;

	int PreparePlayTickCounter = 0;
};
