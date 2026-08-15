// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingMessageTokenActions.h"
#include "HexingCore/Public/HexingTokens/HexingMessageToken.h"

FHexingMessageTokenAssetTypeActions::FHexingMessageTokenAssetTypeActions()
{
}

UClass* FHexingMessageTokenAssetTypeActions::GetSupportedClass() const
{
	return UHexingMessageToken::StaticClass();
}

FText FHexingMessageTokenAssetTypeActions::GetName() const
{
	return INVTEXT("HexingMessageToken");
}

FColor FHexingMessageTokenAssetTypeActions::GetTypeColor() const
{
	return FColor(180, 100, 180, 255);
}

uint32 FHexingMessageTokenAssetTypeActions::GetCategories()
{
	return Category;
}
