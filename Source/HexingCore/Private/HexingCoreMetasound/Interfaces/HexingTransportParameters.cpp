// written by @julia.hx - published under MIT license

#include "HexingCoreMetasound/Interfaces/HexingTransportParameters.h"

#include <AudioParameter.h>
#include <MetasoundDataReference.h>
#include <MetasoundPrimitives.h>
#include <MetasoundTrigger.h>

#define LOCTEXT_NAMESPACE "HexingTransportParameters"
#define AUDIO_PARAMETER_INTERFACE_NAMESPACE "Hexing.Transport"

namespace HexingTransportParameters
{
	const FName Name = AUDIO_PARAMETER_INTERFACE_NAMESPACE;

	namespace Inputs
	{
		const FName Bpm = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Bpm");
		const FName Bar = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Bar");
		const FName Beat = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Beat");
	}

	Audio::FParameterInterfacePtr GetInterface()
	{
		struct FInterface : public Audio::FParameterInterface
		{
			FInterface() : FParameterInterface(HexingTransportParameters::Name, { 1, 0 })
			{
				Inputs = {
					{
						LOCTEXT("Bpm", "Bpm"),
						LOCTEXT("BpmDescription", "HexingSpace Bpm."),
						FName(),
						{ Inputs::Bpm, 120.0f }
					},
					{
						LOCTEXT("Bar", "Bar"),
						LOCTEXT("BarDescription", "Current HexingSpace Bar."),
						Metasound::GetMetasoundDataTypeName<int32>(),
						{ Inputs::Bar, 1 }
					},
					{
						LOCTEXT("Beat", "Beat"),
						LOCTEXT("BeatDescription", "Current HexingSpace Beat."),
						Metasound::GetMetasoundDataTypeName<int32>(),
						{ Inputs::Beat, 1 }
					}
				};
			}
		};
		
		static Audio::FParameterInterfacePtr InterfacePtr;
		if (!InterfacePtr.IsValid())
		{
			InterfacePtr = MakeShared<FInterface>();
		}
		return InterfacePtr;
	}

	void RegisterInterface()
	{
		Audio::IAudioParameterInterfaceRegistry& InterfaceRegistry = Audio::IAudioParameterInterfaceRegistry::Get();
		InterfaceRegistry.RegisterInterface(GetInterface());
	}
}
#undef AUDIO_PARAMETER_INTERFACE_NAMESPACE
#undef LOCTEXT_NAMESPACE
