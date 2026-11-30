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

import SpineSwift
import SpineiOS
import SwiftUI

struct AnimationStateEvents: View {

    @StateObject
    var controller = SpineController(
        onInitialized: { controller in
            controller.skeleton.scaleX = 0.5
            controller.skeleton.scaleY = 0.5
            controller.skeleton.findSlot("gun")?.appliedPose.color.set(1, 0, 0, 1)
            controller.animationStateData.defaultMix = 0.2
            let walk = controller.animationState.setAnimation(0, "walk", true)
            walk.setListener { type, entry, event in
                print("Walk animation event \(type)")
            }
            controller.animationState.addAnimation(0, "jump", false, 2)
            let run = controller.animationState.addAnimation(0, "run", true, 0)
            run.setListener { type, entry, event in
                print("Run animation event \(type)")
            }
            controller.animationState.setListener { type, entry, event in
                if type == .event, let event {
                    print(
                        "User event: { name: \(event.data.name ?? "--"), intValue: \(event.intValue), floatValue: \(event.floatValue), stringValue: \(event.stringValue ?? "--") }"
                    )
                }
            }
            let current = controller.animationState.getTrack(0)?.animation.name ?? "--"
            print("Current: \(current)")
        }
    )

    var body: some View {
        VStack {
            Text("See output in console!")
            SpineView(
                from: .bundle(atlasFileName: "spineboy-pma.atlas", skeletonFileName: "spineboy-pro.skel"),
                controller: controller
            )
        }
        .onDisappear {
            // SwiftUI may retain the @StateObject controller after the view disappears.
            // Explicit disposal is only needed here so leak reporting runs after native teardown.
            controller.dispose()
        }
        .navigationTitle("Animation State Listener")
        .inlineNavigationTitle()
    }
}

#Preview {
    AnimationStateEvents()
}
