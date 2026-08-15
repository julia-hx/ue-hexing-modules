// written by @julia.hx - published under MIT license

#include "HexingCoreSubsystems/HexingDebugSubsystem.h"
#include "HexingCoreActors/HexingDevice.h"

#if HEXING_DEBUG
DEFINE_LOG_CATEGORY(LogHexing);
static TAutoConsoleVariable<int32> CVarHexingLogVerbose(
	TEXT("hx.Debug.LogVerbose"),
	0,
	TEXT("Toggle Hexing Debug Logging verbose message loggin on and off with 1 and 0."),
	FConsoleVariableDelegate::CreateLambda([](const IConsoleVariable* ConsoleVar){ UHexingDebugSubsystem::OnCVarVerboseChange(ConsoleVar->GetInt()); })
);
#endif

bool UHexingDebugSubsystem::bLogVerbose = false;

void UHexingDebugSubsystem::LogMessage(FString Message)
{
#if HEXING_DEBUG
	if (!bLogVerbose) { return; }
	UE_LOG(LogHexing, Log, TEXT("%s"), *Message);
#endif
}

void UHexingDebugSubsystem::LogWarning(FString WarningMessage)
{
#if HEXING_DEBUG
	UE_LOG(LogHexing, Warning, TEXT("%s"), *WarningMessage);
#endif
}

void UHexingDebugSubsystem::LogError(FString ErrorMessage)
{
#if HEXING_DEBUG
	UE_LOG(LogHexing, Error, TEXT("%s"), *ErrorMessage);
#endif
}

void UHexingDebugSubsystem::LogObjectStatus(UObject* Object, FString StatusMessage, bool bIsWarning)
{
#if HEXING_DEBUG
	FString ObjectName;
	if (!IsValid(Object))
	{
		ObjectName = Object == nullptr ? "NULL" : "Invalidated Object";
	}
	else
	{
		ObjectName = Cast<AHexingDevice>(Object) ? Cast<AHexingDevice>(Object)->GetDeviceName() : Object->GetName();
	}
	FString Message = ObjectName + " " + StatusMessage;
	if (bIsWarning) { LogWarning(Message); }
	else { LogMessage(Message); }
#endif
}

void UHexingDebugSubsystem::OnCVarVerboseChange(int32 Value)
{
#if HEXING_DEBUG
	bLogVerbose = Value == 1;
#endif
}
