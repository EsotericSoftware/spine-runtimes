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

#if UNITY_2018_3 || UNITY_2019 || UNITY_2018_3_OR_NEWER
#define NEW_PREFAB_SYSTEM
#endif

#if UNITY_2018_2_OR_NEWER
#define HAS_GET_SHARED_MATERIALS
#endif

using System.Collections.Generic;
using UnityEngine;

namespace Spine.Unity.Examples {

#if NEW_PREFAB_SYSTEM
	[ExecuteAlways]
#else
	[ExecuteInEditMode]
#endif
	[RequireComponent(typeof(MeshRenderer)), RequireComponent(typeof(MeshFilter))]
	public class RenderExistingMesh : MonoBehaviour {
		public MeshRenderer referenceRenderer;

		bool updateViaSkeletonCallback = false;
		MeshFilter referenceMeshFilter;
		MeshRenderer ownRenderer;
		MeshFilter ownMeshFilter;
		SkeletonDataAsset referenceSkeletonDataAsset;

		[System.Serializable]
		public struct MaterialReplacement {
			public Material originalMaterial;
			public Material replacementMaterial;
		}
		public MaterialReplacement[] replacementMaterials = new MaterialReplacement[0];

		private Dictionary<Material, Material> replacementMaterialDict = new Dictionary<Material, Material>();
		private Material[] sharedMaterials = new Material[0];
#if HAS_GET_SHARED_MATERIALS
		private List<Material> parentMaterials = new List<Material>();
#endif

#if UNITY_EDITOR
		private void Reset () {
			if (referenceRenderer == null) {
				if (this.transform.parent)
					referenceRenderer = this.transform.parent.GetComponentInParent<MeshRenderer>();
				if (referenceRenderer == null) return;
			}
#if HAS_GET_SHARED_MATERIALS
			referenceRenderer.GetSharedMaterials(parentMaterials);
			int parentMaterialsCount = parentMaterials.Count;
#else
			Material[] parentMaterials = referenceRenderer.sharedMaterials;
			int parentMaterialsCount = parentMaterials.Length;
#endif
			if (replacementMaterials.Length != parentMaterialsCount) {
				replacementMaterials = new MaterialReplacement[parentMaterialsCount];
			}
			for (int i = 0; i < parentMaterialsCount; ++i) {
				replacementMaterials[i].originalMaterial = parentMaterials[i];
				replacementMaterials[i].replacementMaterial = parentMaterials[i];
			}
			Awake();
			LateUpdate();
		}
#endif

		void Awake () {
			ownRenderer = this.GetComponent<MeshRenderer>();
			ownMeshFilter = this.GetComponent<MeshFilter>();

			if (referenceRenderer == null) {
				if (this.transform.parent != null)
					referenceRenderer = this.transform.parent.GetComponentInParent<MeshRenderer>();
				if (referenceRenderer == null) return;
			}
			referenceMeshFilter = referenceRenderer.GetComponent<MeshFilter>();

			// subscribe to OnMeshAndMaterialsUpdated
#if UNITY_2019_4_OR_NEWER
			ISkeletonRenderer skeletonRenderer = referenceRenderer.GetComponent<ISkeletonRenderer>();
#else
			SkeletonAnimationBase skeletonRenderer = referenceRenderer.GetComponent<SkeletonAnimationBase>();
#endif
			if (skeletonRenderer != null) {
				referenceSkeletonDataAsset = skeletonRenderer.SkeletonDataAsset;
				skeletonRenderer.OnMeshAndMaterialsUpdated -= UpdateOnCallback;
				skeletonRenderer.OnMeshAndMaterialsUpdated += UpdateOnCallback;
				updateViaSkeletonCallback = true;
			}

			InitializeDict();
		}

#if UNITY_EDITOR
		// handle disabled scene reload
		private void OnEnable () {
			if (Application.isPlaying)
				Awake();
		}

		private void Update () {
			if (!Application.isPlaying)
				InitializeDict();
		}
#endif

		void LateUpdate () {
#if UNITY_EDITOR
			if (!Application.isPlaying) {
				UpdateMaterials();
				return;
			}
#endif

			if (updateViaSkeletonCallback) {
				HandleOnDemandLoading();
				return;
			}
			UpdateMaterials();
		}

		void UpdateOnCallback (ISkeletonRenderer r) {
			referenceSkeletonDataAsset = r.SkeletonDataAsset;
			UpdateMaterials();
		}

		void UpdateMaterials () {
#if UNITY_EDITOR
			if (!referenceRenderer) return;
			if (!referenceMeshFilter) {
				referenceMeshFilter = referenceRenderer.GetComponent<MeshFilter>();
				if (!referenceMeshFilter)
					Reset();
			}
#endif
			ownMeshFilter.sharedMesh = referenceMeshFilter.sharedMesh;

#if HAS_GET_SHARED_MATERIALS
			referenceRenderer.GetSharedMaterials(parentMaterials);
			int parentMaterialsCount = parentMaterials.Count;
#else
			Material[] parentMaterials = referenceRenderer.sharedMaterials;
			int parentMaterialsCount = parentMaterials.Length;
#endif
			if (sharedMaterials.Length != parentMaterialsCount) {
				sharedMaterials = new Material[parentMaterialsCount];
			}
			for (int i = 0; i < parentMaterialsCount; ++i) {
				Material parentMaterial = parentMaterials[i];
				if (replacementMaterialDict.ContainsKey(parentMaterial)) {
					sharedMaterials[i] = replacementMaterialDict[parentMaterial];
				}
			}
			HandleOnDemandLoading();
			ownRenderer.sharedMaterials = sharedMaterials;
		}

		void HandleOnDemandLoading () {
			if (!Application.isPlaying || referenceSkeletonDataAsset == null ||
				referenceSkeletonDataAsset.atlasAssets == null) return;

			foreach (AtlasAssetBase atlasAsset in referenceSkeletonDataAsset.atlasAssets) {
				if (!atlasAsset || atlasAsset.TextureLoadingMode == AtlasAssetBase.LoadingMode.Normal)
					continue;

				atlasAsset.BeginCustomTextureLoading();
				for (int i = 0, count = sharedMaterials.Length; i < count; ++i) {
					Material overrideMaterial = null;
					atlasAsset.RequireTexturesLoaded(sharedMaterials[i], ref overrideMaterial);
					if (overrideMaterial != null)
						sharedMaterials[i] = overrideMaterial;
				}
				atlasAsset.EndCustomTextureLoading();
			}
		}

		void InitializeDict () {
			replacementMaterialDict.Clear();
			for (int i = 0; i < replacementMaterials.Length; ++i) {
				MaterialReplacement entry = replacementMaterials[i];
				replacementMaterialDict[entry.originalMaterial] = entry.replacementMaterial;
			}
		}
	}
}
