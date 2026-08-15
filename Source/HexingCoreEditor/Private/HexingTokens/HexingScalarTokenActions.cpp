// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingScalarTokenActions.h"
#include "HexingCore/Public/HexingTokens/HexingScalarToken.h"

FHexingScalarTokenAssetTypeActions::FHexingScalarTokenAssetTypeActions()
{
}

UClass* FHexingScalarTokenAssetTypeActions::GetSupportedClass() const
{
	return UHexingScalarToken::StaticClass();
}

FText FHexingScalarTokenAssetTypeActions::GetName() const
{
	return INVTEXT("HexingScalarToken");
}

FColor FHexingScalarTokenAssetTypeActions::GetTypeColor() const
{
	return FColor(100, 180, 100, 255);
}

uint32 FHexingScalarTokenAssetTypeActions::GetCategories()
{
	return Category;
}
