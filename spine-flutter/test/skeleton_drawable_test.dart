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

import 'dart:io';
import 'package:spine_flutter/spine_dart.dart';

void main() async {
  print('Testing SkeletonDrawable and event listeners...');

  // Initialize with debug extension enabled
  await initSpineDart(enableMemoryDebugging: false);

  // Load atlas and skeleton data
  final atlasData = File('../example/assets/spineboy.atlas').readAsStringSync();
  final atlas = loadAtlas(atlasData);
  final skeletonJson = File('../example/assets/spineboy-pro.json').readAsStringSync();
  final skeletonData = loadSkeletonDataJson(atlas, skeletonJson);

  // Create skeleton drawable
  final drawable = SkeletonDrawable(skeletonData);
  print('SkeletonDrawable created successfully');

  // Test skeleton bounds
  print('\nTesting skeleton bounds:');
  final bounds = drawable.skeleton.bounds;
  print('  Initial bounds: $bounds');

  // Set skeleton to pose and update bounds
  drawable.skeleton.setupPose();
  drawable.skeleton.updateWorldTransform(Physics.none);
  final boundsAfterPose = drawable.skeleton.bounds;
  print('  Bounds after setupPose: $boundsAfterPose');

  // Track events
  final events = <String>[];

  // Set global animation state listener
  drawable.animationState.setListener((type, entry, event) {
    final eventName = event?.data.name ?? 'null';
    events.add('State: $type, event: $eventName');
  });

  // Set an animation
  final trackEntry = drawable.animationState.setAnimation(0, 'walk', true);
  print('Set animation: walk');

  // Set track entry specific listener (no drawable needed!)
  print('TrackEntry.animationState: ${trackEntry.animationState}');
  trackEntry.setListener((type, entry, event) {
    final eventName = event?.data.name ?? 'null';
    events.add('TrackEntry: $type, event: $eventName');
  });

  print('TrackEntry listener set for: ${trackEntry.hashCode}');

  // Update several times to trigger events
  print('\nUpdating animation state...');
  for (int i = 0; i < 5; i++) {
    drawable.update(0.016); // ~60fps
  }

  // Print collected events
  print('\nCollected events:');
  for (final event in events) {
    print('  $event');
  }

  // Test switching animations
  print('\nSwitching to run animation...');
  events.clear();
  drawable.animationState.setAnimation(0, 'run', true);

  // Update a few more times
  for (int i = 0; i < 3; i++) {
    drawable.update(0.016);
  }

  print('\nEvents after switching:');
  for (final event in events) {
    print('  $event');
  }

  // Test bounds after animation updates
  print('\nTesting bounds after animation:');
  drawable.skeleton.updateWorldTransform(Physics.none);
  final boundsAfterAnimation = drawable.skeleton.bounds;
  print('  Bounds after animation: $boundsAfterAnimation');

  // Test with different animations that might have different bounds
  print('\nTesting bounds with jump animation:');
  drawable.animationState.setAnimation(0, 'jump', false);
  drawable.update(0.5); // Update to middle of jump
  drawable.skeleton.updateWorldTransform(Physics.none);
  final boundsInJump = drawable.skeleton.bounds;
  print('  Bounds during jump: $boundsInJump');

  // Test constraint RTTI
  print('\nTesting constraint RTTI:');

  // IK Constraints
  print('  Constraints:');
  for (final constraint in drawable.skeleton.constraints) {
    final data = constraint?.data;
    print('  Constraint type: ${constraint?.rtti.className}');
    print('  Constraint data type: ${constraint?.data.rtti.className}');
    print('  Constraint name: ${data?.name}');
  }

  // Test PosedActive and Posed methods on a Bone. Bone inherits PosedActive and Posed through multiple inheritance in C++,
  // so their pointers differ from the Bone pointer and the bindings must cast them.
  print('\nTesting PosedActive and Posed methods on Bone:');
  final bone = drawable.skeleton.findBone('rear-shin')!;
  final PosedActive posedActive = bone;
  print('  isActive from PosedActive: ${posedActive.isActive}');
  if (!posedActive.isActive) throw StateError('Bone should be active');
  final Posed posed = bone;
  final x = bone.pose.x;
  bone.pose.x = x + 10;
  posed.setupPose();
  print('  Posed.setupPose() restored x: ${bone.pose.x}');
  if (bone.pose.x != x) throw StateError("Posed.setupPose() didn't restore the bone's x");

  // Check manager state before cleanup
  print('\nBefore cleanup:');
  AnimationStateEventManager.instance.debugPrint();

  // Cleanup
  drawable.dispose();
  skeletonData.dispose();
  atlas.dispose();

  // Check manager state after cleanup
  print('\nAfter cleanup:');
  AnimationStateEventManager.instance.debugPrint();

  // Report memory leaks
  reportLeaks();
  print('\nTest complete');
}
