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

#pragma warning disable 0219

#define SPINE_SKELETONMECANIM

#if UNITY_2017_2_OR_NEWER
#define NEWPLAYMODECALLBACKS
#endif

#if UNITY_2018_3 || UNITY_2019 || UNITY_2018_3_OR_NEWER
#define NEW_PREFAB_SYSTEM
#endif

#if UNITY_2018_3_OR_NEWER
#define NEW_PREFERENCES_SETTINGS_PROVIDER
#endif

#if UNITY_2018_2_OR_NEWER
#define EXPOSES_SPRITE_ATLAS_UTILITIES
#endif

#if !UNITY_2019_4_OR_NEWER
#define PROBLEMATIC_PACKAGE_ASSET_MODIFICATION
#endif

#if UNITY_2019_2_OR_NEWER
#define HAS_PACKAGE_INFO
#endif

#if UNITY_2018_2_OR_NEWER
#define HAS_BATCHMODE_QUERY
#endif

#if UNITY_2018_2_OR_NEWER
#define HAS_CULL_TRANSPARENT_MESH
#endif

#if UNITY_6000_3_OR_NEWER
#define USES_ENTITY_ID
#endif

using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Text;
using UnityEditor;
using UnityEditor.VersionControl;
using UnityEngine;
using CompatibilityProblemInfo = Spine.Unity.SkeletonDataCompatibility.CompatibilityProblemInfo;

namespace Spine.Unity.Editor {
	public class PathAndProblemInfo {
		public string path;
		public CompatibilityProblemInfo compatibilityProblems;
		public string otherProblemDescription;

		public PathAndProblemInfo (string path, CompatibilityProblemInfo compatibilityInfo, string otherProblemDescription) {
			this.path = path;
			this.compatibilityProblems = compatibilityInfo;
			this.otherProblemDescription = otherProblemDescription;
		}
	}

	public static class AssetUtility {

		public const string SkeletonBinaryExtension = ".skel.bytes";
		public const string SkeletonDataSuffix = "_SkeletonData";
		public const string AtlasSuffix = "_Atlas";
		public const string SpriteAtlasSuffix = "_SpriteAtlas";

		/// HACK: This list keeps the asset reference temporarily during importing.
		///
		/// In cases of very large projects/sufficient RAM pressure, when AssetDatabase.SaveAssets is called,
		/// Unity can mistakenly unload assets whose references are only on the stack.
		/// This leads to MissingReferenceException and other errors.
		public static readonly List<ScriptableObject> protectFromStackGarbageCollection = new List<ScriptableObject>();
		public static HashSet<string> assetsImportedInWrongState = new HashSet<string>();
		public static bool isFirstPMAWorkflowMismatch = true;

		// Set when DelayedSwitchToGamma issues a deferred call to switch project settings to gamma space after import.
		static bool pendingSwitchToGamma = false;

		public static ColorSpace ActiveColorSpace {
			get { return pendingSwitchToGamma ? ColorSpace.Gamma : QualitySettings.activeColorSpace; }
		}

		public static void DelayedSwitchToGamma () {
			if (pendingSwitchToGamma) return;
			pendingSwitchToGamma = true;
			// Defer to avoid hanging the editor by changing PlayerSettings.colorSpace inside OnPostprocessAllAssets.
			EditorApplication.delayCall += () => {
				PlayerSettings.colorSpace = ColorSpace.Gamma;
				pendingSwitchToGamma = false;
				Debug.Log("Switched Unity project to Gamma color space to support PMA atlas textures. To change it back go to 'Project Settings - Player - Other Settings - Color Space'.");
			};
		}

		public static void HandleOnPostprocessAllAssets (string[] imported, List<string> texturesWithoutMetaFile) {
			// In case user used "Assets -> Reimport All", during the import process,
			// asset database is not initialized until some point. During that period,
			// all attempts to load any assets using API (i.e. AssetDatabase.LoadAssetAtPath)
			// will return null, and as result, assets won't be loaded even if they actually exists,
			// which may lead to numerous importing errors.
			// This situation also happens if Library folder is deleted from the project, which is a pretty
			// common case, since when using version control systems, the Library folder must be excluded.
			//
			// So to avoid this, in case asset database is not available, we delay loading the assets
			// until next time.
			//
			// Unity *always* reimports some internal assets after the process is done, so this method
			// is always called once again in a state when asset database is available.
			//
			// Checking whether AssetDatabase is initialized is done by attempting to load
			// a known "marker" asset that should always be available. Failing to load this asset
			// means that AssetDatabase is not initialized.
			AssetUtility.assetsImportedInWrongState.UnionWith(imported);
			if (AssetDatabaseAvailabilityDetector.IsAssetDatabaseAvailable()) {
				string[] combinedAssets = AssetUtility.assetsImportedInWrongState.ToArray();
				AssetUtility.assetsImportedInWrongState.Clear();
				AssetUtility.ImportSpineContent(combinedAssets, texturesWithoutMetaFile);
			}
		}

		public static bool AssetCanBeModified (string assetPath) {
#if HAS_PACKAGE_INFO
			UnityEditor.PackageManager.PackageInfo packageInfo = UnityEditor.PackageManager.PackageInfo.FindForAssetPath(assetPath);
			return (packageInfo == null ||
			   packageInfo.source == UnityEditor.PackageManager.PackageSource.Embedded ||
			   packageInfo.source == UnityEditor.PackageManager.PackageSource.Local);
#else
			return assetPath.StartsWith("Assets");
#endif
		}

		#region Match SkeletonData with Atlases
		internal enum AtlasMatchMode {
			RequireAllRegionsPerAtlas,
			RequireAllRegionsAcrossAtlases,
			AllowMissingRegionsAcrossAtlases
		}

		static readonly AttachmentType[] AtlasTypes = { AttachmentType.Region, AttachmentType.Linkedmesh, AttachmentType.Mesh };

		public static List<string> GetRequiredAtlasRegions (string skeletonDataPath) {
			HashSet<string> requiredPaths = new HashSet<string>();

			if (skeletonDataPath.Contains(".skel")) {
				List<string> requiredPathsResult = new List<string>();
				AddRequiredAtlasRegionsFromBinary(skeletonDataPath, requiredPathsResult);
				return requiredPathsResult;
			}

			TextReader reader = null;
			TextAsset spineJson = AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonDataPath);
			Dictionary<string, object> root = null;
			try {
				if (spineJson != null) {
					reader = new StringReader(spineJson.text);
				} else {
					// On a "Reimport All" the order of imports can be wrong, thus LoadAssetAtPath() above could return null.
					// as a workaround, we provide a fallback reader.
					reader = new StreamReader(skeletonDataPath);
				}
				root = Json.Deserialize(reader) as Dictionary<string, object>;
			} finally {
				if (reader != null)
					reader.Dispose();
			}

			if (root == null || !root.ContainsKey("skins"))
				return new List<string>();

			List<object> skinsList = root["skins"] as List<object>;
			if (skinsList == null)
				return new List<string>();

			foreach (Dictionary<string, object> skinMap in skinsList) {
				if (!skinMap.ContainsKey("attachments"))
					continue;
				foreach (var slot in (Dictionary<string, object>)skinMap["attachments"]) {
					foreach (var attachment in ((Dictionary<string, object>)slot.Value)) {
						var data = ((Dictionary<string, object>)attachment.Value);

						// Ignore non-atlas-requiring types.
						if (data.ContainsKey("type")) {
							AttachmentType attachmentType;
							string typeString = (string)data["type"];
							try {
								attachmentType = (AttachmentType)System.Enum.Parse(typeof(AttachmentType), typeString, true);
							} catch (System.ArgumentException e) {
								// For more info, visit: https://esotericsoftware.com/forum/d/6534-spine-editor-and-runtime-version-management
								Debug.LogWarning(string.Format("Unidentified Attachment type: \"{0}\". Skeleton may have been exported from an incompatible Spine version.", typeString), spineJson);
								throw e;
							}

							if (!AtlasTypes.Contains(attachmentType))
								continue;
						}

						if (data.ContainsKey("path"))
							requiredPaths.Add((string)data["path"]);
						else if (data.ContainsKey("name"))
							requiredPaths.Add((string)data["name"]);
						else if (data.ContainsKey("sequence")) {
							Sequence sequence = SkeletonJson.ReadSequence(data["sequence"]);
							if (sequence != null)
								for (int index = 0; index < sequence.Regions.Length; ++index)
									requiredPaths.Add(sequence.GetPath(attachment.Key, index));
							else
								requiredPaths.Add(attachment.Key);
						} else
							requiredPaths.Add(attachment.Key);
					}
				}
			}

			return requiredPaths.ToList();
		}

		internal static void AddRequiredAtlasRegionsFromBinary (string skeletonDataPath, List<string> requiredPaths) {
			SkeletonBinary binary = new SkeletonBinary(new AtlasRequirementLoader(requiredPaths));
			Stream input = null;
			TextAsset data = AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonDataPath);
			try {
				if (data != null) {
					input = new MemoryStream(data.bytes);
				} else {
					// On a "Reimport All" the order of imports can be wrong, thus LoadAssetAtPath() above could return null.
					// as a workaround, we provide a fallback reader.
					input = File.Open(skeletonDataPath, System.IO.FileMode.Open, FileAccess.Read);
				}
				binary.ReadSkeletonData(input);
			} finally {
				if (input != null)
					input.Dispose();
			}
			binary = null;
		}

		internal static List<AtlasAssetBase> GetMatchingAtlases (List<string> requiredPaths, string skeletonName,
			List<AtlasAssetBase> atlasAssets, AtlasMatchMode matchMode = AtlasMatchMode.RequireAllRegionsPerAtlas) {
			atlasAssets.Sort((a, b) => (
					string.CompareOrdinal(b.name, skeletonName)
					- string.CompareOrdinal(a.name, skeletonName)));
			return GetMatchingAtlases(requiredPaths, atlasAssets, matchMode);
		}

		internal static AtlasRegion FindRegionIgnoringNumberSuffix (this Atlas atlas, string regionPath) {
			AtlasRegion region = atlas.FindRegion(regionPath);
			if (region != null)
				return region;
			return atlas.FindRegionWithNumberSuffix(regionPath);
		}

		internal static AtlasRegion FindRegionWithNumberSuffix (this Atlas atlas, string regionPath) {
			int pathLength = regionPath.Length;
			foreach (AtlasRegion region in atlas.Regions) {
				string name = region.name;
				if (name.StartsWith(regionPath)) {
					string suffix = name.Substring(pathLength);
					if (suffix.All(c => c >= '0' && c <= '9'))
						return region;
				}
			}
			return null;
		}

		/// <param name="matchMode">Determines whether each atlas or their combined set must contain all required
		/// regions, or whether an incomplete set of partially matching atlases may be returned.</param>
		internal static List<AtlasAssetBase> GetMatchingAtlases (List<string> requiredPaths,
			List<AtlasAssetBase> atlasAssets, AtlasMatchMode matchMode = AtlasMatchMode.RequireAllRegionsPerAtlas) {
			List<AtlasAssetBase> matchingAtlases = new List<AtlasAssetBase>();
			bool allowPartialMatches = matchMode != AtlasMatchMode.RequireAllRegionsPerAtlas;

			foreach (AtlasAssetBase atlasAsset in atlasAssets) {
				if (atlasAsset == null)
					continue;
				int missingRegionCount = GetMissingRegions(requiredPaths, new AtlasAssetBase[] { atlasAsset }).Count;
				bool containsAllRegions = missingRegionCount == 0;
				bool containsAnyRegion = missingRegionCount < requiredPaths.Count;
				if (containsAllRegions || (allowPartialMatches && containsAnyRegion))
					matchingAtlases.Add(atlasAsset);
			}
			if (matchMode == AtlasMatchMode.RequireAllRegionsAcrossAtlases &&
				GetMissingRegions(requiredPaths, matchingAtlases).Count > 0)
				matchingAtlases.Clear();
			return matchingAtlases;
		}

		static List<AtlasAssetBase> GetPartialAtlasCandidates (string skeletonPath, List<AtlasAssetBase> atlasAssets) {
			string directory = Path.GetDirectoryName(skeletonPath).Replace('\\', '/');
			List<string> skeletonNames = GetSkeletonDataNamesInDirectory(directory);
			if (skeletonNames.Count <= 1)
				return atlasAssets;

			// If there are multiple skeletons in a directory, associate each atlas with the longest matching
			// skeleton name prefix, so e.g. "heroine-skin" is not also assigned to skeleton "hero".
			string skeletonName = GetSkeletonDataName(skeletonPath);
			List<AtlasAssetBase> matchingNameAtlases = new List<AtlasAssetBase>();
			foreach (AtlasAssetBase atlasAsset in atlasAssets) {
				string atlasName = atlasAsset.name;
				if (!atlasName.StartsWith(skeletonName, StringComparison.Ordinal))
					continue;

				bool belongsToLongerSkeletonName = false;
				foreach (string otherSkeletonName in skeletonNames) {
					if (otherSkeletonName.Length > skeletonName.Length &&
						atlasName.StartsWith(otherSkeletonName, StringComparison.Ordinal)) {
						belongsToLongerSkeletonName = true;
						break;
					}
				}
				if (!belongsToLongerSkeletonName)
					matchingNameAtlases.Add(atlasAsset);
			}
			return matchingNameAtlases;
		}

		static List<string> GetSkeletonDataNamesInDirectory (string directory) {
			List<string> skeletonNames = new List<string>();
			DirectoryInfo directoryInfo = new DirectoryInfo(directory);
			foreach (FileInfo file in directoryInfo.GetFiles()) {
				if (!(file.Name.EndsWith(".json", StringComparison.OrdinalIgnoreCase)
					|| file.Name.EndsWith(SkeletonBinaryExtension, StringComparison.OrdinalIgnoreCase))) continue;

				string assetPath = directory + "/" + file.Name;
				TextAsset skeletonData = AssetDatabase.LoadAssetAtPath<TextAsset>(assetPath);
				bool isSpineSkeletonData = skeletonData == null;
				if (skeletonData != null) {
					string problemDescription = null;
					CompatibilityProblemInfo compatibilityProblemInfo;
					isSpineSkeletonData = IsSpineData(skeletonData, out compatibilityProblemInfo, ref problemDescription);
				}
				if (isSpineSkeletonData)
					skeletonNames.Add(GetSkeletonDataName(assetPath));
			}
			return skeletonNames;
		}

		public static string GetSkeletonDataName (string skeletonPath) {
			string fileName = Path.GetFileName(skeletonPath);
			if (fileName.EndsWith(SkeletonBinaryExtension, StringComparison.OrdinalIgnoreCase))
				return fileName.Substring(0, fileName.Length - SkeletonBinaryExtension.Length);
			return Path.GetFileNameWithoutExtension(fileName);
		}

		public class AtlasRequirementLoader : AttachmentLoader {
			List<string> requirementList;

			public AtlasRequirementLoader (List<string> requirementList) {
				this.requirementList = requirementList;
			}

			public RegionAttachment NewRegionAttachment (Skin skin, string placeholder, string name, string path, Sequence sequence) {
				RegionAttachment regionAttachment = new RegionAttachment(name, sequence);
				LoadSequence(path, sequence);
				return regionAttachment;
			}

			public MeshAttachment NewMeshAttachment (Skin skin, string placeholder, string name, string path, Sequence sequence) {
				MeshAttachment meshAttachment = new MeshAttachment(name, sequence);
				LoadSequence(path, sequence);
				return meshAttachment;
			}

			public BoundingBoxAttachment NewBoundingBoxAttachment (Skin skin, string placeholder, string name) {
				return new BoundingBoxAttachment(name);
			}

			public PathAttachment NewPathAttachment (Skin skin, string placeholder, string name) {
				return new PathAttachment(name);
			}

			public PointAttachment NewPointAttachment (Skin skin, string placeholder, string name) {
				return new PointAttachment(name);
			}

			public ClippingAttachment NewClippingAttachment (Skin skin, string placeholder, string name) {
				return new ClippingAttachment(name);
			}

			private void LoadSequence (string basePath, Sequence sequence) {
				TextureRegion[] regions = sequence.Regions;
				for (int i = 0, n = regions.Length; i < n; i++) {
					string path = sequence.GetPath(basePath, i);
					requirementList.Add(path);
				}
			}
		}
		#endregion

		public static void ImportSpineContent (string[] imported, List<string> texturesWithoutMetaFile,
			bool reimport = false) {

			isFirstPMAWorkflowMismatch = true;
			List<string> atlasPaths = new List<string>();
			List<string> imagePaths = new List<string>();
			List<PathAndProblemInfo> skeletonPaths = new List<PathAndProblemInfo>();
			CompatibilityProblemInfo compatibilityProblemInfo = null;

			foreach (string str in imported) {
				string extension = Path.GetExtension(str).ToLower();
				switch (extension) {
				case ".atlas":
					if (SpineEditorUtilities.Preferences.atlasTxtImportWarning) {
						Debug.LogWarningFormat("`{0}` : If this file is a Spine atlas, please change its extension to `.atlas.txt`. This is to allow Unity to recognize it and avoid filename collisions. You can also set this file extension when exporting from the Spine editor.", str);
					}
					break;
				case ".skel":
					if (SpineEditorUtilities.Preferences.atlasTxtImportWarning) {
						Debug.LogWarningFormat("`{0}` : If this file is a Spine skeleton, please change its extension to `" +
							SkeletonBinaryExtension + "`. This is to allow Unity to recognize it and avoid filename collisions. " +
							"You can also set this file extension when exporting from the Spine editor.", str);
					}
					break;
				case ".txt":
					if (str.EndsWith(".atlas.txt", StringComparison.Ordinal))
						atlasPaths.Add(str);
					break;
				case ".png":
				case ".jpg":
					imagePaths.Add(str);
					break;
				case ".json": {
					TextAsset jsonAsset = AssetDatabase.LoadAssetAtPath<TextAsset>(str);
					string problemDescription = null;
					if (jsonAsset != null && IsSpineData(jsonAsset, out compatibilityProblemInfo, ref problemDescription))
						skeletonPaths.Add(new PathAndProblemInfo(str, compatibilityProblemInfo, problemDescription));
					if (problemDescription != null)
						Debug.LogError(problemDescription, jsonAsset);
					break;
				}
				case ".bytes": {
					if (str.EndsWith(SkeletonBinaryExtension, StringComparison.OrdinalIgnoreCase)) {
						TextAsset binaryAsset = AssetDatabase.LoadAssetAtPath<TextAsset>(str);
						string problemDescription = null;
						if (IsSpineData(binaryAsset, out compatibilityProblemInfo, ref problemDescription))
							skeletonPaths.Add(new PathAndProblemInfo(str, compatibilityProblemInfo, problemDescription));
						if (problemDescription != null)
							Debug.LogError(problemDescription, binaryAsset);
					}
					break;
				}
				}
			}
			List<string> dependentAtlasPaths = new List<string>();
			AddDependentAtlasIfImageChanged(dependentAtlasPaths, imagePaths);
			dependentAtlasPaths.RemoveAll(dependentAtlas => atlasPaths.Contains(dependentAtlas));
			atlasPaths.AddRange(dependentAtlasPaths);

			// Import atlases first.
			List<AtlasAssetBase> newAtlases = new List<AtlasAssetBase>();
			foreach (string atlasPath in atlasPaths) {
#if PROBLEMATIC_PACKAGE_ASSET_MODIFICATION
				if (atlasPath.StartsWith("Packages"))
					continue;
#endif
				TextAsset atlasText = AssetDatabase.LoadAssetAtPath<TextAsset>(atlasPath);
				bool isExistingAtlas = dependentAtlasPaths.Contains(atlasPath);
				AtlasAssetBase atlas = IngestSpineAtlas(atlasText, texturesWithoutMetaFile, isExistingAtlas);
				newAtlases.Add(atlas);
			}
			AddDependentSkeletonIfAtlasChanged(skeletonPaths, atlasPaths, newAtlases);

			// Import skeletons and match them with atlases.
			bool abortSkeletonImport = false;
			foreach (PathAndProblemInfo skeletonPathEntry in skeletonPaths) {
				string skeletonPath = skeletonPathEntry.path;
				CompatibilityProblemInfo compatibilityProblems = skeletonPathEntry.compatibilityProblems;
				string otherProblemDescription = skeletonPathEntry.otherProblemDescription;
#if PROBLEMATIC_PACKAGE_ASSET_MODIFICATION
				if (skeletonPath.StartsWith("Packages"))
					continue;
#endif
				if (!reimport && CheckForValidSkeletonData(skeletonPath)) {
					ReloadSkeletonData(skeletonPath, compatibilityProblems);
					continue;
				}

				TextAsset loadedSkeletonAsset = AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonPath);
				if (compatibilityProblems != null) {
					IngestIncompatibleSpineProject(loadedSkeletonAsset, compatibilityProblems);
					continue;
				}
				if (otherProblemDescription != null) {
					continue;
				}

				string dir = Path.GetDirectoryName(skeletonPath).Replace('\\', '/');

				string skeletonName = GetSkeletonDataName(skeletonPath);
				List<string> requiredPaths = GetRequiredAtlasRegions(skeletonPath);

				List<AtlasAssetBase> atlasesForSkeleton = FindAssetsAtPath<AtlasAssetBase>(dir);
				atlasesForSkeleton = atlasesForSkeleton.Union(newAtlases).Where(atlas => atlas != null).ToList();
				List<AtlasAssetBase> atlasesInSameDir = atlasesForSkeleton.Where(atlas => {
					string atlasDirectory = Path.GetDirectoryName(AssetDatabase.GetAssetPath(atlas)).Replace('\\', '/');
					return string.Equals(atlasDirectory, dir, StringComparison.Ordinal);
				}).ToList();

				List<AtlasAssetBase> matchingAtlases = GetMatchingAtlases(requiredPaths, skeletonName, atlasesInSameDir);
				List<AtlasAssetBase> partialMatches = new List<AtlasAssetBase>();
				bool isPartialAtlasSet = false;
				if (matchingAtlases.Count == 0) {
					List<AtlasAssetBase> atlasesInOtherDir = atlasesForSkeleton.Except(atlasesInSameDir).ToList();
					matchingAtlases = GetMatchingAtlases(requiredPaths, skeletonName, atlasesInOtherDir);
					if (matchingAtlases.Count > 0) {
						AtlasAssetBase atlasMatch = matchingAtlases[0];
						Debug.Log(string.Format(
							"Using suitable atlas '{0}' of other imported directory. If this is the " +
							"wrong atlas asset, please assign the correct one at the SkeletonData asset.",
							atlasMatch.name), atlasMatch);
					} else if (atlasesInSameDir.Count > 0) {
						List<AtlasAssetBase> partialAtlasCandidates = GetPartialAtlasCandidates(skeletonPath, atlasesInSameDir);
						partialMatches = GetMatchingAtlases(requiredPaths, skeletonName, partialAtlasCandidates,
							AtlasMatchMode.AllowMissingRegionsAcrossAtlases);
						if (GetMissingRegions(requiredPaths, partialMatches).Count == 0) {
							matchingAtlases = partialMatches;
							isPartialAtlasSet = true;
						} else {
							Debug.LogWarning("Atlas assets found in skeleton directory do not contain all required attachments",
								atlasesInSameDir[0]);
						}
					}
				}

				if (matchingAtlases.Count > 0) {
					if (isPartialAtlasSet)
						IngestSpineProject(loadedSkeletonAsset, matchingAtlases.ToArray());
					else {
						for (int i = matchingAtlases.Count - 1; i >= 0; --i)
							IngestSpineProject(loadedSkeletonAsset, matchingAtlases[i]);
					}
				} else if (requiredPaths.Count == 0) {
					IngestSpineProject(loadedSkeletonAsset, new AtlasAssetBase[] { });
				} else {
					SkeletonImportDialog(skeletonPath, atlasesForSkeleton, requiredPaths, ref abortSkeletonImport,
						partialMatches);
				}

				if (abortSkeletonImport)
					break;
			}

			if (atlasPaths.Count > 0 || imagePaths.Count > 0 || skeletonPaths.Count > 0) {
				SkeletonDataAssetInspector[] skeletonDataInspectors = Resources.FindObjectsOfTypeAll<SkeletonDataAssetInspector>();
				foreach (SkeletonDataAssetInspector inspector in skeletonDataInspectors) {
					inspector.UpdateSkeletonData();
				}
			}

			// Any post processing of images

			// Under some circumstances (e.g. on first import) SkeletonGraphic objects
			// have their skeletonGraphic.skeletonDataAsset reference corrupted
			// by the instance of the ScriptableObject being destroyed but still assigned.
			// Here we restore broken skeletonGraphic.skeletonDataAsset references.
			SkeletonGraphic[] skeletonGraphicObjects = Resources.FindObjectsOfTypeAll(typeof(SkeletonGraphic)) as SkeletonGraphic[];
			foreach (SkeletonGraphic skeletonGraphic in skeletonGraphicObjects) {

				if (skeletonGraphic.skeletonDataAsset == null) {
#if USES_ENTITY_ID
					var skeletonGraphicID = skeletonGraphic.GetEntityId();
#else
					var skeletonGraphicID = skeletonGraphic.GetInstanceID();
#endif
					if (SpineEditorUtilities.DataReloadHandler.savedSkeletonDataAssetAtSKeletonGraphicID.ContainsKey(skeletonGraphicID)) {
						string assetPath = SpineEditorUtilities.DataReloadHandler.savedSkeletonDataAssetAtSKeletonGraphicID[skeletonGraphicID];
						skeletonGraphic.skeletonDataAsset = (SkeletonDataAsset)AssetDatabase.LoadAssetAtPath<SkeletonDataAsset>(assetPath);
					}
				}
			}

			RevertUnchangedOnPerforce(atlasPaths, skeletonPaths, newAtlases);
		}

		static void AddDependentAtlasIfImageChanged (List<string> atlasPaths, List<string> imagePaths) {
			foreach (string imagePath in imagePaths) {
				string atlasPath = Path.ChangeExtension(imagePath, ".atlas.txt");
				if (!File.Exists(atlasPath))
					continue;

				if (!atlasPaths.Contains(atlasPath)) {
					atlasPaths.Add(atlasPath);
				}
			}
		}

		static void AddDependentSkeletonIfAtlasChanged (List<PathAndProblemInfo> skeletonPaths, List<string> atlasPaths,
			List<AtlasAssetBase> changedAtlases) {
			foreach (string atlasPath in atlasPaths) {
				string skeletonPathJson = atlasPath.Replace(".atlas.txt", ".json");
				string skeletonPathBinary = atlasPath.Replace(".atlas.txt", SkeletonBinaryExtension);
				string usedSkeletonPath = File.Exists(skeletonPathJson) ? skeletonPathJson :
										File.Exists(skeletonPathBinary) ? skeletonPathBinary : null;
				AddDependentSkeleton(skeletonPaths, usedSkeletonPath);
			}

			foreach (AtlasAssetBase changedAtlas in changedAtlases) {
				if (changedAtlas == null)
					continue;
				string changedAtlasPath = AssetDatabase.GetAssetPath(changedAtlas);
				if (string.IsNullOrEmpty(changedAtlasPath))
					continue;
				string atlasDirectory = Path.GetDirectoryName(changedAtlasPath).Replace('\\', '/');
				foreach (SkeletonDataAsset skeletonDataAsset in FindAssetsAtPath<SkeletonDataAsset>(atlasDirectory)) {
					if (skeletonDataAsset.atlasAssets == null || !skeletonDataAsset.atlasAssets.Contains(changedAtlas))
						continue;
					AddDependentSkeleton(skeletonPaths, AssetDatabase.GetAssetPath(skeletonDataAsset.skeletonJSON));
				}
			}
		}

		static void AddDependentSkeleton (List<PathAndProblemInfo> skeletonPaths, string skeletonPath) {
			if (string.IsNullOrEmpty(skeletonPath) || skeletonPaths.FindIndex(p => p.path == skeletonPath) >= 0)
				return;

			string problemDescription = null;
			CompatibilityProblemInfo compatibilityProblemInfo = null;
			TextAsset textAsset = AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonPath);
			if (textAsset != null && IsSpineData(textAsset, out compatibilityProblemInfo, ref problemDescription))
				skeletonPaths.Add(new PathAndProblemInfo(skeletonPath, compatibilityProblemInfo, problemDescription));
		}

		/// <summary>Prevents automatic check-out of unchanged, identically re-created assets (e.g. when re-imported)
		/// when using Perforce VCS.</summary>
		static void RevertUnchangedOnPerforce (List<string> atlasPaths, List<PathAndProblemInfo> skeletonPaths, List<AtlasAssetBase> newAtlases) {
			Plugin versionControl = Provider.GetActivePlugin();
			if (versionControl != null && versionControl.name == "Perforce") {
				AssetList assets = new AssetList();

				foreach (string atlasPath in atlasPaths) {
					assets.Add(Provider.GetAssetByPath(atlasPath));
				}
				foreach (PathAndProblemInfo skeletonPathInfo in skeletonPaths) {
					if (skeletonPathInfo.compatibilityProblems == null)
						assets.Add(Provider.GetAssetByPath(skeletonPathInfo.path));
				}
				foreach (AtlasAssetBase atlas in newAtlases) {
					if (atlas != null)
						assets.Add(Provider.GetAssetByPath(AssetDatabase.GetAssetPath(atlas)));
					foreach (Material atlasMaterial in atlas.Materials) {
						if (atlasMaterial != null)
							assets.Add(Provider.GetAssetByPath(AssetDatabase.GetAssetPath(atlasMaterial)));
					}
				}
				Provider.Revert(assets, RevertMode.Unchanged);
			}
		}

		static void ReloadSkeletonData (string skeletonJSONPath, CompatibilityProblemInfo compatibilityProblemInfo) {
			string dir = Path.GetDirectoryName(skeletonJSONPath).Replace('\\', '/');
			TextAsset textAsset = AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonJSONPath);
			DirectoryInfo dirInfo = new DirectoryInfo(dir);
			FileInfo[] files = dirInfo.GetFiles("*.asset");

			foreach (FileInfo f in files) {
				string localPath = dir + "/" + f.Name;
				UnityEngine.Object obj = AssetDatabase.LoadAssetAtPath(localPath, typeof(UnityEngine.Object));
				SkeletonDataAsset skeletonDataAsset = obj as SkeletonDataAsset;
				if (skeletonDataAsset != null) {
					if (skeletonDataAsset.skeletonJSON == textAsset) {
						if (Selection.activeObject == skeletonDataAsset)
							Selection.activeObject = null;

						if (compatibilityProblemInfo != null) {
							SkeletonDataCompatibility.DisplayCompatibilityProblem(compatibilityProblemInfo.DescriptionString(), textAsset);
							return;
						}

						Debug.LogFormat("Changes to '{0}' or atlas detected. Clearing SkeletonDataAsset: {1}", skeletonJSONPath, localPath);
						SpineEditorUtilities.ClearSkeletonDataAsset(skeletonDataAsset);

						string guid = AssetDatabase.AssetPathToGUID(AssetDatabase.GetAssetPath(skeletonDataAsset));
						string lastHash = EditorPrefs.GetString(guid + "_hash");

						// For some weird reason sometimes Unity loses the internal Object pointer,
						// and as a result, all comparisons with null returns true.
						// But the C# wrapper is still alive, so we can "restore" the object
						// by reloading it from its Instance ID.
						AtlasAssetBase[] skeletonDataAtlasAssets = skeletonDataAsset.atlasAssets;
						if (skeletonDataAtlasAssets != null) {
							for (int i = 0; i < skeletonDataAtlasAssets.Length; i++) {
								if (!ReferenceEquals(null, skeletonDataAtlasAssets[i]) &&
									skeletonDataAtlasAssets[i].Equals(null) &&
#if USES_ENTITY_ID
									skeletonDataAtlasAssets[i].GetEntityId().IsValid()
#else
									skeletonDataAtlasAssets[i].GetInstanceID() != 0
#endif
								) {
#if USES_ENTITY_ID
									skeletonDataAtlasAssets[i] = EditorUtility.EntityIdToObject(skeletonDataAtlasAssets[i].GetEntityId()) as AtlasAssetBase;
#else
									skeletonDataAtlasAssets[i] = EditorUtility.InstanceIDToObject(skeletonDataAtlasAssets[i].GetInstanceID()) as AtlasAssetBase;
#endif
								}
							}
						}
						// Must run before GetSkeletonData to disable stale blend-mode state for regionless attachments.
						bool blendModeMaterialsDisabled =
							BlendModeMaterialsUtility.DisableBlendModeMaterialsIfNoAtlasAssets(skeletonDataAsset);
						SkeletonData skeletonData = skeletonDataAsset.GetSkeletonData(true);
						if (skeletonData != null && !blendModeMaterialsDisabled)
							BlendModeMaterialsUtility.UpdateBlendModeMaterials(skeletonDataAsset, ref skeletonData);

						string currentHash = skeletonData != null ? skeletonData.Hash : null;

#if SPINE_SKELETONMECANIM
						if (currentHash == null || lastHash != currentHash)
							SkeletonBaker.UpdateMecanimClips(skeletonDataAsset);
#endif

						// if (currentHash == null || lastHash != currentHash)
						// Do any upkeep on synchronized assets

						if (currentHash != null)
							EditorPrefs.SetString(guid + "_hash", currentHash);
					}
					SpineEditorUtilities.DataReloadHandler.ReloadSceneSkeletonComponents(skeletonDataAsset);
					SpineEditorUtilities.DataReloadHandler.ReloadAnimationReferenceAssets(skeletonDataAsset);
				}
			}
		}

		#region Import Atlases
		static List<T> FindAssetsAtPath<T> (string path) where T : UnityEngine.Object {
			List<T> assets = new List<T>();
			DirectoryInfo dir = new DirectoryInfo(path);
			FileInfo[] assetInfoArr = dir.GetFiles("*.asset");

			int subLen = Application.dataPath.Length - 6;
			foreach (FileInfo f in assetInfoArr) {
				string assetRelativePath = f.FullName.Substring(subLen, f.FullName.Length - subLen).Replace("\\", "/");
				UnityEngine.Object obj = AssetDatabase.LoadAssetAtPath(assetRelativePath, typeof(T));
				if (obj != null)
					assets.Add(obj as T);
			}

			return assets;
		}

		static AtlasAssetBase IngestSpineAtlas (TextAsset atlasText, List<string> texturesWithoutMetaFile,
			bool isExistingAtlas) {

			if (atlasText == null) {
				Debug.LogWarning("Atlas source cannot be null!");
				return null;
			}

			string primaryName = Path.GetFileNameWithoutExtension(atlasText.name).Replace(".atlas", "");
			string assetPath = Path.GetDirectoryName(AssetDatabase.GetAssetPath(atlasText)).Replace('\\', '/');

			string atlasPath = assetPath + "/" + primaryName + AtlasSuffix + ".asset";

			SpineAtlasAsset atlasAsset = (SpineAtlasAsset)AssetDatabase.LoadAssetAtPath(atlasPath, typeof(SpineAtlasAsset));
			bool isNewAtlas = !isExistingAtlas && atlasAsset == null;

			List<Material> vestigialMaterials = new List<Material>();
			if (atlasAsset == null) {
				atlasAsset = SpineAtlasAsset.CreateInstance<SpineAtlasAsset>();
			} else {
				foreach (Material m in atlasAsset.materials)
					vestigialMaterials.Add(m);
			}
			protectFromStackGarbageCollection.Add(atlasAsset);
			atlasAsset.atlasFile = atlasText;

			List<string> pageFiles = new List<string>();
			atlasAsset.Clear(); // force reload
			Atlas atlas = atlasAsset.GetAtlas(onlyMetaData: true);
			if (atlas != null) {
				foreach (AtlasPage page in atlas.Pages)
					pageFiles.Add(page.name);
				bool isUserAtlas = !atlasPath.Contains("Spine Examples");
				if (isUserAtlas)
					IssueAtlasWorkflowWarnings(isNewAtlas, atlas, atlasAsset);
			}
			bool atlasHasCustomMaterials = HasCustomMaterialsAssigned(vestigialMaterials, primaryName, pageFiles);

			List<Material> populatingMaterials = new List<Material>(pageFiles.Count);
			string materialDirectory = GetMaterialDirectory(assetPath, vestigialMaterials);

			for (int i = 0; i < pageFiles.Count; i++) {
				string texturePath = assetPath + "/" + pageFiles[i];
				Texture2D texture = (Texture2D)AssetDatabase.LoadAssetAtPath(texturePath, typeof(Texture2D));
				bool textureIsUninitialized = texturesWithoutMetaFile != null && texturesWithoutMetaFile.Contains(texturePath);
				if (SpineEditorUtilities.Preferences.setTextureImporterSettings && textureIsUninitialized) {
					if (string.IsNullOrEmpty(SpineEditorUtilities.Preferences.textureSettingsReference))
						SetDefaultTextureSettings(texturePath, atlasAsset);
					else
						SetReferenceTextureSettings(texturePath, atlasAsset, SpineEditorUtilities.Preferences.textureSettingsReference);
				}

				string pageName = Path.GetFileNameWithoutExtension(pageFiles[i]);
				string materialFileName = GetPageMaterialName(primaryName, pageName, pageFiles) + ".mat";
				string materialPath = materialDirectory + "/" + materialFileName;
				Material material = (Material)AssetDatabase.LoadAssetAtPath(materialPath, typeof(Material));
				if (material == null) {
					Shader defaultShader = GetDefaultShader();
					material = defaultShader != null ? new Material(defaultShader) : null;
					if (material) {
						ApplyPMAOrStraightAlphaSettings(material, SpineEditorUtilities.Preferences.textureSettingsReference);
						if (texture != null)
							material.mainTexture = texture;
						AssetDatabase.CreateAsset(material, materialPath);
					}
				} else {
					vestigialMaterials.Remove(material);
					if (texture != null)
						material.mainTexture = texture;
					EditorUtility.SetDirty(material);
					// note: don't call AssetDatabase.SaveAssets() since this would trigger OnPostprocessAllAssets() every time unnecessarily.
				}

				if (material != null) {
					populatingMaterials.Add(material);
				}
			}

			if (!atlasHasCustomMaterials) {
				atlasAsset.materials = populatingMaterials.ToArray();
				for (int i = 0; i < vestigialMaterials.Count; i++)
					AssetDatabase.DeleteAsset(AssetDatabase.GetAssetPath(vestigialMaterials[i]));
			}

			if (AssetDatabase.GetAssetPath(atlasAsset) == "")
				AssetDatabase.CreateAsset(atlasAsset, atlasPath);
			else
				atlasAsset.Clear();

			EditorUtility.SetDirty(atlasAsset);
			AssetDatabase.SaveAssets();

			if (pageFiles.Count != atlasAsset.materials.Length) {
				if (atlasHasCustomMaterials)
					Debug.LogWarning(string.Format("{0} :: Found custom materials at atlas asset, but atlas page count " +
						"changed. Please update the Materials list accordingly.", atlasAsset.name), atlasAsset);
				else
					Debug.LogWarning(string.Format("{0} :: Not all atlas pages were imported. If you rename your image " +
						"files, please make sure you also edit the filenames specified in the atlas file.", atlasAsset.name), atlasAsset);
			} else
				Debug.Log(string.Format("{0} :: Imported with {1} material", atlasAsset.name, atlasAsset.materials.Length), atlasAsset);

			// Iterate regions and bake marked.
			atlasAsset.Clear();
			atlas = atlasAsset.GetAtlas(onlyMetaData: false);
			if (atlas != null) {
				FieldInfo field = typeof(Atlas).GetField("regions", BindingFlags.Instance | BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.NonPublic);
				List<AtlasRegion> regions = (List<AtlasRegion>)field.GetValue(atlas);
				string atlasAssetPath = AssetDatabase.GetAssetPath(atlasAsset);
				string atlasAssetDirPath = Path.GetDirectoryName(atlasAssetPath).Replace('\\', '/');
				string bakedDirPath = Path.Combine(atlasAssetDirPath, atlasAsset.name);

				bool hasBakedRegions = false;
				for (int i = 0; i < regions.Count; i++) {
					AtlasRegion region = regions[i];
					string bakedPrefabPath = Path.Combine(bakedDirPath, AssetUtility.GetPathSafeName(region.name) + ".prefab").Replace("\\", "/");
					GameObject prefab = (GameObject)AssetDatabase.LoadAssetAtPath(bakedPrefabPath, typeof(GameObject));
					if (prefab != null) {
						SkeletonBaker.BakeRegion(atlasAsset, region, false);
						hasBakedRegions = true;
					}
				}

				if (hasBakedRegions) {
					AssetDatabase.SaveAssets();
					AssetDatabase.Refresh();
				}
			}

			protectFromStackGarbageCollection.Remove(atlasAsset);
			// note: at Asset Pipeline V2 this LoadAssetAtPath of the just created
			// asset returns null, regardless of refresh calls.
			AtlasAssetBase loadedAtlas = (AtlasAssetBase)AssetDatabase.LoadAssetAtPath(atlasPath, typeof(AtlasAssetBase));
			return loadedAtlas != null ? loadedAtlas : atlasAsset;
		}

		static void IssueAtlasWorkflowWarnings (bool isNewAtlas, Atlas atlas, SpineAtlasAsset atlasAsset) {
			bool isPMA = atlas.Pages.Count > 0 && atlas.Pages[0].pma;
			if (ActiveColorSpace == ColorSpace.Linear && isPMA) {
				bool wasFixed = false;
				if (SpineEditorUtilities.Preferences.ShowWorkflowMismatchDialog)
					wasFixed = ShowWorkflowMismatchDialog(atlasAsset, isLinearPMAMismatch: true, atlasIsPMA: isPMA);
				if (!wasFixed) {
					Debug.LogWarning(string.Format("{0} :: Atlas was exported as PMA but your color space is set to Linear. " +
					"Please\n"
					+ "a) re-export atlas as straight alpha texture with 'premultiply alpha' unchecked.\n"
					+ "b) switch to Gamma color space via\nProject Settings - Player - Other Settings - Color Space.\n",
					atlasAsset.name), atlasAsset);
				}
			} else if (isNewAtlas && SpineEditorUtilities.Preferences.UsesPMAWorkflow != isPMA) {
				bool wasFixed = false;
				if (SpineEditorUtilities.Preferences.ShowWorkflowMismatchDialog && isFirstPMAWorkflowMismatch)
					wasFixed = ShowWorkflowMismatchDialog(atlasAsset, isLinearPMAMismatch: false, atlasIsPMA: isPMA);
				isFirstPMAWorkflowMismatch = wasFixed;
				if (!wasFixed) {
					if (isPMA)
						Debug.LogWarning(string.Format("{0} :: Atlas was exported as PMA but Spine Preferences are set " +
							"to use straight-alpha import presets. Please\n"
						+ "a) re-export atlas as straight-alpha texture with 'premultiply alpha' disabled, or\n"
						+ "b) Select 'Edit - Preferences - Spine - Switch Texture Workflow' - 'PMA'. " +
						"Select `Reimport` on the skeleton directory afterwards.\n",
						atlasAsset.name), atlasAsset);
					else
						Debug.LogWarning(string.Format("{0} :: Atlas was exported as straight-alpha but Spine Preferences are set " +
							"to use PMA import presets. Please\n"
						+ "a) re-export atlas as PMA texture with 'premultiply alpha' enabled, or\n"
						+ "b) Select 'Edit - Preferences - Spine - Switch Texture Workflow' - 'Straight Alpha'. " +
						"Select `Reimport` on the skeleton directory afterwards.\n",
						atlasAsset.name), atlasAsset);
				}
			}
		}

		/// <returns>True if automatic fixing by switching to suitable settings was selected.</returns>
		static bool ShowWorkflowMismatchDialog (SpineAtlasAsset atlasAsset, bool isLinearPMAMismatch, bool atlasIsPMA) {
#if HAS_BATCHMODE_QUERY
			if (Application.isBatchMode) return false;
#endif
			string atlasFileName = atlasAsset.atlasFile.name;
			Selection.activeObject = atlasAsset.atlasFile;
			EditorGUIUtility.PingObject(atlasAsset.atlasFile);
			return WorkflowMismatchDialog.ShowDialog(atlasFileName + ".txt", isLinearPMAMismatch, atlasIsPMA)
				== WorkflowMismatchDialog.DialogResult.Switch;
		}

		static bool HasCustomMaterialsAssigned (List<Material> vestigialMaterials, string primaryName, List<string> pageFiles) {
			if (pageFiles.Count == 0 || vestigialMaterials.Count == 0)
				return false;

			string firstPageName = Path.GetFileNameWithoutExtension(pageFiles[0]);
			string defaultMaterialName = GetPageMaterialName(primaryName, firstPageName, pageFiles);
			return vestigialMaterials[0].name != defaultMaterialName;
		}

		public static Shader GetDefaultShader () {
			Shader shader = Shader.Find(SpineEditorUtilities.Preferences.DefaultShader);
			if (shader == null) shader = Shader.Find("Spine/Skeleton");
			if (shader == null) shader = Shader.Find("Standard");
			return shader;
		}

		public static bool SpriteAtlasSettingsNeedAdjustment (UnityEngine.U2D.SpriteAtlas spriteAtlas) {
#if EXPOSES_SPRITE_ATLAS_UTILITIES
			UnityEditor.U2D.SpriteAtlasPackingSettings packingSettings = UnityEditor.U2D.SpriteAtlasExtensions.GetPackingSettings(spriteAtlas);
			UnityEditor.U2D.SpriteAtlasTextureSettings textureSettings = UnityEditor.U2D.SpriteAtlasExtensions.GetTextureSettings(spriteAtlas);

			bool areSettingsAsDesired =
				packingSettings.enableRotation == true &&
				packingSettings.enableTightPacking == false &&
				textureSettings.readable == true &&
				textureSettings.generateMipMaps == false;
			// note: platformSettings.textureCompression is always providing "Compressed", so we have to skip it.
			return !areSettingsAsDesired;
#else
			return false;
#endif
		}

		public static bool AdjustSpriteAtlasSettings (UnityEngine.U2D.SpriteAtlas spriteAtlas) {
#if EXPOSES_SPRITE_ATLAS_UTILITIES
			UnityEditor.U2D.SpriteAtlasPackingSettings packingSettings = UnityEditor.U2D.SpriteAtlasExtensions.GetPackingSettings(spriteAtlas);
			UnityEditor.U2D.SpriteAtlasTextureSettings textureSettings = UnityEditor.U2D.SpriteAtlasExtensions.GetTextureSettings(spriteAtlas);

			packingSettings.enableRotation = true;
			packingSettings.enableTightPacking = false;
			UnityEditor.U2D.SpriteAtlasExtensions.SetPackingSettings(spriteAtlas, packingSettings);

			textureSettings.readable = true;
			textureSettings.generateMipMaps = false;
			UnityEditor.U2D.SpriteAtlasExtensions.SetTextureSettings(spriteAtlas, textureSettings);

			TextureImporterPlatformSettings platformSettings = new TextureImporterPlatformSettings();
			platformSettings.textureCompression = TextureImporterCompression.Uncompressed;
			platformSettings.crunchedCompression = false;
			UnityEditor.U2D.SpriteAtlasExtensions.SetPlatformSettings(spriteAtlas, platformSettings);

			string atlasPath = AssetDatabase.GetAssetPath(spriteAtlas);
			Debug.Log(string.Format("Adjusted unsuitable SpriteAtlas settings '{0}'", atlasPath), spriteAtlas);
			return false;
#else
			return true;
#endif
		}

		public static bool GeneratePngFromSpriteAtlas (UnityEngine.U2D.SpriteAtlas spriteAtlas, out string texturePath) {
			texturePath = Path.ChangeExtension(AssetDatabase.GetAssetPath(spriteAtlas), ".png");
			if (spriteAtlas == null)
				return false;

			Texture2D tempTexture = SpineSpriteAtlasAsset.AccessPackedTextureEditor(spriteAtlas);
			if (tempTexture == null)
				return false;

			byte[] bytes = null;
			try {
				bytes = tempTexture.EncodeToPNG();
			} catch (System.Exception) {
				// handled below
			}
			if (bytes == null || bytes.Length == 0) {
				Debug.LogError("Could not read Compressed SpriteAtlas. Please enable 'Read/Write Enabled' and ensure 'Compression' is set to 'None' in Inspector.", spriteAtlas);
				return false;
			}
			File.WriteAllBytes(texturePath, bytes);
			AssetDatabase.SaveAssets();
			AssetDatabase.Refresh();
			return File.Exists(texturePath);
		}

		public static AtlasAssetBase IngestSpriteAtlas (UnityEngine.U2D.SpriteAtlas spriteAtlas, List<string> texturesWithoutMetaFile) {
			if (spriteAtlas == null) {
				Debug.LogWarning("SpriteAtlas source cannot be null!");
				return null;
			}

			if (SpriteAtlasSettingsNeedAdjustment(spriteAtlas)) {
				// settings need to be adjusted via the 'Spine SpriteAtlas Import' window if you want to use it as a Spine atlas.
				return null;
			}

			Texture2D texture = null;
			{ // only one page file
				string texturePath;
				GeneratePngFromSpriteAtlas(spriteAtlas, out texturePath);
				texture = AssetDatabase.LoadAssetAtPath<Texture2D>(texturePath);
				if (texture == null && File.Exists(texturePath)) {
					EditorUtility.SetDirty(spriteAtlas);
					return null; // next iteration will load the texture as well.
				}
			}

			string primaryName = spriteAtlas.name;
			string assetPath = Path.GetDirectoryName(AssetDatabase.GetAssetPath(spriteAtlas)).Replace('\\', '/');
			string atlasPath = assetPath + "/" + primaryName + SpriteAtlasSuffix + ".asset";

			SpineSpriteAtlasAsset atlasAsset = AssetDatabase.LoadAssetAtPath<SpineSpriteAtlasAsset>(atlasPath);

			List<Material> vestigialMaterials = new List<Material>();

			if (atlasAsset == null)
				atlasAsset = SpineSpriteAtlasAsset.CreateInstance<SpineSpriteAtlasAsset>();
			else {
				foreach (Material m in atlasAsset.materials)
					vestigialMaterials.Add(m);
			}

			protectFromStackGarbageCollection.Add(atlasAsset);
			atlasAsset.spriteAtlasFile = spriteAtlas;

			int pagesCount = 1;
			List<Material> populatingMaterials = new List<Material>(pagesCount);

			{
				string pageName = "SpriteAtlas";
				string materialPath = assetPath + "/" + primaryName + "_" + pageName + ".mat";
				Material material = AssetDatabase.LoadAssetAtPath<Material>(materialPath);

				if (material == null) {
					Shader defaultShader = GetDefaultShader();
					material = defaultShader != null ? new Material(defaultShader) : null;
					ApplyPMAOrStraightAlphaSettings(material, SpineEditorUtilities.Preferences.textureSettingsReference);
					AssetDatabase.CreateAsset(material, materialPath);
				} else {
					vestigialMaterials.Remove(material);
				}

				if (texture != null)
					material.mainTexture = texture;

				EditorUtility.SetDirty(material);
				// note: don't call AssetDatabase.SaveAssets() since this would trigger OnPostprocessAllAssets() every time unnecessarily.
				populatingMaterials.Add(material);
			}

			atlasAsset.materials = populatingMaterials.ToArray();

			for (int i = 0; i < vestigialMaterials.Count; i++)
				AssetDatabase.DeleteAsset(AssetDatabase.GetAssetPath(vestigialMaterials[i]));

			if (AssetDatabase.GetAssetPath(atlasAsset) == "")
				AssetDatabase.CreateAsset(atlasAsset, atlasPath);
			else
				atlasAsset.Clear();

			atlasAsset.GetAtlas();
			atlasAsset.updateRegionsInPlayMode = true;

			EditorUtility.SetDirty(atlasAsset);
			AssetDatabase.SaveAssets();

			Debug.Log(string.Format("{0} :: Imported with {1} material", atlasAsset.name, atlasAsset.materials.Length), atlasAsset);

			protectFromStackGarbageCollection.Remove(atlasAsset);
			return (AtlasAssetBase)AssetDatabase.LoadAssetAtPath(atlasPath, typeof(AtlasAssetBase));
		}

		static string GetPageMaterialName (string primaryName, string pageName, List<string> pageFiles) {
			// use skeleton_Material.mat instead of skeleton_skeleton.mat if we have just a single atlas page
			if (pageName == primaryName && pageFiles.Count == 1)
				pageName = "Material";
			return primaryName + "_" + pageName;
		}

		static string GetMaterialDirectory (string assetPath, List<Material> previousMaterials) {
			if (previousMaterials.Count > 0 && previousMaterials[0] != null) {
				string materialPath = AssetDatabase.GetAssetPath(previousMaterials[0]);
				string materialDirectory = Path.GetDirectoryName(materialPath).Replace('\\', '/');
				return materialDirectory;
			}
			return assetPath;
		}

		static bool SetDefaultTextureSettings (string texturePath, SpineAtlasAsset atlasAsset) {
			TextureImporter texImporter = (TextureImporter)TextureImporter.GetAtPath(texturePath);
			if (texImporter == null) {
				Debug.LogWarning(string.Format("{0}: Texture asset \"{1}\" not found. Skipping. Please check your atlas file for renamed files.", atlasAsset.name, texturePath), atlasAsset);
				return false;
			}

			texImporter.sRGBTexture = false; // as PMA is the default, prevent any border issues that may arise when enabling mipmaps later.
			texImporter.textureCompression = TextureImporterCompression.Uncompressed;
			texImporter.alphaSource = TextureImporterAlphaSource.FromInput;
			texImporter.mipmapEnabled = false;
			texImporter.alphaIsTransparency = false; // Prevent the texture importer from applying bleed to the transparent parts for PMA.
			texImporter.spriteImportMode = SpriteImportMode.None;
			texImporter.maxTextureSize = 2048;

			EditorUtility.SetDirty(texImporter);
			AssetDatabase.ImportAsset(texturePath);
			AssetDatabase.SaveAssets();
			return true;
		}

#if NEW_PREFERENCES_SETTINGS_PROVIDER
		static bool SetReferenceTextureSettings (string texturePath, SpineAtlasAsset atlasAsset, string referenceAssetPath) {
			UnityEditor.Presets.Preset texturePreset = AssetDatabase.LoadAssetAtPath<UnityEditor.Presets.Preset>(referenceAssetPath);
			bool isTexturePreset = texturePreset != null && texturePreset.GetTargetTypeName() == "TextureImporter";
			if (!isTexturePreset)
				return SetDefaultTextureSettings(texturePath, atlasAsset);

			TextureImporter texImporter = (TextureImporter)TextureImporter.GetAtPath(texturePath);
			if (texImporter == null) {
				Debug.LogWarning(string.Format("{0}: Texture asset \"{1}\" not found. Skipping. Please check your atlas file for renamed files.", atlasAsset.name, texturePath), atlasAsset);
				return false;
			}

			texturePreset.ApplyTo(texImporter);
			AssetDatabase.ImportAsset(texturePath);
			AssetDatabase.SaveAssets();
			return true;
		}
#else
		static bool SetReferenceTextureSettings (string texturePath, SpineAtlasAsset atlasAsset, string referenceAssetPath) {
			TextureImporter reference = TextureImporter.GetAtPath(referenceAssetPath) as TextureImporter;
			if (reference == null)
				return SetDefaultTextureSettings(texturePath, atlasAsset);

			TextureImporter texImporter = (TextureImporter)TextureImporter.GetAtPath(texturePath);
			if (texImporter == null) {
				Debug.LogWarning(string.Format("{0}: Texture asset \"{1}\" not found. Skipping. Please check your atlas file for renamed files.", atlasAsset.name, texturePath), atlasAsset);
				return false;
			}

			texImporter.sRGBTexture = reference.sRGBTexture;
			texImporter.textureCompression = reference.textureCompression;
			texImporter.alphaSource = reference.alphaSource;
			texImporter.mipmapEnabled = reference.mipmapEnabled;
			texImporter.alphaIsTransparency = reference.alphaIsTransparency;
			texImporter.spriteImportMode = reference.spriteImportMode;
			texImporter.maxTextureSize = reference.maxTextureSize;
			texImporter.isReadable = reference.isReadable;
			texImporter.filterMode = reference.filterMode;
			texImporter.mipmapFilter = reference.mipmapFilter;
			texImporter.textureType = reference.textureType;

			EditorUtility.SetDirty(texImporter);
			AssetDatabase.ImportAsset(texturePath);
			AssetDatabase.SaveAssets();
			return true;
		}
#endif

		static void ApplyPMAOrStraightAlphaSettings (Material material, string referenceTextureSettings) {
			bool isUsingPMAWorkflow = string.IsNullOrEmpty(referenceTextureSettings) ||
				(!referenceTextureSettings.ToLower().Contains("straight") && referenceTextureSettings.ToLower().Contains("pma"));

			MaterialChecks.EnablePMATextureAtMaterial(material, isUsingPMAWorkflow);
		}
		#endregion

		#region Import SkeletonData (json or binary)
		internal static string GetSkeletonDataAssetFilePath (TextAsset spineJson) {
			string primaryName = Path.GetFileNameWithoutExtension(spineJson.name);
			string assetPath = Path.GetDirectoryName(AssetDatabase.GetAssetPath(spineJson)).Replace('\\', '/');
			return assetPath + "/" + primaryName + SkeletonDataSuffix + ".asset";
		}

		internal static SkeletonDataAsset IngestIncompatibleSpineProject (TextAsset spineJson,
			CompatibilityProblemInfo compatibilityProblemInfo) {

			if (spineJson == null)
				return null;

			string filePath = GetSkeletonDataAssetFilePath(spineJson);
			SkeletonDataAsset skeletonDataAsset = (SkeletonDataAsset)AssetDatabase.LoadAssetAtPath(filePath, typeof(SkeletonDataAsset));
			if (skeletonDataAsset == null) {
				skeletonDataAsset = SkeletonDataAsset.CreateInstance<SkeletonDataAsset>();
				skeletonDataAsset.skeletonJSON = spineJson;
				AssetDatabase.CreateAsset(skeletonDataAsset, filePath);
			}
			EditorUtility.SetDirty(skeletonDataAsset);

			SkeletonDataCompatibility.DisplayCompatibilityProblem(compatibilityProblemInfo.DescriptionString(), spineJson);
			return skeletonDataAsset;
		}

		internal static SkeletonDataAsset IngestSpineProject (TextAsset spineJson, params AtlasAssetBase[] atlasAssets) {
			string filePath = GetSkeletonDataAssetFilePath(spineJson);

			if (spineJson != null && atlasAssets != null) {
				SkeletonDataAsset skeletonDataAsset = (SkeletonDataAsset)AssetDatabase.LoadAssetAtPath(filePath, typeof(SkeletonDataAsset));
				if (skeletonDataAsset == null) {
					skeletonDataAsset = ScriptableObject.CreateInstance<SkeletonDataAsset>();
					{
						skeletonDataAsset.atlasAssets = atlasAssets;
						skeletonDataAsset.skeletonJSON = spineJson;
						skeletonDataAsset.defaultMix = SpineEditorUtilities.Preferences.defaultMix;
						skeletonDataAsset.scale = SpineEditorUtilities.Preferences.defaultScale;
						skeletonDataAsset.blendModeMaterials.applyAdditiveMaterial = SpineEditorUtilities.Preferences.applyAdditiveMaterial;
					}
					AssetDatabase.CreateAsset(skeletonDataAsset, filePath);
				} else {
					skeletonDataAsset.atlasAssets = atlasAssets;
					SpineEditorUtilities.ClearSkeletonDataAsset(skeletonDataAsset);
				}
				// Must run before GetSkeletonData to disable stale blend-mode state for regionless attachments.
				bool blendModeMaterialsDisabled =
					BlendModeMaterialsUtility.DisableBlendModeMaterialsIfNoAtlasAssets(skeletonDataAsset);
				SkeletonData skeletonData = skeletonDataAsset.GetSkeletonData(true);
				if (skeletonData != null && !blendModeMaterialsDisabled)
					BlendModeMaterialsUtility.UpdateBlendModeMaterials(skeletonDataAsset, ref skeletonData);
				AssetDatabase.SaveAssets();

				return skeletonDataAsset;
			} else {
				EditorUtility.DisplayDialog("Error!", "Must specify both Spine JSON and AtlasAsset array", "OK");
				return null;
			}
		}
		#endregion

		#region Spine Skeleton Data File Validation
		public static bool CheckForValidSkeletonData (string skeletonJSONPath) {
			string dir = Path.GetDirectoryName(skeletonJSONPath).Replace('\\', '/');
			TextAsset textAsset = AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonJSONPath);
			DirectoryInfo dirInfo = new DirectoryInfo(dir);
			FileInfo[] files = dirInfo.GetFiles("*.asset");

			foreach (FileInfo path in files) {
				string localPath = dir + "/" + path.Name;
				UnityEngine.Object obj = AssetDatabase.LoadAssetAtPath(localPath, typeof(UnityEngine.Object));
				SkeletonDataAsset skeletonDataAsset = obj as SkeletonDataAsset;
				if (skeletonDataAsset != null && skeletonDataAsset.skeletonJSON == textAsset)
					return true;
			}
			return false;
		}

		public static bool IsSpineData (TextAsset asset, out CompatibilityProblemInfo compatibilityProblemInfo, ref string problemDescription) {
			bool isSpineSkeletonData;
			SkeletonDataCompatibility.VersionInfo fileVersion = SkeletonDataCompatibility.GetVersionInfo(asset, out isSpineSkeletonData, ref problemDescription);
			compatibilityProblemInfo = SkeletonDataCompatibility.GetCompatibilityProblemInfo(fileVersion);
			return isSpineSkeletonData;
		}
		#endregion

		#region Dialogs
		public static void SkeletonImportDialog (string skeletonPath, List<AtlasAssetBase> localAtlases,
			List<string> requiredPaths, ref bool abortSkeletonImport) {
			SkeletonImportDialog(skeletonPath, localAtlases, requiredPaths, ref abortSkeletonImport, null);
		}

		public static void SkeletonImportDialog (string skeletonPath, List<AtlasAssetBase> localAtlases,
			List<string> requiredPaths, ref bool abortSkeletonImport, List<AtlasAssetBase> initialAtlases) {
			List<AtlasAssetBase> selectedAtlases = initialAtlases != null ?
				new List<AtlasAssetBase>(initialAtlases) : new List<AtlasAssetBase>();
			bool resolved = false;
			while (!resolved) {

				string filename = Path.GetFileNameWithoutExtension(skeletonPath);

				StringBuilder dialogText = new StringBuilder();
				dialogText.AppendLine(string.Format("Could not automatically set the AtlasAsset for \"{0}\".", filename));
				dialogText.AppendLine();
				if (selectedAtlases.Count == 0) {
					dialogText.AppendLine("No matching AtlasAsset was found.");
					if (localAtlases.Count == 0)
						dialogText.AppendLine("Did you forget to set the extension to `.atlas.txt`?");
				} else {
					List<string> missingRegions = GetMissingRegions(requiredPaths, selectedAtlases);
					for (int i = 0; i < selectedAtlases.Count; i++) {
						if (i > 0) dialogText.Append(", ");
						dialogText.AppendFormat("\"{0}\"", selectedAtlases[i].name);
					}
					dialogText.AppendLine(selectedAtlases.Count == 1 ? " has missing regions:" : " have missing regions:");
					AppendMissingAtlasRegions(dialogText, missingRegions);
				}
				dialogText.AppendLine();
				dialogText.AppendLine("(You may resolve this manually later.)");

				string importButtonLabel = selectedAtlases.Count > 0 ?
					"Import with found atlases" : "Import without atlases";
				int result = EditorUtility.DisplayDialogComplex(
					string.Format("AtlasAsset for \"{0}\"", filename),
					dialogText.ToString(),
					"Resolve atlases...", importButtonLabel, "Stop importing"
				);

				switch (result) {
				case -1: { // Select Atlas
					string pathForwardSlash = Path.GetDirectoryName(skeletonPath).Replace('\\', '/');
					AtlasAssetBase selectedAtlas = BrowseAtlasDialog(pathForwardSlash, localAtlases);
					if (selectedAtlas != null && !selectedAtlases.Contains(selectedAtlas))
						selectedAtlases.Add(selectedAtlas);
					if (GetMissingRegions(requiredPaths, selectedAtlases).Count == 0) {
						AssetUtility.IngestSpineProject(AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonPath),
							selectedAtlases.ToArray());
						resolved = true;
					}
					break;
				}
				case 0: { // Resolve AtlasAssets...
					string pathForwardSlash = Path.GetDirectoryName(skeletonPath).Replace('\\', '/');
					List<AtlasAssetBase> atlasList = MultiAtlasDialog(requiredPaths, pathForwardSlash,
						localAtlases, filename, selectedAtlases);
					if (atlasList != null) {
						AssetUtility.IngestSpineProject(AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonPath),
							atlasList.ToArray());
						resolved = true;
					}
					break;
				}
				case 1: // Import with currently found atlases, which may be empty.
					Debug.LogWarning("Imported with missing atlases. Skeleton will not render: " + Path.GetFileName(skeletonPath));
					AssetUtility.IngestSpineProject(AssetDatabase.LoadAssetAtPath<TextAsset>(skeletonPath),
						selectedAtlases.ToArray());
					resolved = true;
					break;
				case 2: // Stop importing all
					abortSkeletonImport = true;
					resolved = true;
					break;
				}
			}
		}

		static List<string> GetMissingRegions (List<string> requiredPaths, IList<AtlasAssetBase> atlasAssets) {
			List<string> missingRegions = new List<string>(requiredPaths);
			foreach (AtlasAssetBase atlasAsset in atlasAssets) {
				if (atlasAsset == null)
					continue;
				Atlas atlas = atlasAsset.GetAtlas();
				if (atlas == null)
					continue;
				for (int i = 0; i < missingRegions.Count; i++) {
					if (atlas.FindRegionIgnoringNumberSuffix(missingRegions[i]) != null) {
						missingRegions.RemoveAt(i);
						i--;
					}
				}
			}
			return missingRegions;
		}

		static void AppendMissingAtlasRegions (StringBuilder dialogText, List<string> missingRegions) {
			const int MaxListLength = 15;
			int missingCount = missingRegions.Count;
			int max = Math.Min(missingRegions.Count, MaxListLength);
			for (int i = 0; i < max; i++)
				dialogText.AppendLine(string.Format("\t {0}", missingRegions[i]));
			if (missingCount > MaxListLength)
				dialogText.AppendLine(string.Format("\t... {0} more...", missingCount - MaxListLength));
		}

		public static List<AtlasAssetBase> MultiAtlasDialog (List<string> requiredPaths, string initialDirectory,
			List<AtlasAssetBase> localAtlases, string filename = "", List<AtlasAssetBase> initialAtlases = null) {

			List<AtlasAssetBase> atlasAssets = initialAtlases != null ? new List<AtlasAssetBase>(initialAtlases) : new List<AtlasAssetBase>();
			bool resolved = false;
			string lastAtlasPath = initialDirectory;
			while (!resolved) {

				// Build dialog box message.
				List<string> missingRegions = GetMissingRegions(requiredPaths, atlasAssets);
				if (missingRegions.Count == 0)
					break;

				StringBuilder dialogText = new StringBuilder();
				{
					dialogText.AppendLine(string.Format("SkeletonDataAsset for \"{0}\"", filename));
					dialogText.AppendLine("has missing regions.");
					dialogText.AppendLine();
					dialogText.AppendLine("Current Atlases:");

					for (int i = 0; i < atlasAssets.Count; i++)
						dialogText.AppendLine("\t" + atlasAssets[i].name);

					dialogText.AppendLine();
					dialogText.AppendLine("Missing Regions:");
					AppendMissingAtlasRegions(dialogText, missingRegions);
				}

				// Show dialog box.
				int result = EditorUtility.DisplayDialogComplex(
					"SkeletonDataAsset has missing Atlas.",
					dialogText.ToString(),
					"Add Atlas...", "Import anyway", "Cancel import"
				);

				switch (result) {
				case 0: // Browse...
					AtlasAssetBase selectedAtlasAsset = BrowseAtlasDialog(lastAtlasPath, localAtlases);
					if (selectedAtlasAsset != null && !atlasAssets.Contains(selectedAtlasAsset))
						atlasAssets.Add(selectedAtlasAsset);
					break;
				case 1: // Import anyway
					resolved = true;
					break;
				case 2: // Cancel
					atlasAssets = null;
					resolved = true;
					break;
				}
			}

			return atlasAssets;
		}

		public static AtlasAssetBase BrowseAtlasDialog (string dirPath, List<AtlasAssetBase> localAtlases) {
			string path = EditorUtility.OpenFilePanel("Select AtlasAsset...", dirPath, "asset");
			if (path == "")
				return null; // Canceled or closed by user.

			int subLen = Application.dataPath.Length - 6;
			string assetRelativePath = path.Substring(subLen, path.Length - subLen).Replace("\\", "/");

			UnityEngine.Object obj = AssetDatabase.LoadAssetAtPath(assetRelativePath, typeof(AtlasAssetBase));
			if (obj == null) {
				// atlas assets that were just created fail to load, search localAtlases
				foreach (AtlasAssetBase localAtlas in localAtlases) {
					string newAtlasPath = AssetDatabase.GetAssetPath(localAtlas);
					if (newAtlasPath == assetRelativePath)
						return localAtlas;
				}
			}

			if (obj == null || !(obj is AtlasAssetBase)) {
				Debug.Log("Chosen asset was not of type AtlasAssetBase");
				return null;
			}
			return (AtlasAssetBase)obj;
		}
		#endregion

		public static string GetPathSafeName (string name) {
			foreach (char c in Path.GetInvalidFileNameChars()) { // Doesn't handle more obscure file name limitations.
				name = name.Replace(c, '_');
			}
			return name;
		}
	}

	public static class EditorInstantiation {
		public delegate Component InstantiateDelegate (SkeletonDataAsset skeletonDataAsset);

		public class SkeletonComponentSpawnType {
			public string menuLabel;
			public InstantiateDelegate instantiateDelegate;
			public bool isUI;
		}

		internal static readonly List<SkeletonComponentSpawnType> additionalSpawnTypes = new List<SkeletonComponentSpawnType>();

		public static void TryInitializeSkeletonRenderer (ISkeletonRenderer skeletonRenderer, Skin skin = null) {
			const string SpineShaderPrefix = "Spine/";
			const string TintBlackShaderQuery = "Tint Black";

			if (skeletonRenderer == null) return;
			SkeletonDataAsset skeletonDataAsset = skeletonRenderer.SkeletonDataAsset;
			if (skeletonDataAsset == null) return;

			bool pmaVertexColors = false;
			bool tintBlack = false;
			foreach (AtlasAssetBase atlasAsset in skeletonDataAsset.atlasAssets) {
				if (!pmaVertexColors) {
					foreach (Material m in atlasAsset.Materials) {
						if (m.shader.name.Contains(SpineShaderPrefix)) {
							pmaVertexColors = true;
							break;
						}
					}
				}

				if (!tintBlack) {
					foreach (Material m in atlasAsset.Materials) {
						if (m.shader.name.Contains(TintBlackShaderQuery)) {
							tintBlack = true;
							break;
						}
					}
				}
			}

			MeshGenerator.Settings meshSettings = skeletonRenderer.MeshSettings;
			meshSettings.pmaVertexColors = pmaVertexColors;
			meshSettings.tintBlack = tintBlack;
			meshSettings.zSpacing = SpineEditorUtilities.Preferences.defaultZSpacing;

			skeletonRenderer.PhysicsPositionInheritanceFactor = SpineEditorUtilities.Preferences.defaultPhysicsPositionInheritance;
			skeletonRenderer.PhysicsRotationInheritanceFactor = SpineEditorUtilities.Preferences.defaultPhysicsRotationInheritance;

			SkeletonData data = skeletonDataAsset.GetSkeletonData(false);
			bool noSkins = data.DefaultSkin == null && (data.Skins == null || data.Skins.Count == 0); // Support attachmentless/skinless SkeletonData.
			skin = skin ?? data.DefaultSkin ?? (noSkins ? null : data.Skins.Items[0]);
			if (skin != null && skin != data.DefaultSkin) {
				skeletonRenderer.InitialSkinName = skin.Name;
			}
		}

		static void TryInitializeSkeletonAnimation (SkeletonAnimation skeletonAnimation,
			SkeletonDataAsset skeletonDataAsset, GameObject gameObject, bool destroyInvalid = true) {

			try {
				skeletonAnimation.Initialize(false);
			} catch (System.Exception e) {
				if (destroyInvalid) {
					Debug.LogWarning("Editor-instantiated SkeletonAnimation threw an Exception. Destroying GameObject to prevent orphaned GameObject.\n" + e.Message, skeletonDataAsset);
					GameObject.DestroyImmediate(gameObject);
				}
				throw e;
			}
			skeletonAnimation.loop = SpineEditorUtilities.Preferences.defaultInstantiateLoop;
			skeletonAnimation.Update(0);
			skeletonAnimation.AnimationState.Apply(skeletonAnimation.skeleton);
			skeletonAnimation.skeleton.UpdateWorldTransform(Physics.Update);
		}

		static void TryInitializeSkeletonMecanim (SkeletonMecanim skeletonMecanim,
			SkeletonDataAsset skeletonDataAsset, GameObject gameObject, bool destroyInvalid = true) {

			if (skeletonDataAsset.controller == null) {
				SkeletonBaker.GenerateMecanimAnimationClips(skeletonDataAsset);
				Debug.Log(string.Format("Mecanim controller was automatically generated and assigned for {0}", skeletonDataAsset.name), skeletonDataAsset);
			}
			gameObject.GetComponent<Animator>().runtimeAnimatorController = skeletonDataAsset.controller;

			try {
				skeletonMecanim.Initialize(false);
			} catch (System.Exception e) {
				if (destroyInvalid) {
					Debug.LogWarning("Editor-instantiated SkeletonAnimation threw an Exception. Destroying GameObject to prevent orphaned GameObject.", skeletonDataAsset);
					GameObject.DestroyImmediate(gameObject);
				}
				throw e;
			}
			skeletonMecanim.UpdateOncePerFrame(0);
			skeletonMecanim.Renderer.LateUpdate();
		}

		public static SkeletonAnimation InstantiateSkeletonAnimation (SkeletonDataAsset skeletonDataAsset, string skinName,
			bool destroyInvalid = true, bool useObjectFactory = true) {

			SkeletonData skeletonData = skeletonDataAsset.GetSkeletonData(true);
			Skin skin = skeletonData != null ? skeletonData.FindSkin(skinName) : null;
			return InstantiateSkeletonAnimation(skeletonDataAsset, skin, destroyInvalid, useObjectFactory);
		}

		static SkeletonData GetSkeletonData (SkeletonDataAsset skeletonDataAsset) {
			SkeletonData data = skeletonDataAsset.GetSkeletonData(true);
			if (data == null) {
				for (int i = 0; i < skeletonDataAsset.atlasAssets.Length; i++) {
					string reloadAtlasPath = AssetDatabase.GetAssetPath(skeletonDataAsset.atlasAssets[i]);
					skeletonDataAsset.atlasAssets[i] = (AtlasAssetBase)AssetDatabase.LoadAssetAtPath(reloadAtlasPath, typeof(AtlasAssetBase));
				}
				data = skeletonDataAsset.GetSkeletonData(false);
			}
			return data;
		}

		public static SkeletonAnimation InstantiateSkeletonAnimation (SkeletonDataAsset skeletonDataAsset, Skin skin = null,
			bool destroyInvalid = true, bool useObjectFactory = true) {

			SkeletonData data = GetSkeletonData(skeletonDataAsset);
			if (data == null) {
				Debug.LogWarning("InstantiateSkeletonAnimation tried to instantiate a skeleton from an invalid SkeletonDataAsset.", skeletonDataAsset);
				return null;
			}

			string spineGameObjectName = string.Format("Spine GameObject ({0})", skeletonDataAsset.name.Replace(AssetUtility.SkeletonDataSuffix, ""));
			GameObject go = EditorInstantiation.NewGameObject(spineGameObjectName, useObjectFactory,
				typeof(MeshFilter), typeof(MeshRenderer), typeof(SkeletonRenderer), typeof(SkeletonAnimation));
			SkeletonRenderer skeletonRenderer = go.GetComponent<SkeletonRenderer>();
			SkeletonAnimation newSkeletonAnimation = go.GetComponent<SkeletonAnimation>();
			skeletonRenderer.skeletonDataAsset = skeletonDataAsset;
			TryInitializeSkeletonRenderer(skeletonRenderer, skin);
			TryInitializeSkeletonAnimation(newSkeletonAnimation, skeletonDataAsset, go, destroyInvalid);
			return newSkeletonAnimation;
		}

		/// <summary>Handles creating a new GameObject in the Unity Editor. This uses the new ObjectFactory API where applicable.</summary>
		public static GameObject NewGameObject (string name, bool useObjectFactory) {
#if NEW_PREFAB_SYSTEM
			if (useObjectFactory)
				return ObjectFactory.CreateGameObject(name);
#endif
			return new GameObject(name);
		}

		/// <summary>Handles creating a new GameObject in the Unity Editor. This uses the new ObjectFactory API where applicable.</summary>
		public static GameObject NewGameObject (string name, bool useObjectFactory, params System.Type[] components) {
#if NEW_PREFAB_SYSTEM
			if (useObjectFactory)
				return ObjectFactory.CreateGameObject(name, components);
#endif
			return new GameObject(name, components);
		}

		/// <summary>Handles adding a Component to a GameObject in the Unity Editor.
		/// This uses the new ObjectFactory API where applicable.</summary>
		public static Component AddComponent (GameObject gameObject, bool useObjectFactory, System.Type type) {
#if NEW_PREFAB_SYSTEM
			if (useObjectFactory)
				return ObjectFactory.AddComponent(gameObject, type);
#endif
			return gameObject.AddComponent(type);
		}

		#region SkeletonMecanim
#if SPINE_SKELETONMECANIM
		public static SkeletonMecanim InstantiateSkeletonMecanim (SkeletonDataAsset skeletonDataAsset, string skinName) {
			return InstantiateSkeletonMecanim(skeletonDataAsset, skeletonDataAsset.GetSkeletonData(true).FindSkin(skinName));
		}

		public static SkeletonMecanim InstantiateSkeletonMecanim (SkeletonDataAsset skeletonDataAsset, Skin skin = null,
			bool destroyInvalid = true, bool useObjectFactory = true) {

			SkeletonData data = GetSkeletonData(skeletonDataAsset);
			if (data == null) {
				Debug.LogWarning("InstantiateSkeletonMecanim tried to instantiate a skeleton from an invalid SkeletonDataAsset.", skeletonDataAsset);
				return null;
			}

			string spineGameObjectName = string.Format("Spine Mecanim GameObject ({0})", skeletonDataAsset.name.Replace(AssetUtility.SkeletonDataSuffix, ""));
			GameObject go = EditorInstantiation.NewGameObject(spineGameObjectName, useObjectFactory,
				typeof(MeshFilter), typeof(MeshRenderer), typeof(Animator), typeof(SkeletonRenderer), typeof(SkeletonMecanim));

			SkeletonRenderer skeletonRenderer = go.GetComponent<SkeletonRenderer>();
			SkeletonMecanim newSkeletonMecanim = go.GetComponent<SkeletonMecanim>();
			skeletonRenderer.skeletonDataAsset = skeletonDataAsset;
			TryInitializeSkeletonRenderer(skeletonRenderer, skin);
			TryInitializeSkeletonMecanim(newSkeletonMecanim, skeletonDataAsset, go, destroyInvalid);
			return newSkeletonMecanim;
		}

		public static SkeletonMecanim InstantiateSkeletonMecanimGraphic (SkeletonDataAsset skeletonDataAsset, string skinName) {
			return InstantiateSkeletonMecanimGraphic(skeletonDataAsset, skeletonDataAsset.GetSkeletonData(true).FindSkin(skinName));
		}

		public static SkeletonMecanim InstantiateSkeletonMecanimGraphic (SkeletonDataAsset skeletonDataAsset, Skin skin = null,
			bool destroyInvalid = true, bool useObjectFactory = true) {

			string spineGameObjectName = string.Format("SkeletonGraphic ({0})", skeletonDataAsset.name.Replace("_SkeletonData", ""));
			GameObject go = NewSkeletonGraphicGameObject(spineGameObjectName, typeof(SkeletonMecanim));
			SkeletonGraphic skeletonGraphic = go.GetComponent<SkeletonGraphic>();
			SkeletonMecanim newSkeletonMecanim = go.GetComponent<SkeletonMecanim>();
			skeletonGraphic.skeletonDataAsset = skeletonDataAsset;

			SkeletonData data = GetSkeletonData(skeletonDataAsset);
			if (data == null) {
				Debug.LogWarning("InstantiateSkeletonMecanimGraphic tried to instantiate a skeleton from an invalid SkeletonDataAsset.", skeletonDataAsset);
				return null;
			}

			TryInitializeSkeletonRenderer(skeletonGraphic, skin);
			TryInitializeSkeletonMecanim(newSkeletonMecanim, skeletonDataAsset, go, destroyInvalid);
			return newSkeletonMecanim;
		}
#endif
		#endregion SkeletonMecanim

		#region SkeletonGraphic
		public static Component SpawnSkeletonGraphicFromDrop (SkeletonDataAsset data) {
			return InstantiateSkeletonGraphic(data);
		}

		public static SkeletonGraphic InstantiateSkeletonGraphic (SkeletonDataAsset skeletonDataAsset, string skinName) {
			return InstantiateSkeletonGraphic(skeletonDataAsset, skeletonDataAsset.GetSkeletonData(true).FindSkin(skinName));
		}

		public static SkeletonGraphic InstantiateSkeletonGraphic (SkeletonDataAsset skeletonDataAsset, Skin skin = null) {
			string spineGameObjectName = string.Format("SkeletonGraphic ({0})", skeletonDataAsset.name.Replace("_SkeletonData", ""));
			GameObject go = NewSkeletonGraphicGameObject(spineGameObjectName, typeof(SkeletonAnimation));
			SkeletonGraphic graphic = go.GetComponent<SkeletonGraphic>();
			SkeletonAnimation animation = go.GetComponent<SkeletonAnimation>();
			graphic.skeletonDataAsset = skeletonDataAsset;

			SkeletonData data = GetSkeletonData(skeletonDataAsset);
			if (data == null) {
				Debug.LogWarning("InstantiateSkeletonGraphic tried to instantiate a skeleton from an invalid SkeletonDataAsset.", skeletonDataAsset);
				return null;
			}

			TryInitializeSkeletonRenderer(graphic, skin);
			TryInitializeSkeletonAnimation(animation, skeletonDataAsset, go, true);

			return graphic;
		}

		public static GameObject NewSkeletonGraphicGameObject (string gameObjectName, System.Type animationComponentType) {
			GameObject go = EditorInstantiation.NewGameObject(gameObjectName, true, typeof(RectTransform),
				typeof(CanvasRenderer), typeof(SkeletonGraphic));
			if (go.GetComponent(animationComponentType) == null)
				EditorInstantiation.AddComponent(go, true, animationComponentType);

			SkeletonGraphic graphic = go.GetComponent<SkeletonGraphic>();
			graphic.material = SkeletonGraphicUtility.DefaultSkeletonGraphicMaterial;
			graphic.additiveMaterial = SkeletonGraphicUtility.DefaultSkeletonGraphicAdditiveMaterial;
			graphic.multiplyMaterial = SkeletonGraphicUtility.DefaultSkeletonGraphicMultiplyMaterial;
			graphic.screenMaterial = SkeletonGraphicUtility.DefaultSkeletonGraphicScreenMaterial;

#if HAS_CULL_TRANSPARENT_MESH
			CanvasRenderer canvasRenderer = go.GetComponent<CanvasRenderer>();
			canvasRenderer.cullTransparentMesh = false;
#endif
			return go;
		}
		#endregion SkeletonGraphic
	}
}
