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

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Spine {
	public interface IVertexEffect {
		void Begin (Skeleton skeleton);
		void Transform (ref VertexPositionColorTextureColor vertex);
		void End ();
	}

	public class JitterEffect : IVertexEffect {
		public float JitterX { get; set; }
		public float JitterY { get; set; }

		public JitterEffect (float jitterX, float jitterY) {
			JitterX = jitterX;
			JitterY = jitterY;
		}

		public void Begin (Skeleton skeleton) {
		}

		public void End () {
		}

		public void Transform (ref VertexPositionColorTextureColor vertex) {
			vertex.Position.X += MathUtils.RandomTriangle(-JitterX, JitterY);
			vertex.Position.Y += MathUtils.RandomTriangle(-JitterX, JitterY);
		}
	}

	public class SwirlEffect : IVertexEffect {
		private float worldX, worldY, angle;

		public float Radius { get; set; }
		public float Angle { get { return angle; } set { angle = value * MathUtils.DegRad; } }
		public float CenterX { get; set; }
		public float CenterY { get; set; }
		public Interpolation Interpolation { get; set; }

		public SwirlEffect (float radius) {
			Radius = radius;
			Interpolation = Interpolation.Pow2;
		}

		public void Begin (Skeleton skeleton) {
			worldX = skeleton.X + CenterX;
			worldY = skeleton.Y + CenterY;
		}

		public void End () {
		}

		public void Transform (ref VertexPositionColorTextureColor vertex) {
			float x = vertex.Position.X - worldX;
			float y = vertex.Position.Y - worldY;
			float dist = (float)Math.Sqrt(x * x + y * y);
			if (dist < Radius) {
				float theta = Interpolation.Apply(0, angle, (Radius - dist) / Radius);
				float cos = MathUtils.Cos(theta), sin = MathUtils.Sin(theta);
				vertex.Position.X = cos * x - sin * y + worldX;
				vertex.Position.Y = sin * x + cos * y + worldY;
			}
		}
	}
}
