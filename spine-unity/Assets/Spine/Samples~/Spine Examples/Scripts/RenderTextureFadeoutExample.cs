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

#if UNITY_2017_2_OR_NEWER
#define HAS_VECTOR_INT
#endif

using System.Collections;
using UnityEngine;
using UnityEngine.Events;

namespace Spine.Unity.Examples {
	public class RenderTextureFadeoutExample : MonoBehaviour {

		public SkeletonRenderTextureFadeout renderTextureFadeout;
		public SkeletonRenderTextureFadeout renderTextureFadeoutCanvas;
		public SkeletonRenderer normalSkeletonRenderer;

		float fadeoutSeconds = 2.0f;
		float fadeoutSecondsRemaining;

		IEnumerator Start () {
			while (true) {
				StartFadeoutBad();
				StartFadeoutGood(renderTextureFadeout);
				StartFadeoutGood(renderTextureFadeoutCanvas);
				yield return new WaitForSeconds(fadeoutSeconds + 1.0f);
			}
		}
		void Update () {
			UpdateBadFadeOutAlpha();
		}

		void UpdateBadFadeOutAlpha () {
			if (fadeoutSecondsRemaining == 0)
				return;

			fadeoutSecondsRemaining -= Time.deltaTime;
			if (fadeoutSecondsRemaining <= 0) {
				fadeoutSecondsRemaining = 0;
				return;
			}
			float fadeoutAlpha = fadeoutSecondsRemaining / fadeoutSeconds;

			// changing transparency at a MeshRenderer does not yield the desired effect
			// due to overlapping attachment meshes.
			normalSkeletonRenderer.Skeleton.SetColor(new Color(1, 1, 1, fadeoutAlpha));
		}

		void StartFadeoutBad () {
			fadeoutSecondsRemaining = fadeoutSeconds;
		}

		void StartFadeoutGood (SkeletonRenderTextureFadeout fadeoutComponent) {
			fadeoutComponent.gameObject.SetActive(true);
			// enabling the SkeletonRenderTextureFadeout component starts the fadeout.
			fadeoutComponent.enabled = true;
			fadeoutComponent.OnFadeoutComplete -= DisableGameObject;
			fadeoutComponent.OnFadeoutComplete += DisableGameObject;
		}

		void DisableGameObject (SkeletonRenderTextureFadeout target) {
			target.gameObject.SetActive(false);
		}
	}
}
