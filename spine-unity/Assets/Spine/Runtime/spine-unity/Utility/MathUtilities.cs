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

using UnityEngine;

namespace Spine.Unity {
	public static class MathUtilities {
		public static float InverseLerp (float a, float b, float value) {
			return (value - a) / (b - a);
		}

		/// <summary>
		/// Returns the linear interpolation ratio of <c>a</c> to <c>b</c> that <c>value</c> lies on.
		/// This is the t value that fulfills <c>value = lerp(a, b, t)</c>.
		/// </summary>
		public static Vector2 InverseLerp (Vector2 a, Vector2 b, Vector2 value) {
			return new Vector2(
				(value.x - a.x) / (b.x - a.x),
				(value.y - a.y) / (b.y - a.y));
		}

		/// <summary>
		/// Returns the linear interpolation ratio of <c>a</c> to <c>b</c> that <c>value</c> lies on.
		/// This is the t value that fulfills <c>value = lerp(a, b, t)</c>.
		/// </summary>
		public static Vector3 InverseLerp (Vector3 a, Vector3 b, Vector3 value) {
			return new Vector3(
				(value.x - a.x) / (b.x - a.x),
				(value.y - a.y) / (b.y - a.y),
				(value.z - a.z) / (b.z - a.z));
		}

		/// <summary>
		/// Returns the linear interpolation ratio of <c>a</c> to <c>b</c> that <c>value</c> lies on.
		/// This is the t value that fulfills <c>value = lerp(a, b, t)</c>.
		/// </summary>
		public static Vector4 InverseLerp (Vector4 a, Vector4 b, Vector4 value) {
			return new Vector4(
				(value.x - a.x) / (b.x - a.x),
				(value.y - a.y) / (b.y - a.y),
				(value.z - a.z) / (b.z - a.z),
				(value.w - a.w) / (b.w - a.w));
		}
	}
}
