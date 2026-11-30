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
using UnityEngine;

namespace Spine.Unity.Examples {
	public class BoneLocalOverride : MonoBehaviour {
		[SpineBone]
		public string boneName;

		[Space]
		[Range(0, 1)] public float alpha = 1;

		[Space]
		public bool overridePosition = true;
		public Vector2 localPosition;

		[Space]
		public bool overrideRotation = true;
		[Range(0, 360)] public float rotation = 0;

		ISkeletonRenderer spineComponent;
		Bone bone;

#if UNITY_EDITOR
		void OnValidate () {
			if (Application.isPlaying) return;
			if (spineComponent == null) spineComponent = GetComponent<ISkeletonRenderer>();
			if (spineComponent.IsNullOrDestroyed()) return;
			if (bone != null) bone.SetupPose();
			OverrideLocal(spineComponent);
		}
#endif

		void Awake () {
			spineComponent = GetComponent<ISkeletonRenderer>();
			if (spineComponent == null) { this.enabled = false; return; }
			spineComponent.UpdateLocal += OverrideLocal;

			if (bone == null) { this.enabled = false; return; }
		}

		void OverrideLocal (ISkeletonRenderer skeletonRenderer) {
			if (bone == null || bone.Data.Name != boneName) {
				if (string.IsNullOrEmpty(boneName)) return;
				bone = spineComponent.Skeleton.FindBone(boneName);
				if (bone == null) {
					Debug.LogFormat("Cannot find bone: '{0}'", boneName);
					return;
				}
			}

			var bonePose = bone.Pose;
			if (overridePosition) {
				bonePose.X = Mathf.Lerp(bonePose.X, localPosition.x, alpha);
				bonePose.Y = Mathf.Lerp(bonePose.Y, localPosition.y, alpha);
			}

			if (overrideRotation)
				bonePose.Rotation = Mathf.Lerp(bonePose.Rotation, rotation, alpha);
		}

	}
}
