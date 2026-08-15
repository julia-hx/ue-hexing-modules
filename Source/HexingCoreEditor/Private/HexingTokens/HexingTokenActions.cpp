// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingTokenActions.h"
#include "HexingCore/Public/HexingTokens/HexingToken.h"

FHexingTokenAssetTypeActions::FHexingTokenAssetTypeActions()
{
}

UClass* FHexingTokenAssetTypeActions::GetSupportedClass() const
{
	return UHexingToken::StaticClass();
}

FText FHexingTokenAssetTypeActions::GetName() const
{
	return INVTEXT("HexingToken");
}

FColor FHexingTokenAssetTypeActions::GetTypeColor() const
{
	return FColor::Black;
}

uint32 FHexingTokenAssetTypeActions::GetCategories()
{
	return Category;
}
