// written by @julia.hx - published under MIT license

#pragma once

#include "AssetTypeActions_Base.h"

class HEXINGCOREEDITOR_API FHexingScalarTokenAssetTypeActions : public FAssetTypeActions_Base
{
public:
	FHexingScalarTokenAssetTypeActions();
	UClass* GetSupportedClass() const override;
	FText GetName() const override;
	FColor GetTypeColor() const override;
	uint32 GetCategories() override;

	EAssetTypeCategories::Type Category;
};
