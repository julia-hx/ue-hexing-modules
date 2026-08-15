// written by @julia.hx - published under MIT license

#pragma once

#include <Components/AudioComponent.h>
#include <MetasoundEngine/Public/MetasoundOutputSubsystem.h>
#include <MetasoundGeneratorHandle.h>
#include "HexingPolyAudioVoice.generated.h"

class UHexingCoreSubsystem;
class UHexingDebugSubsystem;
class UHexingMathSubsystem;

UCLASS(ClassGroup=(Hexing))
class HEXINGCORE_API UHexingPolyAudioVoice : public UAudioComponent
{
	GENERATED_BODY()

public:
	// UAudioComponent override start
	UHexingPolyAudioVoice();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	// UAudioComponent override end

	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void WatchOutput();
	UFUNCTION(BlueprintCallable, meta = (Category = "HexingPolyAudio"))
	void SetFollowerThreshold(const float FollowerThreshold)
	{
		this->Threshold = FollowerThreshold;
	}

	float GetMonoOutput() { return MonoOutput; }
	float GetLeftOutput() { return LeftOutput; }
	float GetRightOutput() { return RightOutput; }
	
protected:
	UPROPERTY()
	FOnMetasoundOutputValueChanged OnMonoOutputChangedDelegate;
	UPROPERTY()
	FOnMetasoundOutputValueChanged OnLeftOutputChangedDelegate;
	UPROPERTY()
	FOnMetasoundOutputValueChanged OnRightOutputChangedDelegate;
	UFUNCTION()
	void OnMonoOutputChanged(FName Name, const FMetaSoundOutput& Output);
	UFUNCTION()
	void OnLeftOutputChanged(FName Name, const FMetaSoundOutput& Output);
	UFUNCTION()
	void OnRightOutputChanged(FName Name, const FMetaSoundOutput& Output);

	// Mono Output Envelope Follower - enabled when playing Metasound Sources.
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (Category = "HexingPolyAudio"))
	float MonoOutput = 0.0f;
	// Stereo Left Output Envelope Follower - enabled when playing Metasound Sources.
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (Category = "HexingPolyAudio"))
	float LeftOutput = 0.0f;
	// Stereo Right Output Envelope Follower - enabled when playing Metasound Sources.
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, meta = (Category = "HexingPolyAudio"))
	float RightOutput = 0.0f;

private:
	UPROPERTY()
	TObjectPtr<UMetaSoundOutputSubsystem> MetasoundOutput;
	UPROPERTY()
	TObjectPtr<UHexingCoreSubsystem> HexingCore = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingDebugSubsystem> HexingDebug = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingMathSubsystem> HexingMath = nullptr;

	float MonoFollower = 0.0f;
	float LeftFollower = 0.0f;
	float RightFollower = 0.0f;

	float Threshold = 0.05f;
	float HalfLife = 0.01f;
};
