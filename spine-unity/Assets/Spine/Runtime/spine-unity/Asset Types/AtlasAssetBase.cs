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

#define SPINE_OPTIONAL_ON_DEMAND_LOADING

using System;
using System.Collections.Generic;
using UnityEngine;

namespace Spine.Unity {
	public abstract class AtlasAssetBase : ScriptableObject {
		public abstract Material PrimaryMaterial { get; }
		public abstract IEnumerable<Material> Materials { get; }
		public abstract int MaterialCount { get; }

		public abstract bool IsLoaded { get; }
		public abstract void Clear ();
		public abstract Atlas GetAtlas (bool onlyMetaData = false);

		protected void OnEnable () {
			runtimeMaterialOverrides = null;
			InitializeRuntimeOverrides();
		}

#if UNITY_EDITOR
		/// <summary>Clears loaded atlas data after serialized settings change,
		/// e.g. in the Inspector or via Undo/Redo.</summary>
		protected void OnValidate () {
			Clear();
		}
#endif

		public bool HasMaterialOverrideSets {
			get {
#if UNITY_EDITOR
				if (!Application.isPlaying) {
					return serializedMaterialOverrides.Count > 0;
				}
#endif
				return serializedMaterialOverrides.Count > 0 ||
					(runtimeMaterialOverrides != null && runtimeMaterialOverrides.Count > 0);
			}
		}

		public MaterialOverrideSet GetMaterialOverrideSet (string name) {
#if UNITY_EDITOR
			if (!Application.isPlaying) {
				return serializedMaterialOverrides.Find(entry => (entry.name == name));
			}
#endif
			InitializeRuntimeOverrides();
			return runtimeMaterialOverrides.Find(entry => (entry.name == name));
		}

		public MaterialOverrideSet AddMaterialOverrideSet (string name) {

			var overrideSet = new MaterialOverrideSet(name);
#if UNITY_EDITOR
			if (!Application.isPlaying) {
				serializedMaterialOverrides.Add(overrideSet);
				return overrideSet;
			}
#endif
			InitializeRuntimeOverrides();
			runtimeMaterialOverrides.Add(overrideSet);
			return overrideSet;
		}

		protected void InitializeRuntimeOverrides () {
			if (runtimeMaterialOverrides == null) {
				runtimeMaterialOverrides = new List<MaterialOverrideSet>(serializedMaterialOverrides.Count);
				foreach (var srcOverrideSet in serializedMaterialOverrides) {
					runtimeMaterialOverrides.Add(new MaterialOverrideSet(srcOverrideSet));
				}
			}
		}

		[SerializeField] protected List<MaterialOverrideSet> serializedMaterialOverrides = new List<MaterialOverrideSet>();
		protected List<MaterialOverrideSet> runtimeMaterialOverrides;

#if SPINE_OPTIONAL_ON_DEMAND_LOADING
		public enum LoadingMode {
			Normal = 0,
			OnDemand
		}
		public virtual LoadingMode TextureLoadingMode {
			get { return textureLoadingMode; }
			set { textureLoadingMode = value; }
		}
		public OnDemandTextureLoader OnDemandTextureLoader {
			get { return onDemandTextureLoader; }
			set { onDemandTextureLoader = value; }
		}

		public virtual void BeginCustomTextureLoading () {
			if (onDemandTextureLoader)
				onDemandTextureLoader.BeginCustomTextureLoading();
		}

		public virtual void EndCustomTextureLoading () {
			if (onDemandTextureLoader)
				onDemandTextureLoader.EndCustomTextureLoading();
		}

		public virtual void RequireTexturesLoaded (Material material, ref Material overrideMaterial) {
			if (onDemandTextureLoader)
				onDemandTextureLoader.RequestLoadMaterialTextures(material, ref overrideMaterial);
		}

		public virtual void RequireTextureLoaded (Texture placeholderTexture, ref Texture replacementTexture, System.Action<Texture> onTextureLoaded) {
			if (onDemandTextureLoader)
				onDemandTextureLoader.RequestLoadTexture(placeholderTexture, ref replacementTexture, onTextureLoaded);
		}

		[SerializeField] protected LoadingMode textureLoadingMode = LoadingMode.Normal;
		[SerializeField] protected OnDemandTextureLoader onDemandTextureLoader = null;
#endif
	}
}
