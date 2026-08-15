// written by @julia.hx - published under MIT license

#pragma once

#include <Subsystems/WorldSubsystem.h>
#include "HexingCoreDatatypes/HexingCoreEnums.h"
#include "HexingCoreDatatypes/HexingCoreStructs.h"
#include "HexingCoreSubsystem.generated.h"

class AActor;
class UAudioComponent;
class UCurveFloat;
class AHexingSpace;
class AHexingDevice;
class UHexingToken;
class UHexingSpaceToken;
class UHexingSignalToken;
class UHexingScalarToken;
class UHexingPulseToken;
class UHexingMessageToken;
class UHexingModulatableToken;
class UHexingDebugSubsystem;

USTRUCT(BlueprintType)
struct FHexingTokenModulationConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TWeakObjectPtr<UHexingModulatableToken> Source;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TWeakObjectPtr<UHexingModulatableToken> Target;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Weight = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bMultiplicative = false;
};

// Core functionality for AudioVisual Hexing.
// Deals with object registration, state and event propagation.
UCLASS(meta = (DisplayName = "HexingCore"))
class HEXINGCORE_API UHexingCoreSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	// Override UTickableWorldSubsystem begin
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual void Deinitialize() override;
	virtual bool IsTickable() const override;
	virtual TStatId GetStatId() const override;
	// Override UTickableWorldSubsystem end

protected:
	void InitCollections();

#pragma region Hexing Space
public:
	// Register a HexingSpace to the HexingCore system from cpp.
	void RegisterHexingSpace(class UHexingSpaceToken* Token, class AHexingSpace* HexingSpace);
	// Get all currently registered HexingSpace Tokens.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<UHexingSpaceToken*> GetRegisteredHexingSpaceTokens();
	// Get a registered HexingSpace by its Token.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	AHexingSpace* GetHexingSpaceActor(UHexingSpaceToken* Token);

private:
	UPROPERTY()
	TMap<UHexingSpaceToken*, class AHexingSpace*> HexingSpaces;
#pragma endregion

#pragma region Hexing Devices
public:
	// Register a HexingDevice to the HexingCore system from cpp.
	void RegisterHexingDevice(UHexingSpaceToken* HexingSpace, AHexingDevice* HexingDevice);
	// Get the amount of HexingDevices registered to a HexingSpace.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	int32 GetHexingDeviceCount(UHexingSpaceToken* HexingSpace);
	// Get registered HexingDevices for a HexingSpace.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<AHexingDevice*> GetRegisteredDevices(UHexingSpaceToken* HexingSpace);
private:
	UPROPERTY()
	TMap<class UHexingSpaceToken*, FHexingActorCollection> HexingDevices;
#pragma endregion

#pragma region Hexing Transport
public:
	// Register an Actor that implements IHexingTransportFollower in order to receive HexingTransport events from a HexingSpace.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterTransportFollower(UHexingSpaceToken* HexingSpace, AActor* Follower);
	bool CheckIfHexingDevicesReady(UHexingSpaceToken* HexingSpace);
	void BroadcastTransportState(UHexingSpaceToken* HexingSpace);
private:
	UPROPERTY()
	TMap<UHexingSpaceToken*, FHexingActorCollection> HexingTransportFollowers;
#pragma endregion

#pragma region Signals / Scalars
public:
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterActiveSignal(UHexingSignalToken* SignalToken);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterActiveScalar(UHexingScalarToken* ScalarToken);
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FVector ReadSignal(UHexingSignalToken* Token);
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static float ReadScalar(UHexingScalarToken* Token);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<UHexingSignalToken*> GetActiveSignalTokens();
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<UHexingScalarToken*> GetActiveScalarTokens();

private:
	UPROPERTY()
	TArray<UHexingSignalToken*> ActiveSignals;
	UPROPERTY()
	TArray<UHexingScalarToken*> ActiveScalars;
#pragma endregion

#pragma region Token Modulation
public:
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterTokenModulation(FHexingTokenModulationConfig Config);
	
protected:
	void TickTokenModulations(float DeltaTime);
	
	UPROPERTY()
	TArray<FHexingTokenModulationConfig> ModulationConfigs;
	UPROPERTY()
	TArray<UHexingModulatableToken*> ActiveModulatableTokens;
#pragma endregion

#pragma region Pulse Listeners
public:
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterPulseListener(UHexingPulseToken* PulseToken, AActor* Listener);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void BroadcastPulse(UHexingPulseToken* PulseToken, UObject* Broadcaster = nullptr);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<AActor*> GetPulseListenersForToken(UHexingPulseToken* PulseToken);
private:
	UPROPERTY()
	TMap<UHexingPulseToken*, FHexingActorCollection> HexingPulseListeners;
#pragma endregion

#pragma region Message Listeners
public:
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterMessageListener(UHexingMessageToken* MessageToken, AActor* Listener);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void BroadcastMessage(UHexingMessageToken* MessageToken, UObject* Broadcaster = nullptr);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<AActor*> GetMessageListenersForToken(UHexingMessageToken* MessageToken);
private:
	UPROPERTY()
	TMap<UHexingMessageToken*, FHexingActorCollection> HexingMessageListeners;
#pragma endregion

#pragma region Active Pulses / Messages
public:
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterActivePulse(UHexingPulseToken* PulseToken);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void RegisterActiveMessage(UHexingMessageToken* MessageToken);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<UHexingPulseToken*> GetActivePulseTokens();
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	TArray<UHexingMessageToken*> GetActiveMessageTokens();

private:
	UPROPERTY()
	TArray<UHexingPulseToken*> ActivePulses;
	UPROPERTY()
	TArray<UHexingMessageToken*> ActiveMessages;
#pragma endregion

#pragma region Hexing Animations
public:
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void PlayScalarAnimationEvent(UPARAM(ref)FHexingScalarAnimEvent& Event, UPARAM(ref)FHexingScalarAnimEventConfig Config, const float WorldTime);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	FHexingScalarAnimEventConfig ModulateScalarAnimationConfig(UPARAM(ref)FHexingScalarAnimEventConfig Config, const float AmplitudeModulation, const float DurationModulation, const bool Multiplicative = false);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	float ReadScalarAnimationEvent(UPARAM(ref)FHexingScalarAnimEvent Event);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void PlaySignalAnimationEvent(UPARAM(ref)FHexingSignalAnimEvent& Event, UPARAM(ref)FHexingSignalAnimEventConfig Config, const float WorldTime);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	FHexingSignalAnimEventConfig ModulateSignalAnimationConfig(UPARAM(ref)FHexingSignalAnimEventConfig Config, const FVector AmplitudeModulation, const FVector DurationModulation, const bool Multiplicative = false);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	FVector ReadSignalAnimationEvent(UPARAM(ref)FHexingSignalAnimEvent Event);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void TickScalarAnimationEvent(UPARAM(ref)FHexingScalarAnimEvent& Event, const float WorldTime);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	void TickSignalAnimationEvent(UPARAM(ref)FHexingSignalAnimEvent& Event, const float WorldTime);
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	float EvaluateAnimationCurve(EHexingAnimationType AnimationType, float Delta);

	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FHexingScalarAnimEventConfig MakeScalarPopAnimConfig(const float Amplitude,
		const float Duration,
		const TEnumAsByte<EHexingEasingMode> EasingMode);
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FHexingScalarAnimEventConfig MakeScalarPinchAnimConfig(const float Amplitude,
		const float Duration,
		const TEnumAsByte<EHexingEasingMode> EasingMode);
	
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FHexingSignalAnimEventConfig MakeSignalPopAnimConfig(const FVector& Amplitudes,
		const FVector& Durations,
		const TEnumAsByte<EHexingEasingMode> EasingMode);
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FHexingSignalAnimEventConfig MakeSignalPinchAnimConfig(const FVector& Amplitudes,
		const FVector& Durations,
		const TEnumAsByte<EHexingEasingMode> EasingMode);
	
private:
	void InitAnimationCurves();

	UPROPERTY()
	TMap<TEnumAsByte<EHexingAnimationType>, TObjectPtr<UCurveFloat>> HexingAnimationCurves;
#pragma endregion

#pragma region Hexing Core Metasound
public:
	// Set Hexing.Device Metasound interface parameters on AudioComponent.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static void SetHexingDeviceParameters(UAudioComponent* AudioComponent, const float ScalarValue, const FVector SignalValue);

	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static void SetHexingTransportParameters(UAudioComponent* AudioComponent, const UHexingSpaceToken* HexingSpace);
#pragma endregion

#pragma region HexingCore Helpers / Statics
public:
	// If found, will return the index of the Token in the Array.
	// -1 if Token not found in Array.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static int FindTokenInArray(UHexingToken* Token, const TArray<UHexingToken*>& TokenArray);
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static bool CompareToken(UHexingToken* TokenA, UHexingToken* TokenB);
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FString TransportStateToString(EHexingTransportState State);
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FString SignalToString(FVector Signal);
	// Utility for getting the next Selection Index of an Array,
	// using a Selection State data struct.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static void TickSelectionIndex(FHexingSelectionState& State, EHexingSelectionMode Mode, UHexingScalarToken* ScalarToken);
	// Utility for getting the next Selection Index of an Array,
	// using a Selection State data struct.
	// Pass SelectionScalar as value instead of Token pointer.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static void TickSelectionIndexNoPtr(FHexingSelectionState& State, EHexingSelectionMode Mode, float ScalarValue = 0.0f);
#pragma endregion
	
#pragma region Transform Utils / Statics
	/* --- These functions are currently in HexingCoreSubsystem to avoid circular dependencies between structs and HexingMath --- */

	// Creates a HexingTransformData struct.
	// - Location unit 1.0 = 1 Meter
	// - Rotation unit 1.0 = 1 Turn (full Rotation)
	// - Scale unit 1.0 = regular scale multiplier
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FHexingTransformData MakeHexingTransformData(const FVector Location, const FVector Rotation, const FVector Scale);
	// Creates a HexingTransformData struct from float Values.
	// - Location unit 1.0 = 1 Meter
	// - Rotation unit 1.0 = 1 Turn (full Rotation)
	// - Scale unit 1.0 = regular scale multiplier
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FHexingTransformData MakeHexingTransformDataUniform(const float Location, const float Rotation, const float Scale);
	// Converts a UE Transform struct to HexingTransformData format.
	// - Location unit 1.0 = 1 Meter
	// - Rotation unit 1.0 = 1 Turn (full Rotation)
	// - Scale unit 1.0 = regular scale multiplier
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FHexingTransformData MakeHexingTransformDataFromUETransform(const FTransform& Transform);
	// Converts a HexingTransformData struct to an Unreal Engine Transform.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static FTransform MakeUETransformFromHexingTransformData(FHexingTransformData TransformData);
	// Converts UE Rotator to HexingTransform Rotation where 1.0 = 1.0 Turn (full Rotation).
	// - Roll to X
	// - Pitch to Y
	// - Yaw to Z
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FVector RotatorToTurns(const FRotator Rotator);
	// Converts HexingTransform Rotation where 1.0 = 1.0 Turn into UE Rotator (degrees).
	// - X to Roll
	// - Y to Pitch
	// - Z to Yaw
	UFUNCTION(BlueprintPure, Category = "HexingCore")
	static FRotator TurnsToRotator(const FVector RotationTurns);
	// Set Location on HexingTransformData by reference.
	// 1.0 = 1.0 Meter.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static void SetHexingTransformLocation(UPARAM(ref)FHexingTransformData& TransformData, const FVector LocationMeters);
	// Set Rotation HexingTransformData by reference.
	// 1.0 = 1.0 TUrn (full rotation).
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static void SetHexingTransformRotation(UPARAM(ref)FHexingTransformData& TransformData, const FVector RotationTurns);
	// Set Scale on HexingTransformData by reference.
	// Regular multiplier.
	UFUNCTION(BlueprintCallable, Category = "HexingCore")
	static void SetHexingTransformScale(UPARAM(ref)FHexingTransformData& TransformData, const FVector ScaleMultiplier);

	template<typename T>
	FORCEINLINE static void PruneArray(TArray<T>& InArray)
	{
		TArray<int> IndexesToPrune;
		for (int32 i = 0; i < InArray.Num(); i++)
		{
			if (!IsValid(InArray[i])) { IndexesToPrune.Add(i); }
		}
		for (int32 i = IndexesToPrune.Num() - 1; i >= 0; i--)
		{
			InArray.RemoveAt(IndexesToPrune[i]);
		}
	}
#pragma endregion

#pragma region Debug
public:
	
private:
	TObjectPtr<UHexingDebugSubsystem> HexingDebug;
#pragma endregion
};
