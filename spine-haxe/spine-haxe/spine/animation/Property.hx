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

package spine.animation;

/**
 * Constants for animation property types.
 */
enum abstract Property(String) from String to String {
	var rotate = "0";
	var x = "1";
	var y = "2";
	var scaleX = "3";
	var scaleY = "4";
	var shearX = "5";
	var shearY = "6";
	var inherit = "7";

	var rgb = "8";
	var alpha = "9";
	var rgb2 = "10";

	var attachment = "11";
	var deform = "12";

	var event = "13";
	var drawOrder = "14";
	var drawOrderFolder = "15";

	var ikConstraint = "16";
	var transformConstraint = "17";

	var pathConstraintPosition = "18";
	var pathConstraintSpacing = "19";
	var pathConstraintMix = "20";

	var physicsConstraintInertia = "21";
	var physicsConstraintStrength = "22";
	var physicsConstraintDamping = "23";
	var physicsConstraintMass = "24";
	var physicsConstraintWind = "25";
	var physicsConstraintGravity = "26";
	var physicsConstraintMix = "27";
	var physicsConstraintReset = "28";

	var sequence = "29";

	var sliderTime = "30";
	var sliderMix = "31";
}
