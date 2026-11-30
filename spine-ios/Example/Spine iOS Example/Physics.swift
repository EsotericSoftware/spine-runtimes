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

import SpineiOS
import SwiftUI

struct Physics: View {

    @StateObject
    var model = PhysicsModel()

    var body: some View {
        ZStack {
            Color(red: 51 / 255, green: 51 / 255, blue: 51 / 255).ignoresSafeArea()
            SpineView(
                from: .bundle(atlasFileName: "celestial-circus-pma.atlas", skeletonFileName: "celestial-circus-pro.skel"),
                controller: model.controller
            )
            .gesture(
                DragGesture(minimumDistance: 0)
                    .onChanged { gesture in
                        model.updateBonePosition(position: gesture.location)
                    }
            )
        }
        .onDisappear {
            // SwiftUI may retain the @StateObject model after the view disappears.
            // Explicit disposal is only needed here so leak reporting runs after native teardown.
            model.dispose()
        }
        .navigationTitle("Physics (drag anywhere)")
        .inlineNavigationTitle()
    }
}

#Preview {
    Physics()
}

final class PhysicsModel: ObservableObject {

    // Not strictly necessary for normal usage. SwiftUI will eventually release the
    // model and controller. We dispose explicitly here so leak reporting runs after
    // native teardown when navigating back from the example.
    func dispose() {
        controller.dispose()
    }


    @Published
    var controller: SpineController!

    @Published
    var mousePosition: CGPoint?

    @Published
    var lastMousePosition: CGPoint?

    init() {
        controller = SpineController(
            onInitialized: { controller in
                controller.animationState.setAnimation(0, "eyeblink", true)
                controller.animationState.setAnimation(1, "wings-and-feet", true)
            },
            onAfterUpdateWorldTransforms: {
                [weak self] controller in
                guard let self else { return }

                guard let lastMousePosition else {
                    self.lastMousePosition = mousePosition
                    return
                }
                guard let mousePosition else {
                    return
                }
                let dx = mousePosition.x - lastMousePosition.x
                let dy = mousePosition.y - lastMousePosition.y
                let positionX = controller.skeleton.x + Float(dx)
                let positionY = controller.skeleton.y + Float(dy)
                controller.skeleton.setPosition(positionX, positionY)
                self.lastMousePosition = mousePosition
            }
        )
    }

    func updateBonePosition(position: CGPoint) {
        mousePosition = controller.toSkeletonCoordinates(position: position)
    }
}
