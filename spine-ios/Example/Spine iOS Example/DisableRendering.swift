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

struct DisableRendering: View {

    @StateObject
    var controller = SpineController(
        onInitialized: { controller in
            controller.animationState.setAnimation(0, "walk", true)
        }
    )

    @State
    var isRendering: Bool?

    var body: some View {
        VStack {
            List {
                VStack(alignment: .leading) {
                    Text("Scroll spine boy out of the viewport")
                    Text("Rendering is disabled when the spine view moves out of the viewport, preserving CPU/GPU resources.")
                        .foregroundColor(.secondary)
                }

                SpineView(
                    from: .bundle(atlasFileName: "spineboy-pma.atlas", skeletonFileName: "spineboy-pro.skel"),
                    controller: controller,
                    isRendering: $isRendering
                )
                .frame(minHeight: 200)
                .onAppear {
                    isRendering = true
                    print("rendering enabled")
                }
                .onDisappear {
                    isRendering = false
                    print("rendering disabled")
                }

                Text("Foo")
                    .frame(minHeight: 400)

                Text("Bar")
                    .frame(minHeight: 400)

                Text("Baz")
                    .frame(minHeight: 400)
            }
        }
        .onDisappear {
            // SwiftUI may retain the @StateObject controller after the view disappears.
            // Explicit disposal is only needed here so leak reporting runs after native teardown.
            controller.dispose()
        }
        .navigationTitle("Disable Rendering")
        .inlineNavigationTitle()
    }
}

#Preview {
    DisableRendering()
}
