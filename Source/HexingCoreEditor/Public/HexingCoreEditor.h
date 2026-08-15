// written by @julia.hx - published under MIT license

#pragma once

#include <Modules/ModuleManager.h>
#include <Styling/SlateStyle.h>

#include "HexingTokens/HexingMessageTokenActions.h"
#include "HexingTokens/HexingPulseTokenActions.h"
#include "HexingTokens/HexingScalarTokenActions.h"
#include "HexingTokens/HexingSignalTokenActions.h"
#include "HexingTokens/HexingSpaceTokenActions.h"
#include "HexingTokens/HexingTokenActions.h"

static EAssetTypeCategories::Type HexingCoreCategory;

class FHexingCoreEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
	virtual bool SupportsAutomaticShutdown() override { return true; } // Setting to false bypasses any shutdown issues, but doesn't handle memory

	FName HexingStyleSetName;

private:
	// Approach without TSharedPtr better? Seems ok for now
	TSharedPtr<FHexingMessageTokenAssetTypeActions> HexingMessageTokenAssetTypeActions;
	TSharedPtr<FHexingPulseTokenAssetTypeActions> HexingPulseTokenAssetTypeActions;
	TSharedPtr<FHexingScalarTokenAssetTypeActions> HexingScalarTokenAssetTypeActions;
	TSharedPtr<FHexingSignalTokenAssetTypeActions> HexingSignalTokenAssetTypeActions;
	TSharedPtr<FHexingSpaceTokenAssetTypeActions> HexingSpaceTokenAssetTypeActions;
};
