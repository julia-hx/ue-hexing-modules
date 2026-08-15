// written by @julia.hx - published under MIT license

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FHexingCoreGuiModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
