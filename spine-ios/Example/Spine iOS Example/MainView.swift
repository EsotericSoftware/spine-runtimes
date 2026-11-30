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

// View modifier to report memory leaks when view disappears
struct LeakReporter: ViewModifier {
    func body(content: Content) -> some View {
        content
            .onDisappear {
                DispatchQueue.main.async {
                    reportLeaks()
                }
            }
    }
}

extension View {
    func reportLeaksOnDisappear() -> some View {
        modifier(LeakReporter())
    }

    @ViewBuilder
    func inlineNavigationTitle() -> some View {
#if canImport(UIKit)
        navigationBarTitleDisplayMode(.inline)
#else
        self
#endif
    }
}

struct MainView: View {
    var body: some View {
        List {
            Section {
                NavigationLink("Simple Animation") {
                    SimpleAnimation()
                        .reportLeaksOnDisappear()
                }
                NavigationLink("Play/Pause") {
                    PlayPauseAnimation()
                        .reportLeaksOnDisappear()
                }
                NavigationLink("Texture Filtering") {
                    TextureFiltering()
                        .reportLeaksOnDisappear()
                }
                NavigationLink("Animation State Listener") {
                    AnimationStateEvents()
                        .reportLeaksOnDisappear()
                }
                NavigationLink("Debug Rendering") {
                    DebugRendering()
                        .reportLeaksOnDisappear()
                }
                NavigationLink("Dress Up") {
                    DressUp()
                }
                NavigationLink("IK Following") {
                    IKFollowing()
                        .reportLeaksOnDisappear()
                }
                NavigationLink("Physics") {
                    Physics()
                        .reportLeaksOnDisappear()
                }
                NavigationLink("Disable Rendering") {
                    DisableRendering()
                        .reportLeaksOnDisappear()
                }
            } header: {
                Text("Swift + SwiftUI")
            } footer: {
                HStack {
                    Spacer()
                    Text("Spine \(SpineiOS.version)")
                        .font(.footnote)
                        .foregroundColor(.secondary)
                    Spacer()
                }
            }
#if canImport(UIKit)
            Section {
                NavigationLink("Simple Animation") {
                    SimpleAnimationViewControllerRepresentable()
                        .navigationTitle("Simple Animation")
                        .inlineNavigationTitle()
                        .reportLeaksOnDisappear()
                }
            } header: {
                Text("ObjC + UIKit")
            }
#endif
        }
        .navigationTitle("Spine Examples")
    }
}

#Preview {
    NavigationView {
        MainView()
    }
}
