// written by @julia.hx - published under MIT license

#pragma once

#include <IAudioExtensionPlugin.h>
#include <IAudioParameterInterfaceRegistry.h>

namespace HexingTransportParameters
{
	const extern FName Name;

	namespace Inputs
	{
		const extern FName Bpm;
		const extern FName Bar;
		const extern FName Beat;
	}

	Audio::FParameterInterfacePtr GetInterface();
	void RegisterInterface();
}
