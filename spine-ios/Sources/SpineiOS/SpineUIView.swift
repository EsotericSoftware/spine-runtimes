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

import MetalKit
import SpineSwift

#if canImport(UIKit)
import UIKit
#elseif canImport(AppKit)
import AppKit
#endif

/// An ``MTKView`` to display a Spine skeleton. The skeleton can be loaded from a bundle, local files, http, or a pre-loaded ``SkeletonDrawableWrapper``.
///
/// The skeleton displayed by a ``SpineUIView`` can be controlled via a ``SpineController``.
///
/// The size of the widget can be derived from the bounds provided by a ``BoundsProvider``. If the view is not sized by the bounds
/// computed by the ``BoundsProvider``, the widget will use the computed bounds to fit the skeleton inside the view's dimensions.
///
/// This is a direct subclass of ``MTKView`` and is using `Metal` to render the skeleton.
@objc
public final class SpineUIView: MTKView {

    let controller: SpineController
    let mode: SpineContentMode
    let alignment: SpineAlignment
    let boundsProvider: BoundsProvider
    @objc public let textureFilter: SpineTextureFilter

    internal var computedBounds: CGRect = .zero
    internal var renderer: SpineRenderer?

    @objc internal init(
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear,
        textureFilter: SpineTextureFilter = .atlas
    ) {
        self.controller = controller
        self.mode = mode
        self.alignment = alignment
        self.boundsProvider = boundsProvider
        self.textureFilter = textureFilter

        super.init(frame: .zero, device: SpineObjects.shared.device)

#if canImport(AppKit)
        // in AppKit (macOS), MTLClearColor must be constructed with `NSColor.usingColorSpace()`
        if let color = backgroundColor.usingColorSpace(.sRGB) {
            clearColor = MTLClearColor(red: color.redComponent, green: color.greenComponent, blue: color.blueComponent, alpha: color.alphaComponent)
        }
        layer?.isOpaque = backgroundColor != .clear
#endif

#if canImport(UIKit)
        clearColor = MTLClearColor(backgroundColor)
        isOpaque = backgroundColor != .clear
#endif
    }

    /// An initializer that constructs a new ``SpineUIView`` from a ``SpineViewSource``.
    ///
    /// After initialization is complete, the provided `controller` is invoked as per the ``SpineController`` semantics, to allow
    /// modifying how the skeleton inside the widget is animated and rendered.
    ///
    /// - Parameters:
    ///     - from: Specifies the ``SpineViewSource`` from which to load `atlas` and `skeleton` data.
    ///     - controller: The ``SpineController`` used to modify how the skeleton inside the view is animated and rendered.
    ///     - mode: How the skeleton is fitted inside ``SpineUIView``. Per default, it is `.fit`
    ///     - alignment: How the skeleton is alignment inside ``SpineUIView``. Per default, it is `.center`
    ///     - boundsProvider: The skeleton bounds must be computed via a ``BoundsProvider``. Per default, ``SetupPoseBounds`` is used.
    ///     - backgroundColor: The background color of the view. Per defaut, `UIColor.clear` is used
    ///     - textureFilter: The texture filtering mode. Per default, atlas page settings are used.
    ///
    /// - Returns: A new instance of ``SpineUIView``.
    public convenience init(
        from source: SpineViewSource,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear,
        textureFilter: SpineTextureFilter = .atlas
    ) {
        self.init(
            controller: controller, mode: mode, alignment: alignment, boundsProvider: boundsProvider, backgroundColor: backgroundColor,
            textureFilter: textureFilter)
        Task.detached(priority: .high) {
            do {
                let drawable = try await source.loadDrawable()
                try await self.load(drawable: drawable)
            } catch {
                print(error)
            }
        }
    }

    /// A convenience initializer that constructs a new ``SpineUIView`` from bundled files.
    ///
    /// After initialization is complete, the provided `controller` is invoked as per the ``SpineController`` semantics, to allow
    /// modifying how the skeleton inside the widget is animated and rendered.
    ///
    /// - Parameters:
    ///     - atlasFileName: Specifies the `.atlas` file to be loaded for the images used to render the skeleton
    ///     - skeletonFileName: Specifies either a Skeleton `.json` or `.skel` file containing the skeleton data
    ///     - bundle: Specifies from which bundle to load the files. Per default, it is `Bundle.main`
    ///     - controller: The ``SpineController`` used to modify how the skeleton inside the view is animated and rendered.
    ///     - mode: How the skeleton is fitted inside ``SpineUIView``. Per default, it is `.fit`
    ///     - alignment: How the skeleton is alignment inside ``SpineUIView``. Per default, it is `.center`
    ///     - boundsProvider: The skeleton bounds must be computed via a ``BoundsProvider``. Per default, ``SetupPoseBounds`` is used.
    ///     - backgroundColor: The background color of the view. Per defaut, `UIColor.clear` is used
    ///
    /// - Returns: A new instance of ``SpineUIView``.
    @objc public convenience init(
        atlasFileName: String,
        skeletonFileName: String,
        bundle: Bundle = .main,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear
    ) {
        self.init(
            atlasFileName: atlasFileName, skeletonFileName: skeletonFileName, bundle: bundle, controller: controller, mode: mode,
            alignment: alignment, boundsProvider: boundsProvider, backgroundColor: backgroundColor, textureFilter: .atlas)
    }

    /// Constructs a new ``SpineUIView`` from bundled files with a texture filter override.
    @objc public convenience init(
        atlasFileName: String,
        skeletonFileName: String,
        bundle: Bundle = .main,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear,
        textureFilter: SpineTextureFilter
    ) {
        self.init(
            from: .bundle(atlasFileName: atlasFileName, skeletonFileName: skeletonFileName, bundle: bundle), controller: controller, mode: mode,
            alignment: alignment, boundsProvider: boundsProvider, backgroundColor: backgroundColor, textureFilter: textureFilter)
    }

    /// A convenience initializer that constructs a new ``SpineUIView`` from file URLs.
    ///
    /// After initialization is complete, the provided `controller` is invoked as per the ``SpineController`` semantics, to allow
    /// modifying how the skeleton inside the widget is animated and rendered.
    ///
    /// - Parameters:
    ///     - atlasFile: Specifies the `.atlas` file to be loaded for the images used to render the skeleton
    ///     - skeletonFile: Specifies either a Skeleton `.json` or `.skel` file containing the skeleton data
    ///     - controller: The ``SpineController`` used to modify how the skeleton inside the view is animated and rendered.
    ///     - mode: How the skeleton is fitted inside ``SpineUIView``. Per default, it is `.fit`
    ///     - alignment: How the skeleton is alignment inside ``SpineUIView``. Per default, it is `.center`
    ///     - boundsProvider: The skeleton bounds must be computed via a ``BoundsProvider``. Per default, ``SetupPoseBounds`` is used.
    ///     - backgroundColor: The background color of the view. Per defaut, `UIColor.clear` is used
    ///
    /// - Returns: A new instance of ``SpineUIView``.
    @objc public convenience init(
        atlasFile: URL,
        skeletonFile: URL,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear
    ) {
        self.init(
            atlasFile: atlasFile, skeletonFile: skeletonFile, controller: controller, mode: mode, alignment: alignment,
            boundsProvider: boundsProvider, backgroundColor: backgroundColor, textureFilter: .atlas)
    }

    /// Constructs a new ``SpineUIView`` from file URLs with a texture filter override.
    @objc public convenience init(
        atlasFile: URL,
        skeletonFile: URL,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear,
        textureFilter: SpineTextureFilter
    ) {
        self.init(
            from: .file(atlasFile: atlasFile, skeletonFile: skeletonFile), controller: controller, mode: mode, alignment: alignment,
            boundsProvider: boundsProvider, backgroundColor: backgroundColor, textureFilter: textureFilter)
    }

    /// A convenience initializer that constructs a new ``SpineUIView`` from HTTP.
    ///
    /// After initialization is complete, the provided `controller` is invoked as per the ``SpineController`` semantics, to allow
    /// modifying how the skeleton inside the widget is animated and rendered.
    ///
    /// - Parameters:
    ///     - atlasURL: Specifies the `.atlas` file http URL to be loaded for the images used to render the skeleton
    ///     - skeletonURL: Specifies either a Skeleton `.json` or `.skel` file http URL containing the skeleton data
    ///     - controller: The ``SpineController`` used to modify how the skeleton inside the view is animated and rendered.
    ///     - mode: How the skeleton is fitted inside ``SpineUIView``. Per default, it is `.fit`
    ///     - alignment: How the skeleton is alignment inside ``SpineUIView``. Per default, it is `.center`
    ///     - boundsProvider: The skeleton bounds must be computed via a ``BoundsProvider``. Per default, ``SetupPoseBounds`` is used.
    ///     - backgroundColor: The background color of the view. Per defaut, `UIColor.clear` is used
    ///
    /// - Returns: A new instance of ``SpineUIView``.
    @objc public convenience init(
        atlasURL: URL,
        skeletonURL: URL,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear
    ) {
        self.init(
            atlasURL: atlasURL, skeletonURL: skeletonURL, controller: controller, mode: mode, alignment: alignment,
            boundsProvider: boundsProvider, backgroundColor: backgroundColor, textureFilter: .atlas)
    }

    /// Constructs a new ``SpineUIView`` from HTTP URLs with a texture filter override.
    @objc public convenience init(
        atlasURL: URL,
        skeletonURL: URL,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear,
        textureFilter: SpineTextureFilter
    ) {
        self.init(
            from: .http(atlasURL: atlasURL, skeletonURL: skeletonURL), controller: controller, mode: mode, alignment: alignment,
            boundsProvider: boundsProvider, backgroundColor: backgroundColor, textureFilter: textureFilter)
    }

    /// A convenience initializer that constructs a new ``SpineUIView`` with a ``SkeletonDrawableWrapper``.
    ///
    /// After initialization is complete, the provided `controller` is invoked as per the ``SpineController`` semantics, to allow
    /// modifying how the skeleton inside the widget is animated and rendered.
    ///
    /// - Parameters:
    ///     - drawable: The ``SkeletonDrawableWrapper`` provided directly to the ``SpineController``
    ///     - controller: The ``SpineController`` used to modify how the skeleton inside the view is animated and rendered.
    ///     - mode: How the skeleton is fitted inside ``SpineUIView``. Per default, it is `.fit`
    ///     - alignment: How the skeleton is alignment inside ``SpineUIView``. Per default, it is `.center`
    ///     - boundsProvider: The skeleton bounds must be computed via a ``BoundsProvider``. Per default, ``SetupPoseBounds`` is used.
    ///     - backgroundColor: The background color of the view. Per defaut, `UIColor.clear` is used
    ///
    /// - Returns: A new instance of ``SpineUIView``.
    @objc public convenience init(
        drawable: SkeletonDrawableWrapper,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear
    ) {
        self.init(
            drawable: drawable, controller: controller, mode: mode, alignment: alignment, boundsProvider: boundsProvider,
            backgroundColor: backgroundColor, textureFilter: .atlas)
    }

    /// Constructs a new ``SpineUIView`` with a ``SkeletonDrawableWrapper`` and a texture filter override.
    @objc public convenience init(
        drawable: SkeletonDrawableWrapper,
        controller: SpineController = SpineController(),
        mode: SpineContentMode = .fit,
        alignment: SpineAlignment = .center,
        boundsProvider: BoundsProvider = SetupPoseBounds(),
        backgroundColor: SpineUIColor = .clear,
        textureFilter: SpineTextureFilter
    ) {
        self.init(
            from: .drawable(drawable), controller: controller, mode: mode, alignment: alignment, boundsProvider: boundsProvider,
            backgroundColor: backgroundColor, textureFilter: textureFilter)
    }

    internal override init(frame frameRect: CGRect, device: MTLDevice?) {
        fatalError("init(frame: device:) has not been implemented. Use init() instead.")
    }

    internal required init(coder: NSCoder) {
        fatalError("init(coder:) has not been implemented. Use init() instead.")
    }

    /// Disable or enable rendering. Disable it when the spine view is out of bounds and you want to preserve CPU/GPU resources.
    public var isRendering: Bool {
        get { !super.isPaused }
        set {
            super.isPaused = !newValue
            if !isPaused {
                renderer?.lastDraw = CACurrentMediaTime()
            }
        }
    }
}

extension SpineUIView {

    internal func load(drawable: SkeletonDrawableWrapper) throws {
        controller.drawable = drawable
        computedBounds = boundsProvider.computeBounds(for: drawable)
        try initRenderer(
            atlasPages: controller.drawable.atlasPages
        )
        controller.initialize()
    }

    private func initRenderer(atlasPages: [SpineUIImage]) throws {
        // Get PMA flag from first atlas page if available
        let pmaFlag = controller.atlas.pages.count > 0 ? (controller.atlas.pages[0]?.pma ?? false) : false

        renderer = try SpineRenderer(
            device: SpineObjects.shared.device,
            commandQueue: SpineObjects.shared.commandQueue,
            pixelFormat: colorPixelFormat,
            atlas: controller.atlas,
            atlasPages: atlasPages,
            pma: pmaFlag,
            textureFilter: textureFilter
        )
        renderer?.delegate = controller
        renderer?.dataSource = controller
        renderer?.mtkView(self, drawableSizeWillChange: drawableSize)
        delegate = renderer
    }
}

/// Defines from which source the ``SkeletonDrawableWrapper`` holding `atlas` and `skeleton` data is loaded.
///
/// The following sources are supported:
///     - bundle: Provide file names of your `atlas` and `skeleton` files, including the file extension, to load them from a ``Bundle``. Per defailt, ``Bundle.main`` is used.
///     - file: Provide file URLs to the `atlas` and `skeleton` files.
///     - http: Provide http URLs to the `atlas` and `skeleton` files.
///     - drawable: Directly provide a ``SkeletonDrawableWrapper``
///
public enum SpineViewSource {
    case bundle(atlasFileName: String, skeletonFileName: String, bundle: Bundle = .main)
    case file(atlasFile: URL, skeletonFile: URL)
    case http(atlasURL: URL, skeletonURL: URL)
    case drawable(SkeletonDrawableWrapper)

    internal func loadDrawable() async throws -> SkeletonDrawableWrapper {
        switch self {
        case .bundle(let atlasFileName, let skeletonFileName, let bundle):
            let atlasAndPages = try await Atlas.fromBundle(atlasFileName, bundle: bundle)
            let skeletonData = try await SkeletonData.fromBundle(
                atlas: atlasAndPages.0,
                skeletonFileName: skeletonFileName,
                bundle: bundle
            )
            return try SkeletonDrawableWrapper(
                atlas: atlasAndPages.0,
                atlasPages: atlasAndPages.1,
                skeletonData: skeletonData
            )
        case .file(let atlasFile, let skeletonFile):
            let atlasAndPages = try await Atlas.fromFile(atlasFile)
            let skeletonData = try await SkeletonData.fromFile(
                atlas: atlasAndPages.0,
                skeletonFile: skeletonFile
            )
            return try SkeletonDrawableWrapper(
                atlas: atlasAndPages.0,
                atlasPages: atlasAndPages.1,
                skeletonData: skeletonData
            )
        case .http(let atlasURL, let skeletonURL):
            let atlasAndPages = try await Atlas.fromHttp(atlasURL)
            let skeletonData = try await SkeletonData.fromHttp(
                atlas: atlasAndPages.0,
                skeletonURL: skeletonURL
            )
            return try SkeletonDrawableWrapper(
                atlas: atlasAndPages.0,
                atlasPages: atlasAndPages.1,
                skeletonData: skeletonData
            )
        case .drawable(let skeletonDrawableWrapper):
            return skeletonDrawableWrapper
        }
    }
}
