// written by @julia.hx - published under MIT license

#include "HexingCore.h"

#include "MetasoundFrontendModuleRegistrationMacros.h"
#include "MetasoundFrontendRegistries.h"

#include "HexingCoreMetasound/Interfaces/HexingDeviceParameters.h"
#include "HexingCoreMetasound/Interfaces/HexingTransportParameters.h"

#define LOCTEXT_NAMESPACE "FHexingCoreModule"

void FHexingCoreModule::StartupModule()
{
	HexingDeviceParameters::RegisterInterface();
	HexingTransportParameters::RegisterInterface();

	//FMetasoundFrontendRegistryContainer::Get()->RegisterPendingNodes();
	METASOUND_REGISTER_ITEMS_IN_MODULE
}

void FHexingCoreModule::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FHexingCoreModule, HexingCore)
