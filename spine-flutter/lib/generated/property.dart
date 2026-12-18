//
// Spine Runtimes License Agreement
// Last updated November 14, 2026. Replaces all prior versions.
//
// Copyright (c) 2013-2026, Esoteric Software LLC
//
// You may integrate the Spine Runtimes into software or otherwise create
// derivative works of the Spine Runtimes (collectively, "Products"), provided
// that:
//   (a) each user of the Products obtains their own Spine Editor license, unless
//   you have licensed the Spine Editor and comply with Section 2 of the Spine
//   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
//   (b) Products made available to others do not substitute for the Spine Editor
//   in creating or editing skeletons or animations for the Spine Runtimes; and
//   (c) redistribution of the Products in any form includes this license and
//   copyright notice.
// A user is any person or entity that uses a Product other than to integrate
// or evaluate the Spine Runtimes.
//
// THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
// (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
// BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
// ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
// SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//

// AUTO GENERATED FILE, DO NOT EDIT.

/// Property enum
enum Property {
  rotate(0),
  x(1),
  y(2),
  scaleX(3),
  scaleY(4),
  shearX(5),
  shearY(6),
  inherit(7),
  rgb(8),
  alpha(9),
  rgb2(10),
  slotBlend(11),
  groupRgb(12),
  groupAlpha(13),
  groupRgb2(14),
  groupClip(15),
  groupBlend(16),
  attachment(17),
  deform(18),
  event(19),
  drawOrder(20),
  drawOrderFolder(21),
  ikConstraint(22),
  transformConstraint(23),
  pathConstraintPosition(24),
  pathConstraintSpacing(25),
  pathConstraintMix(26),
  physicsConstraintInertia(27),
  physicsConstraintStrength(28),
  physicsConstraintDamping(29),
  physicsConstraintMass(30),
  physicsConstraintWind(31),
  physicsConstraintGravity(32),
  physicsConstraintMix(33),
  physicsConstraintReset(34),
  sequence(35),
  sliderTime(36),
  sliderMix(37),
  style(38),
  scissor(39),
  rangeConstraint(40),
  rangeConstraintMix(41);

  const Property(this.value);
  final int value;

  static Property fromValue(int value) {
    return values.firstWhere(
      (e) => e.value == value,
      orElse: () => throw ArgumentError('Invalid Property value: $value'),
    );
  }
}
