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
  print('Testing atlas and skeleton data loading...');

  // Initialize with debug extension enabled
  await initSpineDart(enableMemoryDebugging: true);

  // Load atlas
  final atlasData = File('../example/assets/spineboy.atlas').readAsStringSync();
  final atlas = loadAtlas(atlasData);

  print('Atlas loaded successfully');
  print('Number of regions: ${atlas.regions.length}');

  // Load skeleton data
  final skeletonJson = File('../example/assets/spineboy-pro.json').readAsStringSync();
  final skeletonData = loadSkeletonDataJson(atlas, skeletonJson);

  print('Skeleton data loaded successfully');
  print('Number of bones: ${skeletonData.bones.length}');
  print('Number of slots: ${skeletonData.slots.length}');
  print('Number of animations: ${skeletonData.animations.length}');

  final skeleton = Skeleton(skeletonData);
  print('Skeleton created successfully');
  print('Skeleton has ${skeleton.slots.length} slots and ${skeleton.bones.length} bones');

  // Test skin entries
  print('\nTesting skin entries...');
  final defaultSkin = skeletonData.defaultSkin;
  if (defaultSkin != null) {
    final entries = defaultSkin.getEntries();
    print('Default skin has ${entries.length} entries');

    // Print first few entries
    for (int i = 0; i < 5 && i < entries.length; i++) {
      final entry = entries[i];
      print(
          '  Entry $i: slot=${entry.slotIndex}, placeholder="${entry.placeholder}", attachment=${entry.attachment?.runtimeType}');
    }
  }

  // Test named skins
  print('\nChecking named skins...');
  for (int i = 0; i < skeletonData.skins.length; i++) {
    final skin = skeletonData.skins[i];
    if (skin != null) {
      final entries = skin.getEntries();
      print('Skin "${skin.name}" has ${entries.length} entries');
    }
  }

  // Cleanup
  skeleton.dispose();
  skeletonData.dispose();
  atlas.dispose();

  // Report memory leaks
  reportLeaks();
  print('Test complete');
}
