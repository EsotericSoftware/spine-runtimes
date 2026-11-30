/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated November 14, 2026. Replaces all prior versions.
 *
 * Copyright (c) 2013-2026, Esoteric Software LLC
 *
 * You may integrate the Spine Runtimes into software or otherwise create
 * derivative works of the Spine Runtimes (collectively, "Products"), provided
 * that:
 *   (a) each user of the Products obtains their own Spine Editor license, unless
 *   you have licensed the Spine Editor and comply with Section 2 of the Spine
 *   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
 *   (b) Products made available to others do not substitute for the Spine Editor
 *   in creating or editing skeletons or animations for the Spine Runtimes; and
 *   (c) redistribution of the Products in any form includes this license and
 *   copyright notice.
 * A user is any person or entity that uses a Product other than to integrate
 * or evaluate the Spine Runtimes.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
 * SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

#include "SpineEditorPlugin.h"
#include "AssetTypeActions_Base.h"
#include "SpineAtlasAsset.h"
#include "SpineSkeletonDataAsset.h"

class FSpineAtlasAssetTypeActions : public FAssetTypeActions_Base {
public:
	UClass *GetSupportedClass() const override {
		return USpineAtlasAsset::StaticClass();
	};
	FText GetName() const override {
		return INVTEXT("Spine atlas asset");
	};
	FColor GetTypeColor() const override {
		return FColor::Red;
	};
	uint32 GetCategories() override {
		return EAssetTypeCategories::Misc;
	};
	bool IsImportedAsset() const override {
		return true;
	};
	void GetResolvedSourceFilePaths(const TArray<UObject *> &TypeAssets, TArray<FString> &OutSourceFilePaths) const override {
		for (UObject *Object : TypeAssets) {
			USpineAtlasAsset *Asset = CastChecked<USpineAtlasAsset>(Object);
			OutSourceFilePaths.Add(Asset->GetAtlasFileName().ToString());
		}
	};
};

class FSpineSkeletonDataAssetTypeActions : public FAssetTypeActions_Base {
public:
	UClass *GetSupportedClass() const override {
		return USpineSkeletonDataAsset::StaticClass();
	};
	FText GetName() const override {
		return INVTEXT("Spine data asset");
	};
	FColor GetTypeColor() const override {
		return FColor::Red;
	};
	uint32 GetCategories() override {
		return EAssetTypeCategories::Misc;
	};
	bool IsImportedAsset() const override {
		return true;
	};
	void GetResolvedSourceFilePaths(const TArray<UObject *> &TypeAssets, TArray<FString> &OutSourceFilePaths) const override {
		for (UObject *Object : TypeAssets) {
			USpineSkeletonDataAsset *Asset = CastChecked<USpineSkeletonDataAsset>(Object);
			OutSourceFilePaths.Add(Asset->GetSkeletonDataFileName().ToString());
		}
	};
};

class FSpineEditorPlugin : public ISpineEditorPlugin {
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
	TSharedPtr<FSpineAtlasAssetTypeActions> SpineAtlasAssetTypeActions;
	TSharedPtr<FSpineSkeletonDataAssetTypeActions> SpineSkeletonDataAssetTypeActions;
};

IMPLEMENT_MODULE(FSpineEditorPlugin, SpineEditorPlugin)

void FSpineEditorPlugin::StartupModule() {
	SpineAtlasAssetTypeActions = MakeShared<FSpineAtlasAssetTypeActions>();
	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(SpineAtlasAssetTypeActions.ToSharedRef());
	SpineSkeletonDataAssetTypeActions = MakeShared<FSpineSkeletonDataAssetTypeActions>();
	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(SpineSkeletonDataAssetTypeActions.ToSharedRef());
}

void FSpineEditorPlugin::ShutdownModule() {
	if (!FModuleManager::Get().IsModuleLoaded("AssetTools")) return;
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(SpineAtlasAssetTypeActions.ToSharedRef());
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(SpineSkeletonDataAssetTypeActions.ToSharedRef());
}
