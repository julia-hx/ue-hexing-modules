// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingPulseTokenActions.h"
#include "HexingCore/Public/HexingTokens/HexingPulseToken.h"

FHexingPulseTokenAssetTypeActions::FHexingPulseTokenAssetTypeActions()
{
}

UClass* FHexingPulseTokenAssetTypeActions::GetSupportedClass() const
{
	return UHexingPulseToken::StaticClass();
}

FText FHexingPulseTokenAssetTypeActions::GetName() const
{
	return INVTEXT("HexingPulseToken");
}

FColor FHexingPulseTokenAssetTypeActions::GetTypeColor() const
{
	return FColor(100, 180, 180, 255);
}

uint32 FHexingPulseTokenAssetTypeActions::GetCategories()
{
	return Category;
}
