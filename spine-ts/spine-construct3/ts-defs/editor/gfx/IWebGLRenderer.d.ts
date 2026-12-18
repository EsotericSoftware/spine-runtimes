// Note types like TextureCreateOptions are taken from the runtime type
// definitions as they match the same types used by the editor

interface CreateMeshDataOptions {
	debugLabel?: string;
}

declare namespace SDK.Gfx {
	class IWebGLRenderer {
		SetAlphaBlend(): void;
		SetBlendMode(blendMode: BlendModeParameter): void;
		
		SetColorFillMode(): void;
		SetTextureFillMode(): void;
		SetSmoothLineFillMode(): void;

		SetColor(color: SDK.Color): void;
		SetColorRgba(r: number, g: number, b: number, a: number): void;
		SetOpacity(opacity: number): void;
		ResetColor(): void;

		SetCurrentZ(z: number): void;
		GetCurrentZ(): number;

		SetCullFaceMode(m: RendererCullFaceMode): void;
		GetCullFaceMode(): RendererCullFaceMode;
		SetFrontFaceWinding(m: RendererFrontFaceWinding): void;
		GetFrontFaceWinding(): RendererFrontFaceWinding;

		SetAlphaTestEnabled(e: boolean): void;
		IsAlphaTestEnabled(): boolean;
		SetAlphaThreshold(threshold: number): void;
		GetAlphaThreshold(): number;

		Set3DLightingEnabled(e: boolean): void;
		Is3DLightingEnabled(): boolean;

		SetScissorRect(x: number, y: number, w: number, h: number): void;
		RemoveScissorRect(): void;

		Rect(r: SDK.Rect): void;
		Rect2(left: number, top: number, right: number, bottom: number): void;

		Quad(q: SDK.Quad): void;
		Quad2(tlx: number, tly: number, trx: number, try_: number, brx: number, bry: number, blx: number, bly: number): void;
		Quad3(q: SDK.Quad, r: SDK.Rect): void;
		Quad4(q: SDK.Quad, uv: SDK.Quad): void;
		Quad3D(tlx: number, tly: number, tlz: number, trx: number, try_: number, trz: number, brx: number, bry: number, brz: number, blx: number, bly: number, blz: number, r: SDK.Rect): void;
		Quad3D2(tlx: number, tly: number, tlz: number, trx: number, try_: number, trz: number, brx: number, bry: number, brz: number, blx: number, bly: number, blz: number, uv: SDK.Quad): void;

		DrawMesh(posArr: Float32Array, uvArr: Float32Array, indexArr: Uint16Array, colorArr?: Float32Array, normalArr?: Float32Array): void;
		CreateMeshData(vertexCount: number, indexCount: number, opts?: CreateMeshDataOptions): SDK.Gfx.IMeshData;
		DrawMeshData(meshData: SDK.Gfx.IMeshData, indexOffset?: number, indexCount?: number): void;

		ConvexPoly(pts: number[]): void;
		Line(x1: number, y1: number, x2: number, y2: number): void;
		TexturedLine(x1: number, y1: number, x2: number, y2: number, u: number, v: number): void;

		LineRect(left: number, top: number, right: number, bottom: number): void;
		LineRect2(r: SDK.Rect): void;
		LineQuad(q: SDK.Quad): void;

		PushLineWidth(w: number): void;
		PopLineWidth(): void;
		PushLineCap(type: RendererLineCapMode): void;
		PopLineCap(): void;

		SetTexture(tex: SDK.Gfx.IWebGLTexture, sampling?: SamplingModeOrAutoType): void;
		CreateDynamicTexture(width: number, height: number, opts?: TextureCreateOptions): SDK.Gfx.IWebGLTexture;
		UpdateTexture(data: TextureUpdateDataType, tex: SDK.Gfx.IWebGLTexture, opts?: TextureUpdateOptions): void;
		DeleteTexture(tex: SDK.Gfx.IWebGLTexture): void;

		CreateRendererText(): SDK.Gfx.IWebGLText;
	}
}