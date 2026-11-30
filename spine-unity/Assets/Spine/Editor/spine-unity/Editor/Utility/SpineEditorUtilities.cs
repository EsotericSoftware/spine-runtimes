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
#pragma warning disable 0618 // for 3.7 branch only. Avoids "PreferenceItem' is obsolete: '[PreferenceItem] is deprecated. Use [SettingsProvider] instead."

// Original contribution by: Mitch Thompson

#define SPINE_SKELETONMECANIM

#if UNITY_2017_2_OR_NEWER
#define NEWPLAYMODECALLBACKS
#endif

#if UNITY_2018 || UNITY_2019 || UNITY_2018_3_OR_NEWER
#define NEWHIERARCHYWINDOWCALLBACKS
#endif

#if UNITY_2018_3_OR_NEWER
#define NEW_PREFERENCES_SETTINGS_PROVIDER
#endif

#if UNITY_2017_1_OR_NEWER
#define BUILT_IN_SPRITE_MASK_COMPONENT
#endif

#if UNITY_2020_2_OR_NEWER
#define HAS_ON_POSTPROCESS_PREFAB
#endif

#if UNITY_2020_2_OR_NEWER
#define HAS_OBJECT_CHANGE_EVENTS
#endif

#if UNITY_2020_1_OR_NEWER
#define HAS_EDIT_PREFAB_CONTENTS_SCOPE
#endif

#if !SPINE_AUTO_UPGRADE_COMPONENTS_OFF
#define AUTO_UPGRADE_TO_43_COMPONENTS
#endif

#if UNITY_6000_4_OR_NEWER
#define HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
#endif

using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Text;
using UnityEditor;
using UnityEditor.SceneManagement;
using UnityEngine;

namespace Spine.Unity.Editor {
	using EventType = UnityEngine.EventType;
#if HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
	using EntityIdType = EntityId;
#else
	using EntityIdType = System.Int32;
#endif

	// Analysis disable once ConvertToStaticType
	[InitializeOnLoad]
	public partial class SpineEditorUtilities : AssetPostprocessor {
		public const string ReferenceAssetsFolderName = "ReferenceAssets";
		public const string AnimationReferenceContainerSuffix = "_AnimationReferences";
		public static string editorPath = "";
		public static string editorGUIPath = "";
		public static bool initialized;
		private static List<string> texturesWithoutMetaFile = new List<string>();

		public static void OnTextureImportedFirstTime (string texturePath) {
			texturesWithoutMetaFile.Add(texturePath);
		}

		// Auto-import entry point for textures
		void OnPreprocessTexture () {
#if UNITY_2018_1_OR_NEWER
			bool customTextureSettingsExist = !assetImporter.importSettingsMissing;
#else
			bool customTextureSettingsExist = System.IO.File.Exists(assetImporter.assetPath + ".meta");
#endif
			if (!customTextureSettingsExist) {
				texturesWithoutMetaFile.Add(assetImporter.assetPath);
			}
		}

		// Auto-import post process entry point for all assets
		static void OnPostprocessAllAssets (string[] imported, string[] deleted, string[] moved, string[] movedFromAssetPaths) {
			if (imported.Length == 0)
				return;

			// we copy the list here to prevent nested calls to OnPostprocessAllAssets() triggering a Clear() of the list
			// in the middle of execution.
			List<string> texturesWithoutMetaFileCopy = new List<string>(texturesWithoutMetaFile);
			AssetUtility.HandleOnPostprocessAllAssets(imported, texturesWithoutMetaFileCopy);
			texturesWithoutMetaFile.Clear();
		}

#if HAS_ON_POSTPROCESS_PREFAB
		// Post process prefabs for setting the MeshFilter to not cause constant Prefab override changes.
		void OnPostprocessPrefab (GameObject g) {
			if (SpineBuildProcessor.isBuilding)
				return;

			SetupSpinePrefabMesh(g, context);
		}

		public static bool SetupSpinePrefabMesh (GameObject g, UnityEditor.AssetImporters.AssetImportContext context) {
			Dictionary<string, int> nameUsageCount = new Dictionary<string, int>();
			bool wasModified = false;
			SkeletonRenderer[] skeletonRenderers = g.GetComponentsInChildren<SkeletonRenderer>(true);
			foreach (SkeletonRenderer renderer in skeletonRenderers) {
				wasModified = true;
				MeshFilter meshFilter = renderer.GetComponent<MeshFilter>();
				if (meshFilter == null)
					meshFilter = renderer.gameObject.AddComponent<MeshFilter>();

				renderer.EditorUpdateMeshFilterHideFlags();
				renderer.Initialize(true, true);
				renderer.UpdateMesh();
				Mesh mesh = meshFilter.sharedMesh;
				if (mesh == null) continue;

				string meshName = string.Format("Skeleton Prefab Mesh [{0}]", renderer.name);
				if (nameUsageCount.ContainsKey(meshName)) {
					nameUsageCount[meshName]++;
					meshName = string.Format("Skeleton Prefab Mesh [{0} ({1})]", renderer.name, nameUsageCount[meshName]);
				} else {
					nameUsageCount.Add(meshName, 0);
				}
				mesh.name = meshName;
				mesh.hideFlags = HideFlags.None;
				if (context != null)
					context.AddObjectToAsset(meshFilter.sharedMesh.name, meshFilter.sharedMesh);
			}
			return wasModified;
		}

		public static bool CleanupSpinePrefabMesh (GameObject g) {
			bool wasModified = false;
			SkeletonRenderer[] skeletonRenderers = g.GetComponentsInChildren<SkeletonRenderer>(true);
			foreach (SkeletonRenderer renderer in skeletonRenderers) {
				MeshFilter meshFilter = renderer.GetComponent<MeshFilter>();
				if (meshFilter != null) {
					if (meshFilter.sharedMesh) {
						wasModified = true;
						meshFilter.sharedMesh = null;
						meshFilter.hideFlags = HideFlags.None;
					}
				}
			}
			return wasModified;
		}
#endif

		#region Initialization
		static SpineEditorUtilities () {
			EditorApplication.delayCall += Initialize; // delayed so that AssetDatabase is ready.
		}

		static void Initialize () {
			// Note: Preferences need to be loaded when changing play mode
			// to initialize handle scale correctly.
#if !NEW_PREFERENCES_SETTINGS_PROVIDER
			Preferences.Load();
#else
			SpinePreferences.Load();
#endif

			if (EditorApplication.isPlayingOrWillChangePlaymode) return;

			string[] assets;
			string assetPath;
			assets = AssetDatabase.FindAssets("t:texture icon-subMeshRenderer", null);
			if (assets.Length > 0) {
				assetPath = AssetDatabase.GUIDToAssetPath(assets[0]);
				editorGUIPath = Path.GetDirectoryName(assetPath).Replace('\\', '/');
			}
			assets = AssetDatabase.FindAssets("t:script SpineEditorUtilities", null);
			if (assets.Length > 0) {
				assetPath = AssetDatabase.GUIDToAssetPath(assets[0]);
				editorPath = Path.GetDirectoryName(assetPath).Replace('\\', '/');
				if (string.IsNullOrEmpty(editorGUIPath))
					editorGUIPath = editorPath.Replace("/Utility", "/GUI");
			}
			if (string.IsNullOrEmpty(editorGUIPath))
				return;
			Icons.Initialize();

			// Drag and Drop
#if UNITY_2019_1_OR_NEWER
			SceneView.duringSceneGui -= DragAndDropInstantiation.SceneViewDragAndDrop;
			SceneView.duringSceneGui += DragAndDropInstantiation.SceneViewDragAndDrop;
#else
			SceneView.onSceneGUIDelegate -= DragAndDropInstantiation.SceneViewDragAndDrop;
			SceneView.onSceneGUIDelegate += DragAndDropInstantiation.SceneViewDragAndDrop;
#endif

#if HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
			DragAndDrop.RemoveDropHandlerV2(HierarchyHandler.HandleDragAndDrop);
			DragAndDrop.AddDropHandlerV2(HierarchyHandler.HandleDragAndDrop);
#elif UNITY_2021_2_OR_NEWER
			DragAndDrop.RemoveDropHandler(HierarchyHandler.HandleDragAndDrop);
			DragAndDrop.AddDropHandler(HierarchyHandler.HandleDragAndDrop);
#else
			EditorApplication.hierarchyWindowItemOnGUI -= HierarchyHandler.HandleDragAndDrop;
			EditorApplication.hierarchyWindowItemOnGUI += HierarchyHandler.HandleDragAndDrop;
#endif
			// Hierarchy Icons
#if NEWPLAYMODECALLBACKS
			EditorApplication.playModeStateChanged -= HierarchyHandler.IconsOnPlaymodeStateChanged;
			EditorApplication.playModeStateChanged += HierarchyHandler.IconsOnPlaymodeStateChanged;
			HierarchyHandler.IconsOnPlaymodeStateChanged(PlayModeStateChange.EnteredEditMode);
#else
			EditorApplication.playmodeStateChanged -= HierarchyHandler.IconsOnPlaymodeStateChanged;
			EditorApplication.playmodeStateChanged += HierarchyHandler.IconsOnPlaymodeStateChanged;
			HierarchyHandler.IconsOnPlaymodeStateChanged();
#endif

			// Data Refresh Edit Mode.
			// This prevents deserialized SkeletonData from persisting from play mode to edit mode.
#if NEWPLAYMODECALLBACKS
			EditorApplication.playModeStateChanged -= DataReloadHandler.OnPlaymodeStateChanged;
			EditorApplication.playModeStateChanged += DataReloadHandler.OnPlaymodeStateChanged;
			DataReloadHandler.OnPlaymodeStateChanged(PlayModeStateChange.EnteredEditMode);
#else
			EditorApplication.playmodeStateChanged -= DataReloadHandler.OnPlaymodeStateChanged;
			EditorApplication.playmodeStateChanged += DataReloadHandler.OnPlaymodeStateChanged;
			DataReloadHandler.OnPlaymodeStateChanged();
#endif
#if HAS_OBJECT_CHANGE_EVENTS
			// Only supported on 2020.2 and newer. Best solution as it's independent of whether the Inspector
			// is closed or inspecting something else while undo / redo is performed and
			// ObjectChangeEvents.changesPublished in OnUndoRedoPerformed runs on the main thread.
			Undo.undoRedoPerformed -= DataReloadHandler.OnUndoRedoPerformed;
			Undo.undoRedoPerformed += DataReloadHandler.OnUndoRedoPerformed;
#endif
			EditorBridge.OnRequestMarkDirty += OnRequestMarkDirty;

			if (SpineEditorUtilities.Preferences.textureImporterWarning) {
				IssueWarningsForUnrecommendedTextureSettings();
			}

#if BUILT_IN_SPRITE_MASK_COMPONENT && AUTO_UPGRADE_TO_43_COMPONENTS
			SpineMaskUtilities.EditorGatherAtlasAssetsMaskMaterials();
#endif
			if (SpineEditorUtilities.Preferences.ShowSplitComponentChangeWarning) {
				ComponentUpgradeWarningDialog.ShowDialog();
			}

			initialized = true;
		}

		public static void ConfirmInitialization () {
			if (!initialized)
				Initialize();
		}

		public static void IssueWarningsForUnrecommendedTextureSettings () {

			string[] atlasDescriptionGUIDs = AssetDatabase.FindAssets("t:textasset .atlas"); // Note: finds ".atlas.txt" but also ".atlas 1.txt" files.
			for (int i = 0; i < atlasDescriptionGUIDs.Length; ++i) {
				string atlasDescriptionPath = AssetDatabase.GUIDToAssetPath(atlasDescriptionGUIDs[i]);
				if (!atlasDescriptionPath.EndsWith(".atlas.txt"))
					continue;

				string texturePath = atlasDescriptionPath.Replace(".atlas.txt", ".png");

				bool textureExists = IssueWarningsForUnrecommendedTextureSettings(texturePath);
				if (!textureExists) {
					texturePath = texturePath.Replace(".png", ".jpg");
					textureExists = IssueWarningsForUnrecommendedTextureSettings(texturePath);
				}
				if (!textureExists) {
					continue;
				}
			}
		}

		public static void ReloadSkeletonDataAssetAndComponent (ISkeletonRenderer component) {
			if (component == null) return;
			ReloadSkeletonDataAsset(component.SkeletonDataAsset);
			ReinitializeComponent(component);
		}

		public static void ClearSkeletonDataAsset (SkeletonDataAsset skeletonDataAsset) {
			skeletonDataAsset.Clear();
			DataReloadHandler.ClearAnimationReferenceAssets(skeletonDataAsset);
			DataReloadHandler.ClearEventDataReferenceAssets(skeletonDataAsset);
		}

		public static void ReloadSkeletonDataAsset (SkeletonDataAsset skeletonDataAsset, bool clearAtlasAssets = true) {
			if (skeletonDataAsset == null)
				return;

			if (clearAtlasAssets) {
				foreach (AtlasAssetBase aa in skeletonDataAsset.atlasAssets) {
					if (aa != null) aa.Clear();
				}
			}
			ClearSkeletonDataAsset(skeletonDataAsset);
			skeletonDataAsset.GetSkeletonData(true);
			DataReloadHandler.ReloadAnimationReferenceAssets(skeletonDataAsset);
		}

		public static void ReinitializeComponent (ISkeletonRenderer component) {
			if (component == null) return;
			if (!SkeletonDataAssetIsValid(component.SkeletonDataAsset)) return;

			component.Initialize(true);

			if (component.Animation != null) {
				// Any set animation needs to be applied as well since it might set attachments,
				// having an effect on generated SpriteMaskMaterials below.
				// After Initialize above, GatherAnimatorState needs to be called manually as ApplyAnimation
				// below skips MainThreadBeforeUpdateInternal of a regular update.
				SkeletonMecanim skeletonMecanim = component.Animation as SkeletonMecanim;
				if (skeletonMecanim != null && skeletonMecanim.IsValid)
					skeletonMecanim.Translator.GatherAnimatorState();
				component.Animation.ApplyAnimation();
				component.LateUpdate();
			}

#if BUILT_IN_SPRITE_MASK_COMPONENT
			SkeletonRenderer skeletonRenderer = component as SkeletonRenderer;
			if (skeletonRenderer != null)
				SpineMaskUtilities.EditorSetupSpriteMaskMaterials(skeletonRenderer);
#endif
			component.LateUpdate();
		}

		public static void ReinitializeComponent (ISkeletonAnimation component) {
			if (component == null || component.Renderer == null) return;
			if (!SkeletonDataAssetIsValid(component.Renderer.SkeletonDataAsset)) return;

			component.Initialize(true);
			component.UpdateOncePerFrame(0);
			component.Renderer.LateUpdate();
		}

		public static void ReinitializeComponent (SkeletonGraphic component) {
			if (component == null) return;
			if (!SkeletonDataAssetIsValid(component.SkeletonDataAsset)) return;
			component.Initialize(true);
			component.LateUpdate();
		}

		public static bool SkeletonDataAssetIsValid (SkeletonDataAsset asset) {
			return asset != null && asset.GetSkeletonData(quiet: true) != null;
		}

#if AUTO_UPGRADE_TO_43_COMPONENTS
		public static void UpgradeAllScenesAndPrefabsTo43 () {
			if (!EditorSceneManager.SaveCurrentModifiedScenesIfUserWantsTo())
				return;

			SceneSetup[] previousSceneSetup = EditorSceneManager.GetSceneManagerSetup();
			string message;
			try {
				message = UpgradeAllScenesAndPrefabsTo43Internal();
			} finally {
				try {
					EditorSceneManager.RestoreSceneManagerSetup(previousSceneSetup);
				} finally {
					EditorUtility.ClearProgressBar();
				}
			}

			EditorUtility.DisplayDialog("Spine 4.3 Migration Complete", message, "OK");
			Debug.Log("[Spine] " + message);
		}

		static string UpgradeAllScenesAndPrefabsTo43Internal () {
			int scenesUpdated = 0;
			int prefabsUpdated = 0;
			int componentsUpdated = 0;

			// Find all scene assets
			string[] sceneGuids = AssetDatabase.FindAssets("t:Scene");
			List<string> scenePaths = new List<string>();
			foreach (string guid in sceneGuids) {
				string path = AssetDatabase.GUIDToAssetPath(guid);
				if (!string.IsNullOrEmpty(path) && !path.StartsWith("Packages/"))
					scenePaths.Add(path);
			}

			// Find all prefab assets
			string[] prefabGuids = AssetDatabase.FindAssets("t:Prefab");
			List<string> prefabPaths = new List<string>();
			foreach (string guid in prefabGuids) {
				string path = AssetDatabase.GUIDToAssetPath(guid);
				if (!string.IsNullOrEmpty(path) && !path.StartsWith("Packages/"))
					prefabPaths.Add(path);
			}

			// Process prefabs before scenes to avoid creating overrides at prefab instances in scenes.
			for (int i = 0; i < prefabPaths.Count; i++) {
				string prefabPath = prefabPaths[i];
				try {
					EditorUtility.DisplayProgressBar("Migrating Spine Components to 4.3",
						"Processing prefab: " + Path.GetFileName(prefabPath),
						(float)i / (prefabPaths.Count + scenePaths.Count));

					GameObject prefabRoot = AssetDatabase.LoadAssetAtPath<GameObject>(prefabPath);
					if (prefabRoot != null) {
						bool prefabModified = false;

#if HAS_EDIT_PREFAB_CONTENTS_SCOPE
						using (var editingScope = new PrefabUtility.EditPrefabContentsScope(prefabPath)) {
							GameObject prefabContents = editingScope.prefabContentsRoot;
							IUpgradable[] upgradableComponents = prefabContents.GetComponentsInChildren<IUpgradable>(true);
							foreach (IUpgradable upgradable in upgradableComponents) {
								if (upgradable != null) {
									upgradable.UpgradeTo43();
									componentsUpdated++;
									prefabModified = true;
								}
							}
							if (prefabModified) {
								prefabsUpdated++;
							}
						}
#else // HAS_EDIT_PREFAB_CONTENTS_SCOPE
						// Unity 2017.1 compatible approach
						// Instantiate the prefab temporarily to modify it
						GameObject tempInstance = PrefabUtility.InstantiatePrefab(prefabRoot) as GameObject;
						if (tempInstance != null) {
							// Find all IUpgradable components in the prefab instance
							IUpgradable[] upgradableComponents = tempInstance.GetComponentsInChildren<IUpgradable>(true);

							// Upgrade all found components
							foreach (IUpgradable upgradable in upgradableComponents) {
								if (upgradable != null) {
									upgradable.UpgradeTo43();
									componentsUpdated++;
									prefabModified = true;
								}
							}

							if (prefabModified) {
								// Apply changes back to the prefab asset
								PrefabUtility.ReplacePrefab(tempInstance, prefabRoot, ReplacePrefabOptions.ConnectToPrefab);
								prefabsUpdated++;
							}

							// Clean up the temporary instance
							GameObject.DestroyImmediate(tempInstance);
						}
#endif
					}
				} catch (System.Exception e) {
					Debug.LogError(string.Format("Failed to process prefab {0}: {1}", prefabPath, e.Message));
				}
			}

			// Process scenes after their referenced prefab assets have been upgraded.
			for (int i = 0; i < scenePaths.Count; i++) {
				string scenePath = scenePaths[i];
				try {
					EditorUtility.DisplayProgressBar("Upgrading Spine Components",
						"Processing scene: " + Path.GetFileName(scenePath),
						(float)(prefabPaths.Count + i) / (prefabPaths.Count + scenePaths.Count));

					// Open the scene
					UnityEngine.SceneManagement.Scene scene = UnityEditor.SceneManagement.EditorSceneManager.OpenScene(scenePath,
						UnityEditor.SceneManagement.OpenSceneMode.Single);

					bool sceneModified = false;

					// Find all IUpgradable components in the scene
					GameObject[] rootObjects = scene.GetRootGameObjects();
					List<IUpgradable> upgradableComponents = new List<IUpgradable>();

					foreach (GameObject root in rootObjects) {
						IUpgradable[] componentsInObject = root.GetComponentsInChildren<IUpgradable>(true);
						upgradableComponents.AddRange(componentsInObject);
					}

					// Upgrade all found components
					foreach (IUpgradable upgradable in upgradableComponents) {
						if (upgradable != null) {
							upgradable.UpgradeTo43();
							componentsUpdated++;
							sceneModified = true;
						}
					}

					// Save the scene if modified
					if (sceneModified) {
						UnityEditor.SceneManagement.EditorSceneManager.SaveScene(scene);
						scenesUpdated++;
					}
				} catch (System.Exception e) {
					Debug.LogError(string.Format("Failed to process scene {0}: {1}", scenePath, e.Message));
				}
			}

			return string.Format("Migration to Spine 4.3 complete!\n\n" +
				"Scenes processed: {0}/{1}\n" +
				"Prefabs processed: {2}/{3}\n" +
				"Components upgraded: {4}",
				scenesUpdated, scenePaths.Count,
				prefabsUpdated, prefabPaths.Count,
				componentsUpdated);
		}
#endif // AUTO_UPGRADE_TO_43_COMPONENTS

		public static bool IssueWarningsForUnrecommendedTextureSettings (string texturePath) {
			TextureImporter texImporter = (TextureImporter)TextureImporter.GetAtPath(texturePath);
			if (texImporter == null) {
				return false;
			}

			int extensionPos = texturePath.LastIndexOf('.');
			string materialPath = texturePath.Substring(0, extensionPos) + "_Material.mat";
			Material material = AssetDatabase.LoadAssetAtPath<Material>(materialPath);

			if (material == null)
				return true;

			string errorMessage = null;
			if (MaterialChecks.IsTextureSetupProblematic(material, PlayerSettings.colorSpace,
				texImporter.sRGBTexture, texImporter.mipmapEnabled, texImporter.alphaIsTransparency,
				texturePath, materialPath, ref errorMessage)) {
				Debug.LogWarning(errorMessage, material);
			}
			return true;
		}

		static void OnRequestMarkDirty (GameObject go) {
			if (go == null) return;

			EditorApplication.delayCall += () => {
				if (go == null) return;
				EditorUtility.SetDirty(go);
				EditorSceneManager.MarkSceneDirty(go.scene);
			};
		}
		#endregion

		public static class HierarchyHandler {
			static Dictionary<EntityIdType, GameObject> skeletonRendererTable = new Dictionary<EntityIdType, GameObject>();
			static Dictionary<EntityIdType, SkeletonUtilityBone> skeletonUtilityBoneTable = new Dictionary<EntityIdType, SkeletonUtilityBone>();
			static Dictionary<EntityIdType, BoundingBoxFollower> boundingBoxFollowerTable = new Dictionary<EntityIdType, BoundingBoxFollower>();
			static Dictionary<EntityIdType, BoundingBoxFollowerGraphic> boundingBoxFollowerGraphicTable = new Dictionary<EntityIdType, BoundingBoxFollowerGraphic>();

#if NEWPLAYMODECALLBACKS
			internal static void IconsOnPlaymodeStateChanged (PlayModeStateChange stateChange) {
#else
			internal static void IconsOnPlaymodeStateChanged () {
#endif
				skeletonRendererTable.Clear();
				skeletonUtilityBoneTable.Clear();
				boundingBoxFollowerTable.Clear();
				boundingBoxFollowerGraphicTable.Clear();

#if NEWHIERARCHYWINDOWCALLBACKS
				EditorApplication.hierarchyChanged -= IconsOnChanged;
#else
				EditorApplication.hierarchyWindowChanged -= IconsOnChanged;
#endif
#if HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
				EditorApplication.hierarchyWindowItemByEntityIdOnGUI -= IconsOnGUI;
#else
				EditorApplication.hierarchyWindowItemOnGUI -= IconsOnGUI;
#endif
				if (!Application.isPlaying && Preferences.showHierarchyIcons) {
#if NEWHIERARCHYWINDOWCALLBACKS
					EditorApplication.hierarchyChanged += IconsOnChanged;
#else
					EditorApplication.hierarchyWindowChanged += IconsOnChanged;
#endif
#if HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
					EditorApplication.hierarchyWindowItemByEntityIdOnGUI += IconsOnGUI;
#else
					EditorApplication.hierarchyWindowItemOnGUI += IconsOnGUI;
#endif
					IconsOnChanged();
				}
			}

			internal static void IconsOnChanged () {
				skeletonRendererTable.Clear();
				skeletonUtilityBoneTable.Clear();
				boundingBoxFollowerTable.Clear();
				boundingBoxFollowerGraphicTable.Clear();

				SkeletonRenderer[] renderers = Object.FindObjectsOfType<SkeletonRenderer>();
				foreach (SkeletonRenderer r in renderers)
					skeletonRendererTable[r.gameObject.GetEntityOrInstanceId()] = r.gameObject;

				SkeletonUtilityBone[] utilityBones = Object.FindObjectsOfType<SkeletonUtilityBone>();
				foreach (SkeletonUtilityBone b in utilityBones)
					skeletonUtilityBoneTable[b.gameObject.GetEntityOrInstanceId()] = b;

				BoundingBoxFollower[] bboxFollowers = Object.FindObjectsOfType<BoundingBoxFollower>();
				foreach (BoundingBoxFollower bbf in bboxFollowers)
					boundingBoxFollowerTable[bbf.gameObject.GetEntityOrInstanceId()] = bbf;

				BoundingBoxFollowerGraphic[] bboxFollowersGraphic = Object.FindObjectsOfType<BoundingBoxFollowerGraphic>();
				foreach (BoundingBoxFollowerGraphic bbf in bboxFollowersGraphic)
					boundingBoxFollowerGraphicTable[bbf.gameObject.GetEntityOrInstanceId()] = bbf;
			}

			internal static void IconsOnGUI (EntityIdType instanceId, Rect selectionRect) {
				Rect r = new Rect(selectionRect);
				if (skeletonRendererTable.ContainsKey(instanceId)) {
					r.x = r.width - 15;
					r.width = 15;
					GUI.Label(r, Icons.spine);
				} else if (skeletonUtilityBoneTable.ContainsKey(instanceId)) {
					r.x -= 26;
					if (skeletonUtilityBoneTable[instanceId] != null) {
						if (skeletonUtilityBoneTable[instanceId].transform.childCount == 0)
							r.x += 13;
						r.y += 2;
						r.width = 13;
						r.height = 13;
						if (skeletonUtilityBoneTable[instanceId].mode == SkeletonUtilityBone.Mode.Follow)
							GUI.DrawTexture(r, Icons.bone);
						else
							GUI.DrawTexture(r, Icons.poseBones);
					}
				} else if (boundingBoxFollowerTable.ContainsKey(instanceId)) {
					r.x -= 26;
					if (boundingBoxFollowerTable[instanceId] != null) {
						if (boundingBoxFollowerTable[instanceId].transform.childCount == 0)
							r.x += 13;
						r.y += 2;
						r.width = 13;
						r.height = 13;
						GUI.DrawTexture(r, Icons.boundingBox);
					}
				} else if (boundingBoxFollowerGraphicTable.ContainsKey(instanceId)) {
					r.x -= 26;
					if (boundingBoxFollowerGraphicTable[instanceId] != null) {
						if (boundingBoxFollowerGraphicTable[instanceId].transform.childCount == 0)
							r.x += 13;
						r.y += 2;
						r.width = 13;
						r.height = 13;
						GUI.DrawTexture(r, Icons.boundingBox);
					}
				}
			}

#if HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
			internal static DragAndDropVisualMode HandleDragAndDrop (EntityId dropTargetEntityId, HierarchyDropFlags dropMode, Transform parentForDraggedObjects, bool perform) {
				SkeletonDataAsset skeletonDataAsset = DragAndDrop.objectReferences.Length == 0 ? null :
					DragAndDrop.objectReferences[0] as SkeletonDataAsset;
				if (skeletonDataAsset == null)
					return DragAndDropVisualMode.None;
				if (!perform)
					return DragAndDropVisualMode.Copy;

				GameObject dropTargetObject = UnityEditor.EditorUtility.EntityIdToObject(dropTargetEntityId) as GameObject;
				Transform dropTarget = dropTargetObject != null ? dropTargetObject.transform : null;
				Transform parent = dropTarget;
				int siblingIndex = 0;
				if (parent != null) {
					if (dropMode == HierarchyDropFlags.DropBetween) {
						parent = dropTarget.parent;
						siblingIndex = dropTarget ? dropTarget.GetSiblingIndex() + 1 : 0;
					} else if (dropMode == HierarchyDropFlags.DropAbove) {
						parent = dropTarget.parent;
						siblingIndex = dropTarget ? dropTarget.GetSiblingIndex() : 0;
					}
				}
				DragAndDropInstantiation.ShowInstantiateContextMenu(skeletonDataAsset, Vector3.zero, parent, siblingIndex);
				return DragAndDropVisualMode.Copy;
			}
#elif UNITY_2021_2_OR_NEWER
			internal static DragAndDropVisualMode HandleDragAndDrop (int dropTargetInstanceID, HierarchyDropFlags dropMode, Transform parentForDraggedObjects, bool perform) {
				SkeletonDataAsset skeletonDataAsset = DragAndDrop.objectReferences.Length == 0 ? null :
					DragAndDrop.objectReferences[0] as SkeletonDataAsset;
				if (skeletonDataAsset == null)
					return DragAndDropVisualMode.None;
				if (!perform)
					return DragAndDropVisualMode.Copy;

				GameObject dropTargetObject = UnityEditor.EditorUtility.InstanceIDToObject(dropTargetInstanceID) as GameObject;
				Transform dropTarget = dropTargetObject != null ? dropTargetObject.transform : null;
				Transform parent = dropTarget;
				int siblingIndex = 0;
				if (parent != null) {
					if (dropMode == HierarchyDropFlags.DropBetween) {
						parent = dropTarget.parent;
						siblingIndex = dropTarget ? dropTarget.GetSiblingIndex() + 1 : 0;
					} else if (dropMode == HierarchyDropFlags.DropAbove) {
						parent = dropTarget.parent;
						siblingIndex = dropTarget ? dropTarget.GetSiblingIndex() : 0;
					}
				}
				DragAndDropInstantiation.ShowInstantiateContextMenu(skeletonDataAsset, Vector3.zero, parent, siblingIndex);
				return DragAndDropVisualMode.Copy;
			}
#else
			internal static void HandleDragAndDrop (int instanceId, Rect selectionRect) {
				// HACK: Uses EditorApplication.hierarchyWindowItemOnGUI.
				// Only works when there is at least one item in the scene.
				UnityEngine.Event current = UnityEngine.Event.current;
				EventType eventType = current.type;
				bool isDraggingEvent = eventType == EventType.DragUpdated;
				bool isDropEvent = eventType == EventType.DragPerform;
				UnityEditor.DragAndDrop.visualMode = DragAndDropVisualMode.Copy;

				if (isDraggingEvent || isDropEvent) {
					EditorWindow mouseOverWindow = EditorWindow.mouseOverWindow;
					if (mouseOverWindow != null) {

						// One, existing, valid SkeletonDataAsset
						Object[] references = UnityEditor.DragAndDrop.objectReferences;
						if (references.Length == 1) {
							SkeletonDataAsset skeletonDataAsset = references[0] as SkeletonDataAsset;
							if (skeletonDataAsset != null && skeletonDataAsset.GetSkeletonData(true) != null) {

								// Allow drag-and-dropping anywhere in the Hierarchy Window.
								// HACK: string-compare because we can't get its type via reflection.
								const string HierarchyWindow = "UnityEditor.SceneHierarchyWindow";
								const string GenericDataTargetID = "target";
								if (HierarchyWindow.Equals(mouseOverWindow.GetType().ToString(), System.StringComparison.Ordinal)) {
									if (isDraggingEvent) {
										UnityEngine.Object mouseOverTarget = UnityEditor.EditorUtility.InstanceIDToObject(instanceId);
										if (mouseOverTarget)
											DragAndDrop.SetGenericData(GenericDataTargetID, mouseOverTarget);
										// Note: do not call current.Use(), otherwise we get the wrong drop-target parent.
									} else if (isDropEvent) {
										GameObject parentGameObject = DragAndDrop.GetGenericData(GenericDataTargetID) as UnityEngine.GameObject;
										Transform parent = parentGameObject != null ? parentGameObject.transform : null;
										// when dragging into empty space in hierarchy below last node, last node would be parent.
										if (IsLastNodeInHierarchy(parent))
											parent = null;
										DragAndDropInstantiation.ShowInstantiateContextMenu(skeletonDataAsset, Vector3.zero, parent, 0);
										UnityEditor.DragAndDrop.AcceptDrag();
										current.Use();
										return;
									}
								}
							}
						}
					}
				}
			}

			internal static bool IsLastNodeInHierarchy (Transform node) {
				if (node == null)
					return false;

				while (node.parent != null) {
					if (node.GetSiblingIndex() != node.parent.childCount - 1)
						return false;
					node = node.parent;
				}

				GameObject[] rootNodes = UnityEngine.SceneManagement.SceneManager.GetActiveScene().GetRootGameObjects();
				bool isLastNode = (rootNodes.Length > 0 && rootNodes[rootNodes.Length - 1].transform == node);
				return isLastNode;
			}
#endif
		}
	}

	public class SpineAssetModificationProcessor : UnityEditor.AssetModificationProcessor {
		static void OnWillCreateAsset (string assetName) {
			// Note: This method seems to be called from the main thread,
			// not from worker threads when Project Settings - Editor - Parallel Import is enabled.
			int endIndex = assetName.LastIndexOf(".meta");
			string assetPath = endIndex < 0 ? assetName : assetName.Substring(0, endIndex);
			SpineEditorUtilities.OnTextureImportedFirstTime(assetPath);
		}
	}

	public class TextureModificationWarningProcessor : UnityEditor.AssetModificationProcessor {
		static string[] OnWillSaveAssets (string[] paths) {
			if (SpineEditorUtilities.Preferences.textureImporterWarning) {
				foreach (string path in paths) {
					if ((path != null) &&
						(path.EndsWith(".png.meta", System.StringComparison.Ordinal) ||
						 path.EndsWith(".jpg.meta", System.StringComparison.Ordinal))) {

						string texturePath = System.IO.Path.ChangeExtension(path, null); // .meta removed
						string atlasPath = System.IO.Path.ChangeExtension(texturePath, "atlas.txt");
						if (System.IO.File.Exists(atlasPath))
							SpineEditorUtilities.IssueWarningsForUnrecommendedTextureSettings(texturePath);
					}
				}
			}
			return paths;
		}
	}

	public class AnimationWindowPreview {
		static System.Type animationWindowType;
		public static System.Type AnimationWindowType {
			get {
				if (animationWindowType == null)
					animationWindowType = System.Type.GetType("UnityEditor.AnimationWindow,UnityEditor");
				return animationWindowType;
			}
		}

		public static UnityEngine.Object GetOpenAnimationWindow () {
			UnityEngine.Object[] openAnimationWindows = Resources.FindObjectsOfTypeAll(AnimationWindowType);
			return openAnimationWindows.Length == 0 ? null : openAnimationWindows[0];
		}

		public static AnimationClip GetAnimationClip (UnityEngine.Object animationWindow) {
			if (animationWindow == null)
				return null;

			const BindingFlags bindingFlagsInstance = BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance;
			FieldInfo animEditorField = AnimationWindowType.GetField("m_AnimEditor", bindingFlagsInstance);

			PropertyInfo selectionProperty = animEditorField.FieldType.GetProperty("selection", bindingFlagsInstance);
			object animEditor = animEditorField.GetValue(animationWindow);
			if (animEditor == null) return null;
			object selection = selectionProperty.GetValue(animEditor, null);
			if (selection == null) return null;

			PropertyInfo animationClipProperty = selection.GetType().GetProperty("animationClip");
			if (animationClipProperty == null) return null;
			return animationClipProperty.GetValue(selection, null) as AnimationClip;
		}

		public static float GetAnimationTime (UnityEngine.Object animationWindow) {
			if (animationWindow == null)
				return 0.0f;

			const BindingFlags bindingFlagsInstance = BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.Instance;
			FieldInfo animEditorField = AnimationWindowType.GetField("m_AnimEditor", bindingFlagsInstance);
			object animEditor = animEditorField.GetValue(animationWindow);

			System.Type animEditorFieldType = animEditorField.FieldType;
			PropertyInfo stateProperty = animEditorFieldType.GetProperty("state", bindingFlagsInstance);
			System.Type animWindowStateType = stateProperty.PropertyType;
			PropertyInfo timeProperty = animWindowStateType.GetProperty("currentTime", bindingFlagsInstance);

			object state = stateProperty.GetValue(animEditor, null);
			return (float)timeProperty.GetValue(state, null);
		}
	}

	public static class EntityIdExtensions {
		internal static EntityIdType GetEntityOrInstanceId (this GameObject gameObject) {
#if HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
			return gameObject.GetEntityId();
#else
			return gameObject.GetInstanceID();
#endif
		}

		internal static EntityIdType GetEntityOrInstanceId (this Component component) {
#if HIERARCHY_WINDOW_ENTITY_ID_CALLBACK
			return component.GetEntityId();
#else
			return component.GetInstanceID();
#endif
		}
	}
}
