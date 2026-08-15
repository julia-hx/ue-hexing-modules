// written by @julia.hx - published under MIT license

#include "HexingCoreMetasound/Interfaces/HexingDeviceParameters.h"

#include <AudioParameter.h>

#define LOCTEXT_NAMESPACE "HexingDeviceParameters"
#define AUDIO_PARAMETER_INTERFACE_NAMESPACE "Hexing.Device"

namespace HexingDeviceParameters
{
	const FName Name = AUDIO_PARAMETER_INTERFACE_NAMESPACE;

	namespace Inputs
	{
		const FName Scalar = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Scalar");
		const FName SignalX = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("SignalX");
		const FName SignalY = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("SignalY");
		const FName SignalZ = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("SignalZ");
	}

	Audio::FParameterInterfacePtr GetInterface()
	{
		struct FInterface : public Audio::FParameterInterface
		{
			FInterface() : FParameterInterface(HexingDeviceParameters::Name, { 1, 0 })
			{
				Inputs = {
					{
						LOCTEXT("Scalar", "Scalar"),
						LOCTEXT("ScalarDescription", "Hexing Device Scalar control value. Range -1.0 <-> 1.0. Value 0.0 is neutral. Suggested use: expression similar to MIDI Control Wheel or Velocity."),
						FName(),
						{ Inputs::Scalar, 0.0f }
					},
					{
						LOCTEXT("SignalX", "SignalX"),
						LOCTEXT("SignalXDescription", "Hexing Device SignalX constrol value. Range -1.0 <-> 1.0. Value 0.0 is neutral. Suggested use: gain/volume."),
						FName(),
						{ Inputs::SignalX, 0.0f }
					},
					{
						LOCTEXT("SignalY", "SignalY"),
						LOCTEXT("SignalYDescription", "Hexing Device SignalY constrol value. Range -1.0 <-> 1.0. Value 0.0 is neutral. Suggested use: left/right panning."),
						FName(),
						{ Inputs::SignalY, 0.0f }
					},
					{
						LOCTEXT("SignalZ", "SignalZ"),
						LOCTEXT("SignalZDescription", "Hexing Device SignalZ constrol value. Range -1.0 <-> 1.0. Value 0.0 is neutral. Suggested use: pitch - multiply by 36 for 3 octave MIDI note range."),
						FName(),
						{ Inputs::SignalZ, 0.0f }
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
