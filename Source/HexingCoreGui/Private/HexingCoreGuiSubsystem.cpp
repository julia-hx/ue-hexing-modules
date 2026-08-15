// written by @julia.hx - published under MIT license

#include "HexingCoreGuiSubsystem.h"
#include <HAL/IConsoleManager.h>
#include <Kismet/GameplayStatics.h>
#include <imgui.h>

#include "HexingCoreSubsystems/HexingCoreSubsystem.h"
#include "HexingCoreSubsystems/HexingDebugSubsystem.h"

#include "HexingCoreActors/HexingDevice.h"
#include "HexingCoreActors/HexingSpace.h"

#include "HexingTokens/HexingScalarToken.h"
#include "HexingTokens/HexingSignalToken.h"
#include "HexingTokens/HexingPulseToken.h"
#include "HexingTokens/HexingMessageToken.h"
#include "HexingTokens/HexingSpaceToken.h"

static TAutoConsoleVariable<int32> CVarHexingGuiDraw(
	TEXT("hx.Gui.Draw"), 
	0,
	TEXT("Toggle Hexing Gui drawing on and off with 1 and 0."),
	FConsoleVariableDelegate::CreateLambda([](const IConsoleVariable* ConsoleVar) { UHexingCoreGuiSubsystem::OnCVarChange(ConsoleVar->GetInt()); })
);

static const ImVec2 TokensGuiSize = ImVec2(380, 320);
static const float EventTokenCollectionInterval = 3.0f;

bool UHexingCoreGuiSubsystem::bDrawHexingGui = false;
bool UHexingCoreGuiSubsystem::bDrawHexingGuiCVar = false;

void UHexingCoreGuiSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	ImGui::StyleColorsClassic(&ImGui::GetStyle());

	HexingCore = GetWorld()->GetSubsystem<UHexingCoreSubsystem>();
	HexingMath = GetWorld()->GetSubsystem<UHexingMathSubsystem>();
	HexingDebug = GetWorld()->GetSubsystem<UHexingDebugSubsystem>();

	bDoingGuiInit = true;
	InitFramesCounter = 0;
}

void UHexingCoreGuiSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!IsValid(HexingCore) || !IsValid(HexingMath) || !IsValid(HexingDebug)) { return; }
	
	if (bDoingGuiInit)
	{
		if (++InitFramesCounter >= DelayInitFrames)
		{
			InitHexingGui();
		}
		return;
	}
	
	if(!ShouldDrawGui()) { return; }

	DrawHexingGui();

	float WorldTime = UGameplayStatics::GetRealTimeSeconds(GetWorld());
	if (WorldTime >= EventTokenCollectionTime)
	{
		CollectActivePulses();
		CollectActiveMessages();
		EventTokenCollectionTime = WorldTime + EventTokenCollectionInterval;
	}
	
	if (bDrawHexingScalars) { DrawHexingScalars(); }
	if (bDrawHexingSignals) { DrawHexingSignals(); }
	if (bDrawHexingPulses) { DrawHexingPulses(DeltaTime); }
	if (bDrawHexingMessages) { DrawHexingMessages(DeltaTime); }

	for (TTuple<UHexingSpaceToken*, bool> DrawState : HexingSpaceDrawState)
	{
		if (DrawState.Value)
		{
			DrawHexingSpace(DrawState.Key);
		}
	}
}

TStatId UHexingCoreGuiSubsystem::GetStatId() const
{
	return TStatId();
}

void UHexingCoreGuiSubsystem::OnCVarChange(int32 Value)
{
	if (Value != 1)
	{
		bDrawHexingGui = false;
		bDrawHexingGuiCVar = false;
		return;
	}
	bDrawHexingGui = true;
	bDrawHexingGuiCVar = true;
}

FString UHexingCoreGuiSubsystem::GetObjectName(UObject* Object)
{
	if(!IsValid(Object)) { return "None"; }
	return Cast<AHexingDevice>(Object) ? Cast<AHexingDevice>(Object)->GetDeviceName() : Object->GetName();
}

void UHexingCoreGuiSubsystem::ForceText(const FString Message)
{
#if PLATFORM_LINUX
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wformat"
#endif
	ImGui::Text(TCHAR_TO_UTF8(*Message));
#if PLATFORM_LINUX
#pragma clang diagnostic pop
#endif
}

void UHexingCoreGuiSubsystem::InitHexingGui()
{
	HexingDebug->LogMessage("HexingCoreGui init");
	HexingSpaces = HexingCore->GetRegisteredHexingSpaceTokens();
	for (UHexingSpaceToken* Token : HexingSpaces)
	{
		HexingSpaceDrawState.Add(Token, false);
	}
	CollectActivePulses();
	CollectActiveMessages();
	EventTokenCollectionTime = UGameplayStatics::GetRealTimeSeconds(GetWorld()) + EventTokenCollectionInterval;
	bDoingGuiInit = false;
}

bool UHexingCoreGuiSubsystem::ShouldDrawGui()
{
	if(bDrawHexingGuiCVar != bDrawHexingGui) return false; // enables manual window closing
	return bDrawHexingGuiCVar;
}

void UHexingCoreGuiSubsystem::DrawHexingGui()
{
	ImGui::Begin("HexingGui", &bDrawHexingGui, ImGuiWindowFlags_AlwaysAutoResize);
	
	if (ImGui::CollapsingHeader("Hexing Spaces", ImGuiTreeNodeFlags_DefaultOpen))
	{
		for (UHexingSpaceToken* HexingSpace : HexingSpaces)
		{
			if (!IsValid(HexingSpace) || !HexingSpaceDrawState.Contains(HexingSpace)) { continue; }
			if (ImGui::Button(TCHAR_TO_ANSI(*HexingSpace->GetTokenName()), ImVec2(200, 20)))
			{
				HexingSpaceDrawState[HexingSpace] = !HexingSpaceDrawState[HexingSpace];
			}
		}

		if (ImGui::CollapsingHeader("Hexing Tokens"))
		{
			ImGui::Checkbox("Scalars", &bDrawHexingScalars);
			ImGui::Checkbox("Signals", &bDrawHexingSignals);
			ImGui::Checkbox("Pulses", &bDrawHexingPulses);
			ImGui::Checkbox("Messages", &bDrawHexingMessages);
		}
		
		if (ImGui::CollapsingHeader("Stats", ImGuiTreeNodeFlags_DefaultOpen))
		{
			ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
		}
	}
	ImGui::End();
}

void UHexingCoreGuiSubsystem::DrawHexingSpace(UHexingSpaceToken* HexingSpace)
{
	if (!IsValid(HexingSpace)) { return; }

	ImGui::Begin(TCHAR_TO_ANSI(*HexingSpace->GetTokenName()), &HexingSpaceDrawState[HexingSpace], ImGuiWindowFlags_AlwaysAutoResize);

	AHexingSpace* HexingSpaceActor = HexingCore->GetHexingSpaceActor(HexingSpace);

	if (ImGui::CollapsingHeader("Transport", ImGuiTreeNodeFlags_DefaultOpen))
	{
		FString TransportInfo = FString::SanitizeFloat(HexingSpace->Bpm) + " | " + FString::FromInt(HexingSpace->Bar) + " | " + FString::FromInt(HexingSpace->Beat);
		ForceText(TransportInfo);

		if (!IsValid(HexingSpaceActor)) { ImGui::End(); return; }
		
		ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3, 0.5, 0.3, 1));
		if (ImGui::Button("Prep", ImVec2(40, 20)))
		{
			HexingSpaceActor->PreparePlay();
		}
		ImGui::PopStyleColor();
		ImGui::SameLine();
		
		ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.3, 0.7, 0.3, 1));
		if (ImGui::Button("Play", ImVec2(40, 20)))
		{
			HexingSpaceActor->Play();
		}
		ImGui::PopStyleColor();
		ImGui::SameLine();
		
		ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.5, 0.4, 0.5, 1));
		if (ImGui::Button("Stop", ImVec2(40, 20)))
		{
			HexingSpaceActor->Stop();
		}
		ImGui::PopStyleColor();
	}

	if (ImGui::CollapsingHeader("Devices", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGuiWindowFlags WindowFlags = ImGuiWindowFlags_AlwaysHorizontalScrollbar;
		ImGui::BeginChild("Space_Devices", ImVec2(240, 200), false, WindowFlags);

		TArray<AHexingDevice*> Devices = HexingCore->GetRegisteredDevices(HexingSpace);

		for (AHexingDevice* Device : Devices)
		{
			if (!IsValid(Device)) { continue; }
			bool bIsDeviceActive = Device->IsDeviceActive();
			FString DeviceName = Device->GetDeviceName();
			ImGui::Checkbox(TCHAR_TO_ANSI(*DeviceName), &bIsDeviceActive);
			if (bIsDeviceActive != Device->IsDeviceActive())
			{
				Device->SetDeviceActive(bIsDeviceActive);
			}
		}

		ImGui::EndChild();
	}

	ImGui::End();
}

void UHexingCoreGuiSubsystem::DrawHexingScalars()
{
	ImGui::Begin("Hexing Scalars", &bDrawHexingScalars, ImGuiWindowFlags_AlwaysAutoResize);
	ImGui::BeginChild("Scalars_0", TokensGuiSize, 0, ImGuiWindowFlags_HorizontalScrollbar);
	TArray<UHexingScalarToken*> Scalars = HexingCore->GetActiveScalarTokens();
	int32 ScalarIndex = 0;
	for (UHexingScalarToken* ScalarToken : Scalars)
	{
		if (!IsValid(ScalarToken)) { continue; }

		ImGui::PushID(ScalarIndex);
		
		float ScalarValue = ScalarToken->Read();
		FString ScalarName = ScalarToken->GetTokenName();
		if (ScalarToken->bManualOverride)
		{
			ImGui::SliderFloat(TCHAR_TO_ANSI(*ScalarName), &ScalarToken->ManualOverrideValue, -1.0f, 1.0f);
		}
		else
		{
			ImGui::SliderFloat(TCHAR_TO_ANSI(*ScalarName), &ScalarValue, -1.0f, 1.0f);
		}

		ImGui::Checkbox("Manual Override", &ScalarToken->bManualOverride);
		ImGui::SameLine();
		if(ImGui::Button("Reset") && ScalarToken->bManualOverride) { ScalarToken->ManualOverrideValue = 0.0f; }
		ScalarIndex++;

		ImGui::PopID();
	}
	ImGui::EndChild();
	ImGui::End();
}

void UHexingCoreGuiSubsystem::DrawHexingSignals()
{
	ImGui::Begin("Hexing Signals", &bDrawHexingSignals, ImGuiWindowFlags_AlwaysAutoResize);
	ImGui::BeginChild("Signals_0", TokensGuiSize, 0, ImGuiWindowFlags_HorizontalScrollbar);
	TArray<UHexingSignalToken*> Signals = HexingCore->GetActiveSignalTokens();
	int32 SignalIndex = 0;
	for (UHexingSignalToken* SignalToken : Signals)
	{
		if (!IsValid(SignalToken)) { return; }

		ImGui::PushID(SignalIndex);
		
		FString SignalName = SignalToken->GetTokenName();
		FVector SignalValue = SignalToken->bManualOverride ? SignalToken->ManualOverrideValue : SignalToken->Read();
		SignalValueArray[0] = (float)SignalValue.X;
		SignalValueArray[1] = (float)SignalValue.Y;
		SignalValueArray[2] = (float)SignalValue.Z;
		
		ImGui::SliderFloat3(TCHAR_TO_ANSI(*SignalName), SignalValueArray, -1.0f, 1.0f);

		ImGui::Checkbox("Manual Override", &SignalToken->bManualOverride);
		
		// Reset per axis
		ImGui::PushItemWidth(16);
		ImGui::SameLine();
		if(ImGui::Button("X") && SignalToken->bManualOverride) { SignalValueArray[0] = 0.0f; }
		ImGui::SameLine();
		if(ImGui::Button("Y") && SignalToken->bManualOverride) { SignalValueArray[1] = 0.0f; }
		ImGui::SameLine();
		if(ImGui::Button("Z") && SignalToken->bManualOverride) { SignalValueArray[2] = 0.0f; }
		ImGui::PopItemWidth();
		// Reset all
		ImGui::SameLine();
		if (ImGui::Button("Reset") && SignalToken->bManualOverride)
		{
			SignalValueArray[0] = 0.0f;
			SignalValueArray[1] = 0.0f;
			SignalValueArray[2] = 0.0f;
		}

		ImGui::PopID();

		// Push manual override value back to Token
		if (SignalToken->bManualOverride)
		{
			SignalToken->ManualOverrideValue = FVector(SignalValueArray[0], SignalValueArray[1], SignalValueArray[2]);
		}

		SignalIndex++;
	}
	ImGui::EndChild();
	ImGui::End();
}

void UHexingCoreGuiSubsystem::DrawHexingPulses(float DeltaTime)
{
	CollectActivePulses();
	
	ImGui::Begin("Hexing Pulses", &bDrawHexingPulses, ImGuiWindowFlags_AlwaysAutoResize);
	
	ImGui::BeginChild("Pulses_0", TokensGuiSize, 0, ImGuiWindowFlags_HorizontalScrollbar);
	for (size_t i = 0; i < ActivePulses.Num(); i++)
	{
		UHexingPulseToken* Pulse = ActivePulses[i];
		if(!IsValid(Pulse) || !PulseDrawState.Contains(Pulse)) { continue; }
		
		// State marker		
		ImGui::PushID(i);
		// Decay BroadcastFreshness and use for marker Color
		PulseDrawState[Pulse].BroadcastFreshness = HexingMath->LerpSmooth(PulseDrawState[Pulse].BroadcastFreshness, 0.0f, DeltaTime, 0.24);
		float GrayBase = GuiColorsGrayBase;
		float ColorValue = PulseDrawState[Pulse].BroadcastFreshness * (1.0f - GrayBase) + GrayBase;
		ImColor Color = ImColor(GrayBase, ColorValue, ColorValue);
		ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)Color);
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)Color);
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)Color);
		ImGui::Button(" ");
		ImGui::PopStyleColor(3);
		ImGui::PopID();
		
		// Pulse name is also Details Button
		ImGui::SameLine();
		if (ImGui::Button(TCHAR_TO_ANSI(*Pulse->GetTokenName())))
		{
			PulseDrawState[Pulse].bShowDetails = !PulseDrawState[Pulse].bShowDetails;
		}

		if (PulseDrawState[Pulse].bShowDetails)
		{
			DrawHexingPulseDetails(Pulse);
		}
	}
	ImGui::EndChild();

	ImGui::Separator();
	if (ImGui::Button("Close Pulse Details"))
	{
		for (UHexingPulseToken* Pulse : ActivePulses)
		{
			if(PulseDrawState.Contains(Pulse)) { PulseDrawState[Pulse].bShowDetails = false; }
		}
	}
	ImGui::End();
}

void UHexingCoreGuiSubsystem::DrawHexingPulseDetails(UHexingPulseToken* Pulse)
{
	if(!IsValid(Pulse) || !PulseDrawState.Contains(Pulse)) { return; }
	ImGui::Begin(TCHAR_TO_ANSI(*Pulse->GetTokenName()), &PulseDrawState[Pulse].bShowDetails, ImGuiWindowFlags_AlwaysAutoResize);

	// State marker - decayed from main Pulse Gui!
	ImGui::PushID(1);
	float GrayBase = GuiColorsGrayBase;
	float ColorValue = PulseDrawState[Pulse].BroadcastFreshness * (1.0f - GrayBase) + GrayBase;
	ImColor Color = ImColor(GrayBase, ColorValue, ColorValue);
	ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)Color);
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)Color);
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)Color);
	ImGui::Button("Broadcast");
	ImGui::PopStyleColor(3);
	ImGui::PopID();

	if (Pulse->IsBound())
	{
		ImGui::Separator();
		ImGui::Text("Bound to:");
		ImGui::SameLine();
		ForceText(GetObjectName(Pulse->GetBoundObject()));
	}

	if (ImGui::CollapsingHeader("Values"))
	{
		float ScalarValue = Pulse->Scalar;
		ImGui::SliderFloat("Scalar", &ScalarValue, -1.0f, 1.0f);
		float SignalValueX = Pulse->Signal.X;
		ImGui::SliderFloat("Signal X", &SignalValueX, -1.0f, 1.0f);
		float SignalValueY = Pulse->Signal.Y;
		ImGui::SliderFloat("Signal Y", &SignalValueY, -1.0f, 1.0f);
		float SignalValueZ = Pulse->Signal.Z;
		ImGui::SliderFloat("Signal Z", &SignalValueZ, -1.0f, 1.0f);
	}

	if (ImGui::CollapsingHeader("Listeners"))
	{
		ImGui::BeginChild("Pulse_Listeners", ImVec2(300, 260), 0, ImGuiWindowFlags_HorizontalScrollbar);
		TArray<AActor*> Listeners = HexingCore->GetPulseListenersForToken(Pulse);
		for (AActor* Listener : Listeners)
		{
			ForceText(GetObjectName(Listener));
		}
		ImGui::EndChild();
	}

	ImGui::End();
}

void UHexingCoreGuiSubsystem::DrawHexingMessages(float DeltaTime)
{
	CollectActiveMessages();
	
	ImGui::Begin("Hexing Messages", &bDrawHexingMessages, ImGuiWindowFlags_AlwaysAutoResize);
	ImGui::BeginChild("Messages_0", TokensGuiSize, 0, ImGuiWindowFlags_HorizontalScrollbar);
	for (size_t i = 0; i < ActiveMessages.Num(); i++)
	{
		UHexingMessageToken* Message = ActiveMessages[i];
		if(!IsValid(Message) || !MessageDrawState.Contains(Message)) { continue; }
		
		// State marker		
		ImGui::PushID(i);
		// Decay BroadcastFreshness and use for marker Color
		MessageDrawState[Message].BroadcastFreshness = HexingMath->LerpSmooth(MessageDrawState[Message].BroadcastFreshness, 0.0f, DeltaTime, 0.1);
		float GrayBase = GuiColorsGrayBase;
		float ColorValue = MessageDrawState[Message].BroadcastFreshness * (1.0f - GrayBase) + GrayBase;
		ImColor Color = ImColor(ColorValue, GrayBase, ColorValue);
		ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)Color);
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)Color);
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)Color);
		ImGui::Button(" ");
		ImGui::PopStyleColor(3);
		ImGui::PopID();
		
		// Message name is also Details Button
		ImGui::SameLine();
		if (ImGui::Button(TCHAR_TO_ANSI(*Message->GetTokenName())))
		{
			MessageDrawState[Message].bShowDetails = !MessageDrawState[Message].bShowDetails;
		}

		if (MessageDrawState[Message].bShowDetails)
		{
			DrawHexingMessageDetails(Message);
		}
	}

	ImGui::EndChild();

	ImGui::Separator();
	if (ImGui::Button("Close Message Details"))
	{
		for (UHexingMessageToken* Message : ActiveMessages)
		{
			if (MessageDrawState.Contains(Message)) { MessageDrawState[Message].bShowDetails = false; }
		}
	}
	ImGui::End();
}

void UHexingCoreGuiSubsystem::DrawHexingMessageDetails(UHexingMessageToken* Message)
{
	if(!IsValid(Message) || !MessageDrawState.Contains(Message)) { return; }
	ImGui::Begin(TCHAR_TO_ANSI(*Message->GetTokenName()), &MessageDrawState[Message].bShowDetails, ImGuiWindowFlags_AlwaysAutoResize);

	// State marker - decayed from main Message Gui!
	ImGui::PushID(1);
	float GrayBase = GuiColorsGrayBase;
	float ColorValue = MessageDrawState[Message].BroadcastFreshness * (1.0f - GrayBase) + GrayBase;
	ImColor Color = ImColor(ColorValue, GrayBase, ColorValue);
	ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)Color);
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)Color);
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)Color);
	ImGui::Button("Broadcast");
	ImGui::PopStyleColor(3);
	ImGui::PopID();

	if (Message->IsBound())
	{
		ImGui::Separator();
		ImGui::Text("Bound to:");
		ImGui::SameLine();
		ForceText(*GetObjectName(Message->GetBoundObject()));
	}

	if (ImGui::CollapsingHeader("Value"))
	{
		ForceText(*Message->Read());
	}

	if (ImGui::CollapsingHeader("Listeners"))
	{
		ImGui::BeginChild("Message_Listeners", ImVec2(300, 260));
		TArray<AActor*> Listeners = HexingCore->GetMessageListenersForToken(Message);
		for (AActor* Listener : Listeners)
		{
			ForceText(*GetObjectName(Listener));
		}
		ImGui::EndChild();
	}

	ImGui::End();
}

void UHexingCoreGuiSubsystem::CollectActivePulses()
{
	TArray<UHexingPulseToken*> ActivePulseTokens = HexingCore->GetActivePulseTokens();
	for (UHexingPulseToken* Pulse : ActivePulseTokens)
	{
		if(!IsValid(Pulse) || ActivePulses.Contains(Pulse)) { continue; }
		ActivePulses.Add(Pulse);
		FHexingEventGuiData PulseData;
		if(!PulseDrawState.Contains(Pulse)) { PulseDrawState.Add(Pulse, PulseData); }
		else { PulseDrawState[Pulse] = PulseData; }
		Pulse->OnPulseDelegate.AddUObject(this, &UHexingCoreGuiSubsystem::OnHexingPulse);
	}
}

void UHexingCoreGuiSubsystem::CollectActiveMessages()
{
	TArray<UHexingMessageToken*> HexingMessageTokens = HexingCore->GetActiveMessageTokens();
	for (UHexingMessageToken* Message : HexingMessageTokens)
	{
		if (!IsValid(Message) || ActiveMessages.Contains(Message)) { continue; }
		ActiveMessages.Add(Message);
		FHexingEventGuiData MessageData;
		if (!MessageDrawState.Contains(Message)) { MessageDrawState.Add(Message, MessageData); }
		else { MessageDrawState[Message] = MessageData; }
		Message->OnMessageDelegate.AddUObject(this, &UHexingCoreGuiSubsystem::OnHexingMessage);
	}
}

void UHexingCoreGuiSubsystem::OnHexingPulse(UHexingPulseToken* Token, float Scalar, FVector Signal)
{
	if(!IsValid(Token) || !PulseDrawState.Contains(Token)) { return; }
	PulseDrawState[Token].BroadcastFreshness = 1.0f;
}

void UHexingCoreGuiSubsystem::OnHexingMessage(UHexingMessageToken* Token, const FString& Message)
{
	if (!IsValid(Token) || !MessageDrawState.Contains(Token)) { return; }
	MessageDrawState[Token].BroadcastFreshness = 1.0f;
}
