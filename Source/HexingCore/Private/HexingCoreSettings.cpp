// Copyright @julia.hx - all rights reserved.

#include "HexingCoreSettings.h"

UHexingCoreSettings::UHexingCoreSettings(const FObjectInitializer& ObjectInitializer)
{
    CategoryName = TEXT("Plugins");
}

UHexingCoreSettings* UHexingCoreSettings::Get()
{
    return GetMutableDefault<UHexingCoreSettings>();
}
