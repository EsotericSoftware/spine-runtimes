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

#import "SimpleAnimationViewController.h"
@import SpineiOS;

@interface SimpleAnimationViewController ()

@property (nonatomic, strong) SpineController *spineController;
@property (nonatomic, strong) SpineUIView *spineView;

@end

@implementation SimpleAnimationViewController

- (instancetype)init {
    self = [super init];
    if (self) {
        self.spineController = [[SpineController alloc] initOnInitialized:^(SpineController *controller) {
            [controller.animationState setAnimation:0 :@"walk" :YES];
        }
                                            onBeforeUpdateWorldTransforms:nil
                                             onAfterUpdateWorldTransforms:nil
                                                            onBeforePaint:nil
                                                             onAfterPaint:nil
                                                  disposeDrawableOnDeInit:YES];
    }
    return self;
}

- (void)viewDidLoad {
    [super viewDidLoad];

    self.spineView = [[SpineUIView alloc] initWithAtlasFileName:@"spineboy-pma.atlas"
                                               skeletonFileName:@"spineboy-pro.skel"
                                                         bundle:[NSBundle mainBundle]
                                                     controller:self.spineController
                                                           mode:SpineContentModeFit
                                                      alignment:SpineAlignmentCenter
                                                 boundsProvider:[[SpineSetupPoseBounds alloc] init]
                                                backgroundColor:[UIColor clearColor]];
    self.spineView.frame = self.view.bounds;
    self.spineView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;

    [self.view addSubview:self.spineView];
}

- (void)viewDidDisappear:(BOOL)animated {
    [super viewDidDisappear:animated];

    // UIKit will eventually release the view controller and controller. We dispose
    // explicitly here so leak reporting runs after native teardown when navigating back.
    [self.spineController dispose];
    [self.spineView removeFromSuperview];
    self.spineView = nil;
}

@end
