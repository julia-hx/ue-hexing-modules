// Copyright @julia.hx - all rights reserved.

#pragma once

#include "AssetTypeActions_Base.h"

class HEXINGCOREEDITOR_API FHexingPulseTokenAssetTypeActions : public FAssetTypeActions_Base
{
public:
	FHexingPulseTokenAssetTypeActions();
	UClass* GetSupportedClass() const override;
	FText GetName() const override;
	FColor GetTypeColor() const override;
	uint32 GetCategories() override;

	EAssetTypeCategories::Type Category;
};
