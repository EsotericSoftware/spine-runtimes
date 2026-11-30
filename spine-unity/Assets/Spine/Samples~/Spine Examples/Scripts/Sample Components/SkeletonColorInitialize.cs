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

using Spine;
using Spine.Unity;
using System.Collections.Generic;
using UnityEngine;

namespace Spine.Unity.Prototyping {
	/// <summary>
	/// Stores and serializes initial settings for a Spine Skeleton component. The settings only get applied on Start at runtime.</summary>
	public class SkeletonColorInitialize : MonoBehaviour {
		public Color skeletonColor = Color.white;
		public List<SlotSettings> slotSettings = new List<SlotSettings>();

		[System.Serializable]
		public class SlotSettings {
			[SpineSlot]
			public string slot = string.Empty;
			public Color color = Color.white;
		}

#if UNITY_EDITOR
		void OnValidate () {
			ISkeletonComponent skeletonComponent = GetComponent<ISkeletonComponent>();
			if (skeletonComponent != null) {
				skeletonComponent.Skeleton.SetupPoseSlots();
				IAnimationStateComponent animationStateComponent = GetComponent<IAnimationStateComponent>();
				if (animationStateComponent != null && animationStateComponent.AnimationState != null) {
					animationStateComponent.AnimationState.Apply(skeletonComponent.Skeleton);
				}
			}
			ApplySettings();
		}
#endif

		void Start () {
			ApplySettings();
		}

		void ApplySettings () {
			ISkeletonComponent skeletonComponent = GetComponent<ISkeletonComponent>();
			if (skeletonComponent != null) {
				Skeleton skeleton = skeletonComponent.Skeleton;
				skeleton.SetColor(skeletonColor);

				foreach (SlotSettings s in slotSettings) {
					Slot slot = skeleton.FindSlot(s.slot);
					if (slot != null) slot.SetColor(s.color);
				}

			}
		}

	}

}
