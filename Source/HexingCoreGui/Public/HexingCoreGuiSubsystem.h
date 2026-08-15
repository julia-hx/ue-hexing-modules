// written by @julia.hx - published under MIT license

#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "HexingCoreGuiDatatypes/HexingCoreGuiStructs.h"
#include "HexingCoreGuiSubsystem.generated.h"

class UHexingCoreSubsystem;
class UHexingMathSubsystem;
class UHexingDebugSubsystem;
class AHexingDevice;
class UHexingSpaceToken;
class UHexingScalarToken;
class UHexingSignalToken;
class UHexingPulseToken;
class UHexingMessageToken;

// Subsystem that ticks the imgui-based Hexing Gui.
// Toggle on and off with console commands "hx.Gui.Draw 1" and "hx.Gui.Draw 1".
UCLASS(DisplayName ="HexingCoreGui")
class HEXINGCOREGUI_API UHexingCoreGuiSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()
	
public:
	// UTickableWorldSubsystem override begin
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Tick(float DeltaTime) override;
	TStatId GetStatId() const override;
	// UTickableWorldSubsystem override end
	
	static void OnCVarChange(int32 Value);
	static bool bDrawHexingGui;
	static bool bDrawHexingGuiCVar;

	UFUNCTION()
	static FString GetObjectName(UObject* Object);

	// Insert FString into ImGui Text without throwing clang string safety error
	static void ForceText(const FString Message);
	
protected:
	void InitHexingGui();
	bool ShouldDrawGui();
	
	void DrawHexingGui();
	void DrawHexingSpace(UHexingSpaceToken* HexingSpace);
	void DrawHexingScalars();
	void DrawHexingSignals();
	void DrawHexingPulses(float DeltaTime);
	void DrawHexingPulseDetails(UHexingPulseToken* Pulse);
	void DrawHexingMessages(float DeltaTime);
	void DrawHexingMessageDetails(UHexingMessageToken* Message);

	void CollectActivePulses();
	void CollectActiveMessages();
	
	void OnHexingPulse(UHexingPulseToken* Token, float Scalar, FVector Signal);
	void OnHexingMessage(UHexingMessageToken* Token, const FString& Message);
	
	// HexingCore objects
	UPROPERTY()
	TObjectPtr<UHexingCoreSubsystem> HexingCore = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingMathSubsystem> HexingMath = nullptr;
	UPROPERTY()
	TObjectPtr<UHexingDebugSubsystem> HexingDebug = nullptr;
	UPROPERTY()
	TArray<UHexingSpaceToken*> HexingSpaces;
	UPROPERTY()
	TMap<UHexingSpaceToken*, bool> HexingSpaceDrawState;
	UPROPERTY()
	TArray<UHexingPulseToken*> ActivePulses;
	UPROPERTY()
	TMap<UHexingPulseToken*, FHexingEventGuiData> PulseDrawState;
	UPROPERTY()
	TArray<UHexingMessageToken*> ActiveMessages;
	UPROPERTY()
	TMap<UHexingMessageToken*, FHexingEventGuiData> MessageDrawState;
	
private:
	float* SignalValueArray = new float[] { 0.0f, 0.0f, 0.0f };
	const float GuiColorsGrayBase = 0.4f;

	bool bDrawHexingSignals = false;
	bool bDrawHexingScalars = false;
	bool bDrawHexingPulses = false;
	bool bDrawHexingMessages = false;

	const uint32 DelayInitFrames = 10;
	uint32 InitFramesCounter = 0;
	bool bDoingGuiInit = false;

	float EventTokenCollectionTime = 0.0f;
};
