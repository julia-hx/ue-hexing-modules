// written by @julia.hx - published under MIT license

#pragma once

#include <IAudioExtensionPlugin.h>
#include <IAudioParameterInterfaceRegistry.h>

namespace HexingDeviceParameters
{
	const extern FName Name;

	namespace Inputs
	{
		const extern FName Scalar;
		const extern FName SignalX;
		const extern FName SignalY;
		const extern FName SignalZ;
	}

	Audio::FParameterInterfacePtr GetInterface();
	void RegisterInterface();
}
