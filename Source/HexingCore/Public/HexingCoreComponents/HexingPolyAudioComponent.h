// written by @julia.hx - published under MIT license

#pragma once

#include <Components/SceneComponent.h>
#include "HexingPolyAudioVoice.h"
#include "HexingPolyAudioComponent.generated.h"

class USoundBase;
class USoundClass;
class USoundAttenuation;
class UHexingSpaceToken;
class UHexingCoreSubsystem;
class UHexingDebugSubsystem;
class UHexingMathSubsystem;

USTRUCT(BlueprintType)
struct FHexingPolyAudioComponentConfig
{
	GENERATED_BODY()

	// Voice count for this PolyVoice.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig", meta = (ClampMin = 2, ClampMax = 8, UIMin = 2, UIMax = 8))
	int32 VoiceCount = 3;
	// Propagated to Voices.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig", meta = (ClampMin = 0.0f, ClampMax = 1.0f, UIMin = 0.0f, UIMax = 1.0))
	float Volume = 0.8f;
	// Propagated to Voices.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig", meta = (ClampMin = 0.25f, ClampMax = 1.0f, UIMin = 0.25f, UIMax = 1.0f))
	float Pitch = 1.0f;
	// Envelope Follower output below this threshold will be ignored. Propagated to Voices.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig", meta = (ClampMin = 0.01f, ClampMax = 0.5f, UIMin = 0.01f, UIMax = 0.5f))
	float FollowerThreshold = 0.06f;
	// Envelope Follower outputs are multiplied by this value. Set to get useful range depending on Source output.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig", meta = (ClampMin = 0.5f, ClampMax = 10.0f, UIMin = 0.5f, UIMax = 10.0f))
	float FollowerMultiplier = 1.0f;
	// Envelope Follower upward smoothing lag. Applied on accumulative output from voices.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig", meta = (ClampMin = 0.01f, ClampMax = 1.0f, UIMin = 0.01f, UIMax = 1.0f))
	float FollowerLagUp = 0.05f;
	// Envelope Follower downward smoothing lag. Applied on accumulative output from voices.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig", meta = (ClampMin = 0.01f, ClampMax = 2.0f, UIMin = 0.01f, UIMax = 2.0f))
	float FollowerLagDown = 0.1f;
	// Propagated to Voices.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig")
	bool bIsSpatialized = false;
	// Propagated to Voices if assigned.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig")
	TObjectPtr<USoundBase> DefaultSound = nullptr;
	// Propagated to Voices if assigned.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig")
	TObjectPtr<USoundAttenuation> Attenuation = nullptr;
	// Propagated to Voices if assigned.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "HexingPolyAudioComponentConfig")
	TObjectPtr<USoundClass> SoundClass = nullptr;
};

// Cycles through a configured set of Voices (AudioComponents),
// acting as a Polyphonic AudioComponent able to play overlapping Sounds.
UCLASS( ClassGroup=(Hexing), meta=(BlueprintSpawnableComponent) )
class HEXINGCORE_API UHexingPolyAudioComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// UHexingSceneComponent override begin
	UHexingPolyAudioComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	// UHexingSceneComponent override end

	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	UHexingPolyAudioVoice* GetNextVoice();
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	UHexingPolyAudioVoice* GetNextVoiceWithSound(USoundBase* Sound, bool WatchOutput);
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	UHexingPolyAudioVoice* GetActiveVoice() { return ActiveVoice; }
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void StopAll(const float FadeDuration = 0.0f);
	// Stop the currently active voice with optional fadeout duration;
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void StopActiveVoice(const float FadeDuration = 0.0f);
	// Stop the voice that was active just before the currently active one,
	// with an optional fadeout duration.
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void StopPreviousVoice(const float FadeDuration = 0.0f);
	
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void SetHexingDeviceParameters(const float ScalarValue, const FVector SignalValue);
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void SetHexingTransportParameters(UHexingSpaceToken* HexingSpace);
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void SetFloatParameter(const FName ParameterName, const float Value);

	// Settings for this component.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (Category = "HexingPolyAudio"))
	FHexingPolyAudioComponentConfig PolyAudioConfig;
	UPROPERTY(BlueprintReadonly, VisibleAnywhere, meta = (Category = "HexingPolyAudio"))
	float MonoOutput;
	UPROPERTY(BlueprintReadonly, VisibleAnywhere, meta = (Category = "HexingPolyAudio"))
	float LeftOutput;
	UPROPERTY(BlueprintReadonly, VisibleAnywhere, meta = (Category = "HexingPolyAudio"))
	float RightOutput;
	
protected:
	UPROPERTY()
	TObjectPtr<UHexingCoreSubsystem> HexingCore = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingDebugSubsystem> HexingDebug = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingMathSubsystem> HexingMath = nullptr;
	
private:
	UPROPERTY()
	TArray<TObjectPtr<UHexingPolyAudioVoice>> Voices;
	UPROPERTY()
	TObjectPtr<UHexingPolyAudioVoice> ActiveVoice = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingPolyAudioVoice> PreviousVoice = nullptr;

	void InitVoices();
	UHexingPolyAudioVoice* CreateNewVoice(int VoiceIndex);
	void CalculateOutput(float DeltaTime);

	int CurrentVoiceIndex = -1;
};

