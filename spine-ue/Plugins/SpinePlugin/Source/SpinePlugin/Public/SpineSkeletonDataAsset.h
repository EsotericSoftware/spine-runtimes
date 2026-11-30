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

#pragma once

// clang-format off
#include "spine/spine.h"
#include "SpineSkeletonDataAsset.generated.h"
// clang-format on

USTRUCT(BlueprintType, Category = "Spine")
struct SPINEPLUGIN_API FSpineAnimationStateMixData {
	GENERATED_BODY();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString From;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString To;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Mix = 0;
};

UCLASS(BlueprintType, ClassGroup = (Spine))
class SPINEPLUGIN_API USpineSkeletonDataAsset : public UObject {
	GENERATED_BODY()

public:
	spine::SkeletonData *GetSkeletonData(spine::Atlas *Atlas);

	spine::AnimationStateData *GetAnimationStateData(spine::Atlas *atlas);
	void SetMix(const FString &from, const FString &to, float mix);
	float GetMix(const FString &from, const FString &to);

	FName GetSkeletonDataFileName() const;
	void SetRawData(TArray<uint8> &Data);

	virtual void BeginDestroy() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DefaultMix = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FSpineAnimationStateMixData> MixData;

	UPROPERTY(VisibleAnywhere)
	TArray<FString> Bones;

	UPROPERTY(VisibleAnywhere)
	TArray<FString> Slots;

	UPROPERTY(VisibleAnywhere)
	TArray<FString> Skins;

	UPROPERTY(VisibleAnywhere)
	TArray<FString> Animations;

	UPROPERTY(VisibleAnywhere)
	TArray<FString> Events;

protected:
	UPROPERTY()
	TArray<uint8> rawData;

	UPROPERTY()
	FName skeletonDataFileName;

	// These are created at runtime
	struct NativeSkeletonData {
		spine::SkeletonData *skeletonData;
		spine::AnimationStateData *animationStateData;
	};

	TMap<spine::Atlas *, NativeSkeletonData> atlasToNativeData;

	void ClearNativeData();

	void SetMixes(spine::AnimationStateData *animationStateData);

#if WITH_EDITORONLY_DATA
public:
	void SetSkeletonDataFileName(const FName &skeletonDataFileName);
	void UpdateSkeletonDataFileName(const FName &skeletonDataFileName);
	bool SetRawDataFromImport(const TArray<uint8> &Data, FString &Error);

protected:
	UPROPERTY(VisibleAnywhere, Instanced, Category = ImportSettings)
	class UAssetImportData *importData = nullptr;

	virtual void PostInitProperties() override;
#if ((ENGINE_MAJOR_VERSION >= 5) && (ENGINE_MINOR_VERSION >= 4))
	virtual void GetAssetRegistryTags(FAssetRegistryTagsContext Context) const override;
#else
	virtual void GetAssetRegistryTags(TArray<FAssetRegistryTag> &OutTags) const override;
#endif

	virtual void Serialize(FArchive &Ar) override;

	bool LoadInfo(const TArray<uint8> &Data, TArray<FString> &OutBones, TArray<FString> &OutSlots, TArray<FString> &OutSkins,
				  TArray<FString> &OutAnimations, TArray<FString> &OutEvents, FString &Error) const;
#endif
};
