// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingSpaceTokenActions.h"
#include "HexingCore/Public/HexingTokens/HexingSpaceToken.h"

FHexingSpaceTokenAssetTypeActions::FHexingSpaceTokenAssetTypeActions()
{
}

UClass* FHexingSpaceTokenAssetTypeActions::GetSupportedClass() const
{
	return UHexingSpaceToken::StaticClass();
}

FText FHexingSpaceTokenAssetTypeActions::GetName() const
{
	return INVTEXT("HexingSpaceToken");
}

FColor FHexingSpaceTokenAssetTypeActions::GetTypeColor() const
{
	return FColor(155, 113, 202, 255);
}

uint32 FHexingSpaceTokenAssetTypeActions::GetCategories()
{
	return Category;
}
