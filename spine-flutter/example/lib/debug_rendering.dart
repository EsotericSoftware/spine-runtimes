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

import 'package:spine_flutter/spine_flutter.dart';
import 'package:flutter/material.dart';

class DebugRendering extends StatelessWidget {
  const DebugRendering({super.key});

  @override
  Widget build(BuildContext context) {
    reportLeaks();

    const debugRenderer = DebugRenderer();
    final controller = SpineWidgetController(
      onInitialized: (controller) {
        controller.animationState.setAnimation(0, "walk", true);
      },
      onBeforePaint: (controller, canvas) {
        // Save the current transform and other canvas state
        canvas.save();

        // Get the current canvas transform an invert it, so we can work in the
        // canvas coordinate system.
        final currentMatrix = canvas.getTransform();
        final invertedMatrix = Matrix4.tryInvert(Matrix4.fromFloat64List(currentMatrix));
        if (invertedMatrix != null) {
          canvas.transform(invertedMatrix.storage);
        }

        // Draw something.
        final Paint paint = Paint()
          ..color = Colors.black
          ..strokeWidth = 2.0;

        canvas.drawLine(
          const Offset(0, 0),
          Offset(canvas.getLocalClipBounds().width, canvas.getLocalClipBounds().height),
          paint,
        );

        // Restore the old transform and canvas state
        canvas.restore();
      },
      onAfterPaint: (controller, canvas, commands) {
        debugRenderer.render(controller.drawable, canvas, commands);
      },
    );

    return Scaffold(
      appBar: AppBar(title: const Text('Debug Renderer')),
      body: SpineWidget.fromAsset("assets/spineboy.atlas", "assets/spineboy-pro.skel", controller),
    );
  }
}
