// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingSignalTokenActions.h"
#include "HexingCore/Public/HexingTokens/HexingSignalToken.h"

FHexingSignalTokenAssetTypeActions::FHexingSignalTokenAssetTypeActions()
{
}

UClass* FHexingSignalTokenAssetTypeActions::GetSupportedClass() const
{
	return UHexingSignalToken::StaticClass();
}

FText FHexingSignalTokenAssetTypeActions::GetName() const
{
	return INVTEXT("HexingSignalToken");
}

FColor FHexingSignalTokenAssetTypeActions::GetTypeColor() const
{
	return FColor(180, 180, 100, 255);
}

uint32 FHexingSignalTokenAssetTypeActions::GetCategories()
{
	return Category;
}
