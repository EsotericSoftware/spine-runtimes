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

#if UNITY_2023_1_OR_NEWER
#define USE_COLLIDER_COMPOSITE_OPERATION
#endif

#if UNITY_6000_0_OR_NEWER
#define RIGIDBODY2D_USES_LINEAR_VELOCITY
#endif

using Spine.Unity;
using System.Collections;
using UnityEngine;

namespace Spine.Unity.Examples {
	public class RaggedySpineboy : MonoBehaviour {

		public LayerMask groundMask;
		public float restoreDuration = 0.5f;
		public Vector2 launchVelocity = new Vector2(50, 100);

		Spine.Unity.Examples.SkeletonRagdoll2D ragdoll;
		Collider2D naturalCollider;

		void Start () {
			ragdoll = GetComponent<Spine.Unity.Examples.SkeletonRagdoll2D>();
			naturalCollider = GetComponent<Collider2D>();
		}

		void AddRigidbody () {
			Rigidbody2D rb = gameObject.AddComponent<Rigidbody2D>();
			rb.freezeRotation = true;
			naturalCollider.enabled = true;
		}

		void RemoveRigidbody () {
			Destroy(GetComponent<Rigidbody2D>());
			naturalCollider.enabled = false;
		}

		void OnMouseUp () {
			if (naturalCollider.enabled)
				Launch();
		}

		void Launch () {
			RemoveRigidbody();
			ragdoll.Apply();
			Vector2 velocity = new Vector2(Random.Range(-launchVelocity.x, launchVelocity.x), launchVelocity.y);
#if RIGIDBODY2D_USES_LINEAR_VELOCITY
			ragdoll.RootRigidbody.linearVelocity = velocity;
#else
			ragdoll.RootRigidbody.velocity = velocity;
#endif
			StartCoroutine(WaitUntilStopped());
		}

		IEnumerator Restore () {
			Vector3 estimatedPos = ragdoll.EstimatedSkeletonPosition;
			Vector3 rbPosition = ragdoll.RootRigidbody.position;

			Vector3 skeletonPoint = estimatedPos;
			RaycastHit2D hit = Physics2D.Raycast((Vector2)rbPosition, (Vector2)(estimatedPos - rbPosition), Vector3.Distance(estimatedPos, rbPosition), groundMask);
			if (hit.collider != null)
				skeletonPoint = hit.point;

#if USE_COLLIDER_COMPOSITE_OPERATION
			ragdoll.RootRigidbody.bodyType = RigidbodyType2D.Kinematic;
#else
			ragdoll.RootRigidbody.isKinematic = true;
#endif
			ragdoll.SetSkeletonPosition(skeletonPoint);

			yield return ragdoll.SmoothMix(0, restoreDuration);
			ragdoll.Remove();

			AddRigidbody();
		}

		IEnumerator WaitUntilStopped () {
			yield return new WaitForSeconds(0.5f);

			float t = 0;
			while (t < 0.5f) {
#if RIGIDBODY2D_USES_LINEAR_VELOCITY
				t = (ragdoll.RootRigidbody.linearVelocity.magnitude > 0.09f) ? 0 : t + Time.deltaTime;
#else
				t = (ragdoll.RootRigidbody.velocity.magnitude > 0.09f) ? 0 : t + Time.deltaTime;
#endif
				yield return null;
			}

			StartCoroutine(Restore());
		}
	}
}
