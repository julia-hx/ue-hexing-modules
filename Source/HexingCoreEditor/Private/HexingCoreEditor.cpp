// written by @julia.hx - published under MIT license

#include "HexingCoreEditor.h"
#include <Interfaces/IPluginManager.h>
#include <Styling/SlateStyle.h>
#include <Styling/SlateStyleRegistry.h>

#define LOCTEXT_NAMESPACE "FHexingCoreEditorModule"

void FHexingCoreEditorModule::StartupModule()
{
	// Register assets
	IAssetTools& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
	HexingCoreCategory = AssetToolsModule.RegisterAdvancedAssetCategory(FName(TEXT("HexingCore")), LOCTEXT("HexingCoreCategory", "HexingCore"));

	HexingMessageTokenAssetTypeActions = MakeShared<FHexingMessageTokenAssetTypeActions>();
	HexingPulseTokenAssetTypeActions = MakeShared<FHexingPulseTokenAssetTypeActions>();
	HexingScalarTokenAssetTypeActions = MakeShared<FHexingScalarTokenAssetTypeActions>();
	HexingSignalTokenAssetTypeActions = MakeShared<FHexingSignalTokenAssetTypeActions>();
	HexingSpaceTokenAssetTypeActions = MakeShared<FHexingSpaceTokenAssetTypeActions>();

	HexingMessageTokenAssetTypeActions->Category = HexingCoreCategory;
	HexingPulseTokenAssetTypeActions->Category = HexingCoreCategory;
	HexingScalarTokenAssetTypeActions->Category = HexingCoreCategory;
	HexingSignalTokenAssetTypeActions->Category = HexingCoreCategory;
	HexingSpaceTokenAssetTypeActions->Category = HexingCoreCategory;

	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(HexingMessageTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(HexingPulseTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(HexingScalarTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(HexingSignalTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(HexingSpaceTokenAssetTypeActions.ToSharedRef());

	// Styles
	FSlateStyleSet* HexingStyleSet = new FSlateStyleSet("HexingStyle");
	HexingStyleSetName = HexingStyleSet->GetStyleSetName();
	FString ContentDir = IPluginManager::Get().FindPlugin("HexingModules")->GetBaseDir();
	HexingStyleSet->SetContentRoot(ContentDir);

	FSlateImageBrush* ThumbnailBrush = new FSlateImageBrush(HexingStyleSet->RootToContentDir(TEXT("Resources/Icon128"), TEXT(".png")), FVector2D(128.f, 128.f));
	if (ThumbnailBrush)
	{
		HexingStyleSet->Set("ClassThumbnail.HexingToken", ThumbnailBrush);
		
		HexingStyleSet->Set("ClassThumbnail.HexingCoreSettings", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingCoreSubsystem", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingDebugSubsystem", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingMathSubsystem", ThumbnailBrush);

		HexingStyleSet->Set("ClassThumbnail.HexingDevice", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingDeviceGroup", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingSpace", ThumbnailBrush);

		HexingStyleSet->Set("ClassThumbnail.HexingMaterialComponent", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingPolyAudioComponent", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingPolyAudioVoice", ThumbnailBrush);
		HexingStyleSet->Set("ClassThumbnail.HexingTransformComponent", ThumbnailBrush);
	}

	FSlateImageBrush* MessageTokenBrush = new FSlateImageBrush(HexingStyleSet->RootToContentDir(TEXT("Resources/ThumbsRound/MessageToken"), TEXT(".png")), FVector2D(128.f, 128.f));
	if (MessageTokenBrush)
	{
		HexingStyleSet->Set("ClassThumbnail.HexingMessageToken", MessageTokenBrush);
	}

	FSlateImageBrush* PulseTokenBrush = new FSlateImageBrush(HexingStyleSet->RootToContentDir(TEXT("Resources/ThumbsRound/PulseToken"), TEXT(".png")), FVector2D(128.f, 128.f));
	if (PulseTokenBrush)
	{
		HexingStyleSet->Set("ClassThumbnail.HexingPulseToken", PulseTokenBrush);
	}

	FSlateImageBrush* ScalarTokenBrush = new FSlateImageBrush(HexingStyleSet->RootToContentDir(TEXT("Resources/ThumbsRound/ScalarToken"), TEXT(".png")), FVector2D(128.f, 128.f));
	if (ScalarTokenBrush)
	{
		HexingStyleSet->Set("ClassThumbnail.HexingScalarToken", ScalarTokenBrush);
	}

	FSlateImageBrush* SignalTokenBrush = new FSlateImageBrush(HexingStyleSet->RootToContentDir(TEXT("Resources/ThumbsRound/SignalToken"), TEXT(".png")), FVector2D(128.f, 128.f));
	if (SignalTokenBrush)
	{
		HexingStyleSet->Set("ClassThumbnail.HexingSignalToken", SignalTokenBrush);
	}

	FSlateImageBrush* SpaceTokenBrush = new FSlateImageBrush(HexingStyleSet->RootToContentDir(TEXT("Resources/ThumbsRound/SpaceToken"), TEXT(".png")), FVector2D(128.f, 128.f));
	if (SpaceTokenBrush)
	{
		HexingStyleSet->Set("ClassThumbnail.HexingSpaceToken", SpaceTokenBrush);
	}

	FSlateStyleRegistry::RegisterSlateStyle(*HexingStyleSet);
}

void FHexingCoreEditorModule::ShutdownModule()
{
	FSlateStyleRegistry::UnRegisterSlateStyle(HexingStyleSetName);

	if (!FModuleManager::Get().IsModuleLoaded("AssetTools")) return;
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(HexingMessageTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(HexingPulseTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(HexingScalarTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(HexingSignalTokenAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(HexingSpaceTokenAssetTypeActions.ToSharedRef());
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FHexingCoreEditorModule, HexingCoreEditor)
