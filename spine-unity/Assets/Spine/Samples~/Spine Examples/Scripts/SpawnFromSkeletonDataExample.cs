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

using System.Collections;
using System.Collections.Generic;
using UnityEngine;

namespace Spine.Unity.Examples {
	public class SpawnFromSkeletonDataExample : MonoBehaviour {

		public SkeletonDataAsset skeletonDataAsset;
		[Range(0, 100)]
		public int count = 20;

		[SpineAnimation(dataField: "skeletonDataAsset")]
		public string startingAnimation;

		IEnumerator Start () {
			if (skeletonDataAsset == null) yield break;
			skeletonDataAsset.GetSkeletonData(false); // Preload SkeletonDataAsset.
			yield return new WaitForSeconds(1f); // Pretend stuff is happening.

			Animation spineAnimation = skeletonDataAsset.GetSkeletonData(false).FindAnimation(startingAnimation);
			for (int i = 0; i < count; i++) {
				// Spawn a new SkeletonAnimation GameObject.
				SkeletonComponents<SkeletonRenderer, SkeletonAnimation> components = SkeletonAnimation.NewSkeletonAnimationGameObject(skeletonDataAsset);
				SkeletonAnimation sa = components.skeletonAnimation;
				DoExtraStuff(sa, spineAnimation);
				sa.gameObject.name = i.ToString();
				yield return new WaitForSeconds(1f / 8f);
			}

		}

		void DoExtraStuff (SkeletonAnimation skeletonAnimation, Spine.Animation spineAnimation) {
			Transform transform = skeletonAnimation.transform;
			transform.localPosition = Random.insideUnitCircle * 6f;
			transform.SetParent(this.transform, false);

			if (spineAnimation != null) {
				skeletonAnimation.Initialize(false);
				skeletonAnimation.AnimationState.SetAnimation(0, spineAnimation, true);
			}
		}

	}

}
