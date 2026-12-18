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

import Foundation
import MetalKit
import SpineC
import SpineShadersStructs
import SpineSwift

protocol SpineRendererDelegate: AnyObject {
    func spineRendererWillUpdate(_ spineRenderer: SpineRenderer)
    func spineRenderer(_ spineRenderer: SpineRenderer, needsUpdate delta: TimeInterval)
    func spineRendererDidUpdate(_ spineRenderer: SpineRenderer)

    func spineRendererWillDraw(_ spineRenderer: SpineRenderer)
    func spineRendererDidDraw(_ spineRenderer: SpineRenderer)

    func spineRendererDidUpdate(_ spineRenderer: SpineRenderer, scaleX: CGFloat, scaleY: CGFloat, offsetX: CGFloat, offsetY: CGFloat, size: CGSize)
}

protocol SpineRendererDataSource: AnyObject {
    func isPlaying(_ spineRenderer: SpineRenderer) -> Bool
    func renderCommands(_ spineRenderer: SpineRenderer) -> [RenderCommand]
}

internal final class SpineRenderer: NSObject, MTKViewDelegate {

    private let device: MTLDevice
    private let textures: [MTLTexture]
    private let samplerStates: [MTLSamplerState]
    private let commandQueue: MTLCommandQueue

    private var sizeInPoints: CGSize = .zero
    private var viewPortSize = vector_uint2(0, 0)
    private var backingScale = CGSize(width: 1, height: 1)
    private var transform = SpineTransform(
        translation: vector_float2(0, 0),
        scale: vector_float2(1, 1),
        offset: vector_float2(0, 0)
    )
    internal var lastDraw: CFTimeInterval = 0
    internal var waitUntilCompleted = false
    private var pipelineStatesByBlendMode = [Int: MTLRenderPipelineState]()

    private static let numberOfBuffers = 3
    private static let defaultBufferSize = 32 * 1024  // 32KB

    private var buffers = [MTLBuffer]()
    private let bufferingSemaphore = DispatchSemaphore(value: SpineRenderer.numberOfBuffers)
    private var currentBufferIndex: Int = 0

    weak var dataSource: SpineRendererDataSource?
    weak var delegate: SpineRendererDelegate?

    internal init(
        device: MTLDevice,
        commandQueue: MTLCommandQueue,
        pixelFormat: MTLPixelFormat,
        atlas: Atlas,
        atlasPages: [SpineUIImage],
        pma: Bool,
        textureFilter: SpineTextureFilter
    ) throws {
        self.device = device
        self.commandQueue = commandQueue

        let bundle: Bundle
        #if SWIFT_PACKAGE  // SPM
            bundle = .module
        #else  // CocoaPods
            let bundleURL = Bundle(for: SpineRenderer.self).url(forResource: "SpineBundle", withExtension: "bundle")
            bundle = Bundle(url: bundleURL!)!
        #endif

        let defaultLibrary = try device.makeDefaultLibrary(bundle: bundle)
        let textureLoader = MTKTextureLoader(device: device)
        var textures = [MTLTexture]()
        var samplerStates = [MTLSamplerState]()
        let pages = atlas.pages
        guard atlasPages.count == pages.count else {
            throw SpineError("The number of atlas page images doesn't match the number of atlas pages")
        }
        for (index, image) in atlasPages.enumerated() {
            #if canImport(UIKit)
                guard let cgImage = image.cgImage else {
                    throw SpineError("Couldn't get a CGImage for atlas page \(index)")
                }
            #elseif canImport(AppKit)
                guard let cgImage = image.cgImage(forProposedRect: nil, context: nil, hints: [:]) else {
                    throw SpineError("Couldn't get a CGImage for atlas page \(index)")
                }
            #endif
            guard let page = pages[index] else {
                throw SpineError("Couldn't get atlas page \(index)")
            }
            let minFilter = Self.minFilter(for: textureFilter, atlasFilter: page.minFilter)
            let magFilter = Self.magFilter(for: textureFilter, atlasFilter: page.magFilter)
            textures.append(
                try textureLoader.newTexture(
                    cgImage: cgImage,
                    options: [
                        .textureUsage: NSNumber(value: MTLTextureUsage.shaderRead.rawValue),
                        .SRGB: false,
                        .generateMipmaps: NSNumber(value: Self.usesMipmaps(minFilter)),
                    ]
                )
            )

            let samplerDescriptor = MTLSamplerDescriptor()
            samplerDescriptor.minFilter = Self.metalMinFilter(minFilter)
            samplerDescriptor.magFilter = Self.metalMagFilter(magFilter)
            samplerDescriptor.mipFilter = Self.metalMipFilter(minFilter)
            samplerDescriptor.sAddressMode = Self.metalAddressMode(page.uWrap)
            samplerDescriptor.tAddressMode = Self.metalAddressMode(page.vWrap)
            guard let samplerState = device.makeSamplerState(descriptor: samplerDescriptor) else {
                throw SpineError("Couldn't create texture sampler state")
            }
            samplerStates.append(samplerState)
        }
        self.textures = textures
        self.samplerStates = samplerStates

        for blendMode in BlendMode.allCases {
            guard let blendState = SpineBlendState(blendMode: blendMode, premultipliedAlpha: pma) else {
                continue
            }
            let descriptor = MTLRenderPipelineDescriptor()
            descriptor.vertexFunction = defaultLibrary.makeFunction(name: "vertexShader")
            descriptor.fragmentFunction = defaultLibrary.makeFunction(name: "fragmentShader")
            descriptor.colorAttachments[0].pixelFormat = pixelFormat
            descriptor.colorAttachments[0].apply(blendState)
            pipelineStatesByBlendMode[Int(blendMode.rawValue)] = try device.makeRenderPipelineState(descriptor: descriptor)
        }

        super.init()

        increaseBuffersSize(to: SpineRenderer.defaultBufferSize)
    }

    func mtkView(_ view: MTKView, drawableSizeWillChange size: CGSize) {
        guard let spineView = view as? SpineUIView else { return }

        backingScale = CGSize(
            width: spineView.bounds.width > 0 && size.width > 0 ? size.width / spineView.bounds.width : 1,
            height: spineView.bounds.height > 0 && size.height > 0 ? size.height / spineView.bounds.height : 1
        )
        sizeInPoints = CGSize(width: size.width / backingScale.width, height: size.height / backingScale.height)
        viewPortSize = vector_uint2(UInt32(size.width), UInt32(size.height))
        setTransform(
            bounds: spineView.computedBounds,
            mode: spineView.mode,
            alignment: spineView.alignment
        )
    }

    func draw(in view: MTKView) {
        guard dataSource?.isPlaying(self) ?? false else {
            lastDraw = CACurrentMediaTime()
            return
        }

        callNeedsUpdate()

        // Tripple Buffering
        // Source: https://developer.apple.com/library/archive/documentation/3DDrawing/Conceptual/MTLBestPracticesGuide/TripleBuffering.html#//apple_ref/doc/uid/TP40016642-CH5-SW1
        bufferingSemaphore.wait()
        currentBufferIndex = (currentBufferIndex + 1) % SpineRenderer.numberOfBuffers

        guard let renderCommands = dataSource?.renderCommands(self),
            let commandBuffer = commandQueue.makeCommandBuffer(),
            let renderPassDescriptor = view.currentRenderPassDescriptor,
            let renderEncoder = commandBuffer.makeRenderCommandEncoder(descriptor: renderPassDescriptor)
        else {
            // this can happen if,
            // - CAMetalLayer is configured with drawable timeout, and CAMetalLayer is run out of Drawable
            // - CAMetalLayer is added to the window with frame size of zero or incorrect layout constraint -> currentRenderPassDescriptor is null
            bufferingSemaphore.signal()
            return
        }

        delegate?.spineRendererWillDraw(self)
        draw(renderCommands: renderCommands, renderEncoder: renderEncoder, in: view)
        delegate?.spineRendererDidDraw(self)

        renderEncoder.endEncoding()
        view.currentDrawable.flatMap {
            commandBuffer.present($0)
        }
        commandBuffer.addCompletedHandler { [bufferingSemaphore] _ in
            bufferingSemaphore.signal()
        }
        commandBuffer.commit()
        if waitUntilCompleted {
            commandBuffer.waitUntilCompleted()
        }
    }

    private func setTransform(bounds: CGRect, mode: SpineContentMode, alignment: SpineAlignment) {
        let x = -bounds.minX - bounds.width / 2.0
        let y = -bounds.minY - bounds.height / 2.0

        var scaleX: CGFloat = 1.0
        var scaleY: CGFloat = 1.0

        switch mode {
        case .fit:
            scaleX = min(sizeInPoints.width / bounds.width, sizeInPoints.height / bounds.height)
            scaleY = scaleX
        case .fill:
            scaleX = max(sizeInPoints.width / bounds.width, sizeInPoints.height / bounds.height)
            scaleY = scaleX
        }

        let offsetX = abs(sizeInPoints.width - bounds.width * scaleX) / 2 * alignment.x
        let offsetY = abs(sizeInPoints.height - bounds.height * scaleY) / 2 * alignment.y

        transform = SpineTransform(
            translation: vector_float2(Float(x), Float(y)),
            scale: vector_float2(Float(scaleX * backingScale.width), Float(scaleY * backingScale.height)),
            offset: vector_float2(Float(offsetX * backingScale.width), Float(offsetY * backingScale.height))
        )

        delegate?.spineRendererDidUpdate(
            self,
            scaleX: scaleX,
            scaleY: scaleY,
            offsetX: x + offsetX / scaleX,
            offsetY: y + offsetY / scaleY,
            size: sizeInPoints
        )
    }

    private func callNeedsUpdate() {
        if lastDraw == 0 {
            lastDraw = CACurrentMediaTime()
        }
        let delta = CACurrentMediaTime() - lastDraw
        delegate?.spineRendererWillUpdate(self)
        delegate?.spineRenderer(self, needsUpdate: delta)
        lastDraw = CACurrentMediaTime()
        delegate?.spineRendererDidUpdate(self)
    }

    private func draw(renderCommands: [RenderCommand], renderEncoder: MTLRenderCommandEncoder, in view: MTKView) {
        let allVertices = renderCommands.map { renderCommand in
            Array(renderCommand.getVertices())
        }
        let vertices = allVertices.flatMap { $0 }
        let verticesSize = MemoryLayout<SpineVertex>.stride * vertices.count

        guard verticesSize > 0 else {
            return
        }

        var vertexBuffer = buffers[currentBufferIndex]
        var vertexBufferSize = vertexBuffer.length

        if vertexBufferSize < verticesSize {
            increaseBuffersSize(to: verticesSize)
            vertexBuffer = buffers[currentBufferIndex]
        }

        renderEncoder.setViewport(
            MTLViewport(
                originX: 0.0,
                originY: 0.0,
                width: Double(viewPortSize.x),
                height: Double(viewPortSize.y),
                znear: 0.0,
                zfar: 1.0
            )
        )

        memcpy(vertexBuffer.contents(), vertices, verticesSize)

        renderEncoder.setVertexBuffer(
            vertexBuffer,
            offset: 0,
            index: Int(SpineVertexInputIndexVertices.rawValue)
        )
        renderEncoder.setVertexBytes(
            &transform,
            length: MemoryLayout.size(ofValue: transform),
            index: Int(SpineVertexInputIndexTransform.rawValue)
        )
        renderEncoder.setVertexBytes(
            &viewPortSize,
            length: MemoryLayout.size(ofValue: viewPortSize),
            index: Int(SpineVertexInputIndexViewportSize.rawValue)
        )

        // Buffer Bindings
        // https://developer.apple.com/library/archive/documentation/3DDrawing/Conceptual/MTLBestPracticesGuide/BufferBindings.html#//apple_ref/doc/uid/TP40016642-CH28-SW3
        var vertexStart = 0
        for (index, renderCommand) in renderCommands.enumerated() {
            let vertices = allVertices[index]
            // Hidden slots are never drawn. spine-cpp's SkeletonRenderer already skips them, this is only a safeguard.
            guard renderCommand.blendMode != .hidden, let pipelineState = getPipelineState(blendMode: renderCommand.blendMode) else {
                vertexStart += vertices.count
                continue
            }
            renderEncoder.setRenderPipelineState(pipelineState)

            // When using spine_atlas_load, texture is actually the atlas page index cast as a pointer
            let textureIndex = Int(bitPattern: renderCommand.texture)
            if textures.indices.contains(textureIndex), samplerStates.indices.contains(textureIndex) {
                renderEncoder.setFragmentTexture(
                    textures[textureIndex],
                    index: Int(SpineTextureIndexBaseColor.rawValue)
                )
                renderEncoder.setFragmentSamplerState(
                    samplerStates[textureIndex],
                    index: Int(SpineSamplerIndexTexture.rawValue)
                )
            }

            renderEncoder.drawPrimitives(
                type: .triangle,
                vertexStart: vertexStart,
                vertexCount: vertices.count
            )
            vertexStart += vertices.count
        }
    }

    private static func minFilter(for textureFilter: SpineTextureFilter, atlasFilter: TextureFilter) -> TextureFilter {
        switch textureFilter {
        case .atlas: return atlasFilter
        case .nearest: return .nearest
        case .linear: return .linear
        }
    }

    private static func magFilter(for textureFilter: SpineTextureFilter, atlasFilter: TextureFilter) -> TextureFilter {
        switch textureFilter {
        case .atlas: return atlasFilter
        case .nearest: return .nearest
        case .linear: return .linear
        }
    }

    private static func usesMipmaps(_ textureFilter: TextureFilter) -> Bool {
        switch textureFilter {
        case .mipMap, .mipMapNearestNearest, .mipMapLinearNearest, .mipMapNearestLinear, .mipMapLinearLinear:
            return true
        default:
            return false
        }
    }

    private static func metalMinFilter(_ textureFilter: TextureFilter) -> MTLSamplerMinMagFilter {
        switch textureFilter {
        case .linear, .mipMap, .mipMapLinearNearest, .mipMapLinearLinear:
            return .linear
        default:
            return .nearest
        }
    }

    private static func metalMagFilter(_ textureFilter: TextureFilter) -> MTLSamplerMinMagFilter {
        switch textureFilter {
        case .linear, .mipMap, .mipMapNearestLinear, .mipMapLinearLinear:
            return .linear
        default:
            return .nearest
        }
    }

    private static func metalMipFilter(_ textureFilter: TextureFilter) -> MTLSamplerMipFilter {
        switch textureFilter {
        case .mipMapNearestNearest, .mipMapLinearNearest:
            return .nearest
        case .mipMap, .mipMapNearestLinear, .mipMapLinearLinear:
            return .linear
        default:
            return .notMipmapped
        }
    }

    private static func metalAddressMode(_ textureWrap: TextureWrap) -> MTLSamplerAddressMode {
        switch textureWrap {
        case .mirroredRepeat: return .mirrorRepeat
        case .clampToEdge: return .clampToEdge
        case .repeat: return .repeat
        }
    }

    /// The pipeline state for a blend mode, or the normal blend mode's for modes Metal's fixed function blending can't draw.
    private func getPipelineState(blendMode: BlendMode) -> MTLRenderPipelineState? {
        pipelineStatesByBlendMode[Int(blendMode.rawValue)] ?? pipelineStatesByBlendMode[Int(BlendMode.normal.rawValue)]
    }

    private func increaseBuffersSize(to size: Int) {
        buffers = (0..<SpineRenderer.numberOfBuffers).map { _ in
            device.makeBuffer(length: size, options: .storageModeShared)!
        }
    }
}

/// The fixed function blend state for a blend mode. Render commands only carry simple blend modes: spine-cpp's SkeletonRenderer
/// replaces special modes with their fallback (`BlendPose.blendFallback`), draws additive with a blend amount of 0 as normal, and
/// skips hidden slots (`Slot.isHidden`). Multiply2, darken, lighten and linear burn need shader support, and exclusion needs
/// premultiplied alpha, so these and any other modes have no blend state and are drawn as normal. Modes other than normal
/// preserve the destination alpha.
private struct SpineBlendState {
    let sourceRGBBlendFactor: MTLBlendFactor
    let sourceAlphaBlendFactor: MTLBlendFactor
    let destinationRGBBlendFactor: MTLBlendFactor
    let destinationAlphaBlendFactor: MTLBlendFactor
    let rgbBlendOperation: MTLBlendOperation

    init(
        _ sourceRGB: MTLBlendFactor, _ destinationRGB: MTLBlendFactor, _ sourceAlpha: MTLBlendFactor,
        _ destinationAlpha: MTLBlendFactor, rgbBlendOperation: MTLBlendOperation = .add
    ) {
        sourceRGBBlendFactor = sourceRGB
        destinationRGBBlendFactor = destinationRGB
        sourceAlphaBlendFactor = sourceAlpha
        destinationAlphaBlendFactor = destinationAlpha
        self.rgbBlendOperation = rgbBlendOperation
    }

    init?(blendMode: BlendMode, premultipliedAlpha pma: Bool) {
        switch blendMode {
        case .normal:
            self.init(pma ? .one : .sourceAlpha, .oneMinusSourceAlpha, .one, .oneMinusSourceAlpha)
        case .additive:
            // additive only needs sourceAlpha multiply if it is not pma
            self.init(pma ? .one : .sourceAlpha, .one, .one, .one)
        case .multiply:
            self.init(.destinationColor, .oneMinusSourceAlpha, .oneMinusSourceAlpha, .oneMinusSourceAlpha)
        case .screen:
            self.init(.one, .oneMinusSourceColor, .oneMinusSourceColor, .oneMinusSourceColor)
        case .subtract:
            self.init(pma ? .one : .sourceAlpha, .one, .zero, .one, rgbBlendOperation: .reverseSubtract)
        case .exclusion:
            guard pma else { return nil }
            self.init(.oneMinusDestinationColor, .oneMinusSourceColor, .zero, .one)
        default:
            return nil
        }
    }
}

extension MTLRenderPipelineColorAttachmentDescriptor {

    fileprivate func apply(_ blendState: SpineBlendState) {
        isBlendingEnabled = true
        rgbBlendOperation = blendState.rgbBlendOperation
        alphaBlendOperation = .add
        sourceRGBBlendFactor = blendState.sourceRGBBlendFactor
        sourceAlphaBlendFactor = blendState.sourceAlphaBlendFactor
        destinationRGBBlendFactor = blendState.destinationRGBBlendFactor
        destinationAlphaBlendFactor = blendState.destinationAlphaBlendFactor
    }
}
