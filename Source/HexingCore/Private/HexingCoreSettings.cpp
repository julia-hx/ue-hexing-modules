// written by @julia.hx - published under MIT license

#include "HexingCoreSettings.h"

UHexingCoreSettings::UHexingCoreSettings(const FObjectInitializer& ObjectInitializer)
{
    CategoryName = TEXT("Plugins");
}

UHexingCoreSettings* UHexingCoreSettings::Get()
{
    return GetMutableDefault<UHexingCoreSettings>();
}
