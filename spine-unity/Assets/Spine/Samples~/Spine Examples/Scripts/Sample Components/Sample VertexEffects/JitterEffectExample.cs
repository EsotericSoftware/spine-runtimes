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

#if !SPINE_DISABLE_THREADING && !UNITY_WEBGL
#define USE_THREADED_SKELETON_UPDATE
#endif

using System;
using System.Collections;
using System.Collections.Generic;
using UnityEngine;

namespace Spine.Unity.Examples {

	// This is a sample component for C# vertex effects for Spine rendering components.
	// Using shaders and materials to control vertex properties is still more performant
	// than using this API, but in cases where your vertex effect logic cannot be
	// expressed as shader code, these vertex effects can be useful.
	public class JitterEffectExample : MonoBehaviour {
		[Range(0f, 0.8f)]
		public float jitterMagnitude = 0.2f;

		SkeletonRenderer skeletonRenderer;

		void OnEnable () {
			skeletonRenderer = GetComponent<SkeletonRenderer>();
			if (skeletonRenderer == null) return;

			// Use the OnPostProcessVertices callback to modify the vertices at the correct time.
			skeletonRenderer.OnPostProcessVertices -= ProcessVertices;
			skeletonRenderer.OnPostProcessVertices += ProcessVertices;

			Debug.Log("Jitter Effect Enabled.");
		}

#if USE_THREADED_SKELETON_UPDATE
		[ThreadStatic]
		private static System.Random threadRandom;
		private static System.Random ThreadRandom {
			get {
				if (threadRandom == null)
					threadRandom = new System.Random();
				return threadRandom;
			}
		}

		Vector2 RandomInsideUnitCircle () {
			float length = (float)ThreadRandom.NextDouble();
			float angle = (float)ThreadRandom.NextDouble() * (2f * Mathf.PI);
			float x = Mathf.Cos(angle);
			float y = Mathf.Sin(angle);
			return new Vector2(x, y) * length;
		}
#else
		Vector2 RandomInsideUnitCircle () {
			return UnityEngine.Random.insideUnitCircle;
		}
#endif

		void ProcessVertices (MeshGeneratorBuffers buffers) {
			// For efficiency, limit your effect to the actual mesh vertex count using vertexCount
			int vertexCount = buffers.vertexCount;

			// Modify vertex positions by accessing Vector3[] vertexBuffer
			Vector3[] vertices = buffers.vertexBuffer;
			for (int i = 0; i < vertexCount; i++)
				vertices[i] += (Vector3)(RandomInsideUnitCircle() * jitterMagnitude);

			// You can also modify uvs and colors.
			//Vector2[] uvs = buffers.uvBuffer;
			//Color32[] colors = buffers.colorBuffer;

			//
		}

		void OnDisable () {
			if (skeletonRenderer == null) return;
			skeletonRenderer.OnPostProcessVertices -= ProcessVertices;

			Debug.Log("Jitter Effect Disabled.");
		}
	}

}
