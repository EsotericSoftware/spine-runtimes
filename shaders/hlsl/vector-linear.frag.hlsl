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

cbuffer Uniforms : register(b0) {
    row_major float4x4 _2029_u_projection : packoffset(c0);
    float4 _2029_u_viewport : packoffset(c4);
    float4 _2029_u_clipMap : packoffset(c5);
    float4 _2029_u_textureMap : packoffset(c6);
    float4 _2029_u_flags : packoffset(c7);
};

Texture2D<float4> u_data : register(t1);
SamplerState _u_data_sampler : register(s1);
Texture2D<float4> u_paint : register(t2);
SamplerState _u_paint_sampler : register(s2);
Texture2D<float4> u_feather : register(t4);
SamplerState _u_feather_sampler : register(s4);
Texture2D<float4> u_clip : register(t3);
SamplerState _u_clip_sampler : register(s3);

static float4 gl_FragCoord;
static float3 v_position;
static float2 v_local;
static float v_slab;
static float4 fragColor;

struct SPIRV_Cross_Input {
    float2 v_local : TEXCOORD0;
    float3 v_position : TEXCOORD1;
    nointerpolation float v_slab : TEXCOORD2;
    float4 gl_FragCoord : SV_Position;
};

struct SPIRV_Cross_Output {
    float4 fragColor : SV_Target0;
};

float mod(float x, float y) {
    return x - y * floor(x / y);
}

float2 mod(float2 x, float2 y) {
    return x - y * floor(x / y);
}

float3 mod(float3 x, float3 y) {
    return x - y * floor(x / y);
}

float4 mod(float4 x, float4 y) {
    return x - y * floor(x / y);
}

float4 fetch(float texel) {
    int t = int(texel);
    return u_data.Load(int3(int2(t & 255, t >> 8), 0));
}

float3 spineLinear(float3 c) {
    return c * ((c * ((c * 0.305306017398834228515625f) + 0.6821711063385009765625f.xxx)) + 0.01252287812530994415283203125f.xxx);
}

float3 spineLinearPma(float3 rgb, float alpha) {
    float3 _320;
    if (alpha > 0.0f) {
        float3 param = min(rgb / alpha.xxx, 1.0f.xxx);
        _320 = spineLinear(param) * alpha;
    }
    else {
        float3 param_1 = rgb;
        _320 = spineLinear(param_1);
    }
    return _320;
}

float lightRecord(inout float4 color) {
    float additive = floor(color.w * 0.5f);
    color.w -= (additive * 2.0f);
    float3 param = color.xyz;
    float param_1 = color.w;
    float3 _394 = spineLinearPma(param, param_1);
    color.x = _394.x;
    color.y = _394.y;
    color.z = _394.z;
    return 1.0f - (additive * 0.0039215688593685626983642578125f);
}

float2 window() {
    return ((v_position.xy / v_position.z.xx) * _2029_u_viewport.zw) + _2029_u_viewport.xy;
}

float4 sample0(Texture2D<float4> s, SamplerState _s_sampler, float2 uv) {
    return s.SampleLevel(_s_sampler, uv, 0.0f);
}

float clipSample(float record) {
    if (record >= 0.0f) {
        float param = record;
        float4 mapping = fetch(param);
        float2 param_1 = (window() * mapping.xy) + mapping.zw;
        return sample0(u_clip, _u_clip_sampler, param_1).x;
    }
    if (_2029_u_flags.w != 0.0f) {
        float2 param_2 = (window() * _2029_u_clipMap.xy) + _2029_u_clipMap.zw;
        return sample0(u_clip, _u_clip_sampler, param_2).x;
    }
    return 1.0f;
}

float4 featherColor(float4 slab) {
    float param = slab.x;
    float4 mapping = fetch(param);
    float param_1 = slab.x + 2.0f;
    float4 color = fetch(param_1);
    float4 param_2 = color;
    float _2865 = lightRecord(param_2);
    color = param_2;
    float keep = _2865;
    color.w *= keep;
    float2 param_3 = (window() * mapping.xy) + mapping.zw;
    float param_4 = slab.z;
    return color * (sample0(u_feather, _u_feather_sampler, param_3).x * clipSample(param_4));
}

float endCrossings(float y1, float y3) {
    return float(y3 < 0.0f) - float(y1 < 0.0f);
}

float2 rootCode(float y1, float y2, float y3) {
    int code = 11892 >> ((int(y1 < 0.0f) | ((y2 < 0.0f) ? 2 : 0)) | ((y3 < 0.0f) ? 4 : 0));
    return float2(float((code & 1) != 0), float((code & 256) != 0));
}

float2 rootsX(float2 p1, float2 p2, float2 p3) {
    float2 a = (p1 - (p2 * 2.0f)) + p3;
    float2 b = p1 - p2;
    float2 t;
    if (abs(a.y) < (0.0040000001899898052215576171875f * (abs(b.y) + abs(b.y - a.y)))) {
        if ((p1.y < 0.0f) == (p3.y < 0.0f)) {
            return (-1000000000.0f).xx;
        }
        t = (p1.y / (p1.y - p3.y)).xx;
    }
    else {
        float discriminant = (b.y * b.y) - (a.y * p1.y);
        if (discriminant <= 0.0f) {
            t = (b.y / a.y).xx;
        }
        else {
            float root = sqrt(discriminant);
            float _769;
            if (b.y < 0.0f) {
                _769 = -root;
            }
            else {
                _769 = root;
            }
            float q = b.y + _769;
            float2 _781;
            if (b.y < 0.0f) {
                _781 = float2(q / a.y, p1.y / q);
            }
            else {
                _781 = float2(p1.y / q, q / a.y);
            }
            t = _781;
        }
    }
    return (((t * a.x) - (b.x * 2.0f).xx) * t) + p1.x.xx;
}

void blurTap(float2 a, float2 b, float2 c, float y, float interval, float invRadius, inout float winding) {
    float param = a.y - y;
    float param_1 = b.y - y;
    float param_2 = c.y - y;
    float2 code = rootCode(param, param_1, param_2);
    if ((code.x + code.y) == 0.0f) {
        return;
    }
    float u = y * invRadius;
    float weight = (1.0f - (u * u)) * ((0.375f * interval) * invRadius);
    float2 param_3 = float2(a.x, a.y - y);
    float2 param_4 = float2(b.x, b.y - y);
    float2 param_5 = float2(c.x, c.y - y);
    float2 x = rootsX(param_3, param_4, param_5) * invRadius;
    if (code.x > 0.0f) {
        winding += (weight * smoothstep(-1.0f, 1.0f, x.x));
    }
    if (code.y > 0.0f) {
        winding -= (weight * smoothstep(-1.0f, 1.0f, x.y));
    }
}

void blurSegment(float2 a, float2 b, float2 c, float xSpan, float radius, float invRadius, inout float winding) {
    float yMin = min(a.y, c.y);
    float yMax = max(a.y, c.y);
    float curve = (a.y - (2.0f * b.y)) + c.y;
    float _1069;
    if (curve != 0.0f) {
        _1069 = (a.y - b.y) / curve;
    }
    else {
        _1069 = 0.0f;
    }
    float tExtremum = _1069;
    float _1087;
    if ((tExtremum > 0.0f) && (tExtremum < 1.0f)) {
        _1087 = (((curve * tExtremum) + (2.0f * (b.y - a.y))) * tExtremum) + a.y;
    }
    else {
        _1087 = yMax;
    }
    float yExtremum = _1087;
    float ySpan = yMax - yMin;
    float spans = 2.0f;
    if (true) {
        spans = clamp(ceil((((xSpan * min(ySpan, 2.0f * radius)) / max(ySpan, 9.9999996826552253889678874634872e-21f)) * 0.5f) * invRadius), 2.0f, 3.0f);
    }
    float spanLo = max(yMin, -radius);
    float interval = (min(yMax, radius) - spanLo) / spans;
    if (interval > 0.0f) {
        for (int i = 0; i < 3; i++) {
            bool _1161;
            if (true) {
                _1161 = float(i) >= spans;
            }
            else {
                _1161 = true;
            }
            if (_1161) {
                break;
            }
            float y = spanLo + (interval * float(i));
            float2 param = a;
            float2 param_1 = b;
            float2 param_2 = c;
            float param_3 = y + (interval * 0.21132485568523406982421875f);
            float param_4 = interval;
            float param_5 = invRadius;
            float param_6 = winding;
            blurTap(param, param_1, param_2, param_3, param_4, param_5, param_6);
            winding = param_6;
            float2 param_7 = a;
            float2 param_8 = b;
            float2 param_9 = c;
            float param_10 = y + (interval * 0.788675129413604736328125f);
            float param_11 = interval;
            float param_12 = invRadius;
            float param_13 = winding;
            blurTap(param_7, param_8, param_9, param_10, param_11, param_12, param_13);
            winding = param_13;
        }
    }
    float tipLo = max(min(yExtremum, yMax), -radius);
    float tip = min(max(yExtremum, yMin), radius) - tipLo;
    if (tip > 0.0f) {
        float2 param_14 = a;
        float2 param_15 = b;
        float2 param_16 = c;
        float param_17 = tipLo + (tip * 0.21132485568523406982421875f);
        float param_18 = tip;
        float param_19 = invRadius;
        float param_20 = winding;
        blurTap(param_14, param_15, param_16, param_17, param_18, param_19, param_20);
        winding = param_20;
        float2 param_21 = a;
        float2 param_22 = b;
        float2 param_23 = c;
        float param_24 = tipLo + (tip * 0.788675129413604736328125f);
        float param_25 = tip;
        float param_26 = invRadius;
        float param_27 = winding;
        blurTap(param_21, param_22, param_23, param_24, param_25, param_26, param_27);
        winding = param_27;
    }
}

float det(float2 a, float2 b) {
    return (a.x * b.y) - (b.x * a.y);
}

void nearest(float2 b0, float2 b1, float2 b2, inout float dist2, inout float2 near) {
    float2 leg = b1 - b0;
    float2 chord = b2 - b0;
    float chord2 = dot(chord, chord);
    float2 param = b0;
    float2 param_1 = b2;
    float a = det(param, param_1);
    float2 param_2 = b1;
    float2 param_3 = b0;
    float b = 2.0f * det(param_2, param_3);
    float2 param_4 = b2;
    float2 param_5 = b1;
    float d = 2.0f * det(param_4, param_5);
    float s = ((2.0f * a) + b) + d;
    float t;
    if ((s * s) <= ((0.039999999105930328369140625f * chord2) * chord2)) {
        float _506;
        if (chord2 > 0.0f) {
            _506 = 1.0f / chord2;
        }
        else {
            _506 = 0.0f;
        }
        float invChord2 = _506;
        float u = clamp((-dot(b0, chord)) * invChord2, 0.0f, 1.0f);
        float lambda = dot(leg, chord) * invChord2;
        t = clamp(u / max(lambda + sqrt(max((lambda * lambda) + ((1.0f - (2.0f * lambda)) * u), 0.0f)), 9.9999996826552253889678874634872e-21f), 0.0f, 1.0f);
    }
    else {
        float2 gradient = ((((b2 - b1) * b) + (leg * d)) + (chord * a)) * 2.0f;
        gradient = float2(gradient.y, -gradient.x);
        float gradient2 = dot(gradient, gradient);
        if (gradient2 < (((9.9999999747524270787835121154785e-07f * s) * s) * chord2)) {
            t = (dot(b0, b0) < dot(b2, b2)) ? 0.0f : 1.0f;
        }
        else {
            float2 b0p = b0 + ((gradient * ((b * d) - (a * a))) / gradient2.xx);
            float2 param_6 = b0p;
            float2 param_7 = chord;
            float2 param_8 = leg;
            float2 param_9 = b0p;
            t = clamp((det(param_6, param_7) + (2.0f * det(param_8, param_9))) / s, 0.0f, 1.0f);
        }
    }
    float2 v = b0 + (((leg * 2.0f) + ((chord - (leg * 2.0f)) * t)) * t);
    float d2 = dot(v, v);
    if (d2 < dist2) {
        dist2 = d2;
        near = v;
    }
}

void crossings(float2 a, float2 b, float2 c, float invAaX, inout float winding, inout float crossWeight) {
    float param = a.y;
    float param_1 = b.y;
    float param_2 = c.y;
    float2 code = rootCode(param, param_1, param_2);
    if ((code.x + code.y) == 0.0f) {
        return;
    }
    float2 param_3 = a;
    float2 param_4 = b;
    float2 param_5 = c;
    float2 x = rootsX(param_3, param_4, param_5) * invAaX;
    if (code.x > 0.0f) {
        winding += clamp(x.x + 0.5f, 0.0f, 1.0f);
        if (true) {
            crossWeight = max(crossWeight, clamp(1.0f - (abs(x.x) * 2.0f), 0.0f, 1.0f));
        }
    }
    if (code.y > 0.0f) {
        winding -= clamp(x.y + 0.5f, 0.0f, 1.0f);
        if (true) {
            crossWeight = max(crossWeight, clamp(1.0f - (abs(x.y) * 2.0f), 0.0f, 1.0f));
        }
    }
}

float crispAlpha(float winding, float crossWeight, float dist2, float2 near, float2 dpdx, float2 dpdy, float aaScale) {
    float cover = abs(winding);
    if (cover >= 1.0f) {
        return 1.0f;
    }
    if (false) {
        return cover;
    }
    float invDist = rsqrt(max(dist2, 1.0000000031710768509710513471353e-30f));
    float dist = dist2 * invDist;
    float aa = max(((abs(dot(near, dpdx)) + abs(dot(near, dpdy))) * invDist) * aaScale, 9.9999996826552253889678874634872e-21f);
    float _933;
    if (cover > 0.5f) {
        _933 = -dist;
    }
    else {
        _933 = dist;
    }
    return lerp(clamp(0.5f - (_933 / aa), 0.0f, 1.0f), cover, crossWeight);
}

float coverage(inout float4 slab, float slabTexel, bool gap, float2 p, float2 shapeShift, float2 dpdx, float2 dpdy, float aaScale, float4 feather) {
    float2 footprint = abs(dpdx) + abs(dpdy);
    float footprintMax = max(footprint.x, footprint.y);
    float aa = max(footprintMax * aaScale, 9.9999996826552253889678874634872e-21f);
    float invAaX = 1.0f / max(footprint.x * aaScale, 9.9999996826552253889678874634872e-21f);
    float radius = 0.0f;
    float invRadius = 0.0f;
    float innerFade = 1.0f;
    bool inner = false;
    bool innerBlend = false;
    bool blur = false;
    if (feather.x >= 0.0f) {
        radius = max(feather.x, aa * 0.5f);
        invRadius = 1.0f / radius;
        inner = feather.w > 0.5f;
        if (inner) {
            blur = feather.x > 0.0f;
            if (blur) {
                innerFade = min(feather.x / max(footprintMax, 9.9999996826552253889678874634872e-21f), 1.0f);
                bool _1332 = innerFade < 1.0f;
                bool _1345;
                if (_1332) {
                    bool _1337 = feather.y != 0.0f;
                    bool _1344;
                    if (!_1337) {
                        _1344 = feather.z != 0.0f;
                    }
                    else {
                        _1344 = _1337;
                    }
                    _1345 = _1344;
                }
                else {
                    _1345 = _1332;
                }
                innerBlend = _1345;
            }
        }
        else {
            blur = feather.x > (min(footprint.x, footprint.y) * 0.5f);
        }
    }
    bool crisp = (!blur) || innerBlend;
    float _1366;
    if (inner) {
        _1366 = abs(shapeShift.x);
    }
    else {
        _1366 = 0.0f;
    }
    float window_1 = (aa + radius) + _1366;
    if (gap) {
        float lo = min(slab.x, slab.y) - p.x;
        float hi = max(slab.x, slab.y) - p.x;
        bool _1403 = (lo < (-window_1)) && (hi > window_1);
        bool _1416;
        if (_1403) {
            bool _1407 = !blur;
            bool _1415;
            if (!_1407) {
                _1415 = radius == feather.x;
            }
            else {
                _1415 = _1407;
            }
            _1416 = _1415;
        }
        else {
            _1416 = _1403;
        }
        if (_1416) {
            return float(slab.x < slab.y);
        }
        float param = slabTexel - 1.0f;
        float2 _1430 = fetch(param).xy;
        slab.x = _1430.x;
        slab.y = _1430.y;
    }
    float dist2 = 100000002004087734272.0f;
    float winding = 0.0f;
    float crossWeight = 0.0f;
    float blurWinding = 0.0f;
    float shapeDist2 = 100000002004087734272.0f;
    float shapeWinding = 0.0f;
    float shapeCrossWeight = 0.0f;
    float2 near = 0.0f.xx;
    float2 shapeNear = 0.0f.xx;
    int count = int(slab.y);
    float indexTexel = slab.x;
    for (int i = 0; i < 256; i += 4) {
        if (i >= count) {
            break;
        }
        float param_1 = indexTexel;
        float4 _indices = fetch(param_1);
        indexTexel += 1.0f;
        for (int lane = 0; lane < 4; lane++) {
            if ((i + lane) >= count) {
                break;
            }
            float segment = slab.x - _indices.x;
            _indices = _indices.yzwx;
            float param_2 = segment;
            float4 ends = fetch(param_2);
            float ay = ends.x - p.y;
            float cy = ends.y - p.y;
            float xLo = ends.z - p.x;
            if (xLo > window_1) {
                if (blur) {
                    blurWinding += (smoothstep(-1.0f, 1.0f, ay * invRadius) - smoothstep(-1.0f, 1.0f, cy * invRadius));
                }
                if (crisp) {
                    float param_3 = ay;
                    float param_4 = cy;
                    winding += endCrossings(param_3, param_4);
                }
                if (inner) {
                    float param_5 = ay + shapeShift.y;
                    float param_6 = cy + shapeShift.y;
                    shapeWinding += endCrossings(param_5, param_6);
                }
                continue;
            }
            float xHi = ends.w - p.x;
            if (xHi < (-window_1)) {
                continue;
            }
            float param_7 = segment + 1.0f;
            float4 xs = fetch(param_7);
            float2 a = float2(xs.x - p.x, ay);
            float2 b = float2(xs.y - p.x, xs.w - p.y);
            float2 c = float2(xs.z - p.x, cy);
            if (blur) {
                float2 param_8 = a;
                float2 param_9 = b;
                float2 param_10 = c;
                float param_11 = xHi - xLo;
                float param_12 = radius;
                float param_13 = invRadius;
                float param_14 = blurWinding;
                blurSegment(param_8, param_9, param_10, param_11, param_12, param_13, param_14);
                blurWinding = param_14;
            }
            bool _1639;
            if (crisp) {
                _1639 = xHi >= (-aa);
            }
            else {
                _1639 = crisp;
            }
            if (_1639) {
                if (true) {
                    float dx = max(max(xLo, -xHi), 0.0f);
                    if ((dx * dx) < dist2) {
                        float2 param_15 = a;
                        float2 param_16 = b;
                        float2 param_17 = c;
                        float param_18 = dist2;
                        float2 param_19 = near;
                        nearest(param_15, param_16, param_17, param_18, param_19);
                        dist2 = param_18;
                        near = param_19;
                    }
                }
                float2 param_20 = a;
                float2 param_21 = b;
                float2 param_22 = c;
                float param_23 = invAaX;
                float param_24 = winding;
                float param_25 = crossWeight;
                crossings(param_20, param_21, param_22, param_23, param_24, param_25);
                winding = param_24;
                crossWeight = param_25;
            }
            if (inner) {
                float2 sa = a + shapeShift;
                float2 sb = b + shapeShift;
                float2 sc = c + shapeShift;
                float shapeLo = xLo + shapeShift.x;
                float shapeHi = xHi + shapeShift.x;
                if (shapeLo > aa) {
                    float param_26 = sa.y;
                    float param_27 = sc.y;
                    shapeWinding += endCrossings(param_26, param_27);
                }
                else {
                    if (shapeHi >= (-aa)) {
                        if (true) {
                            float shapeDx = max(max(shapeLo, -shapeHi), 0.0f);
                            if ((shapeDx * shapeDx) < shapeDist2) {
                                float2 param_28 = sa;
                                float2 param_29 = sb;
                                float2 param_30 = sc;
                                float param_31 = shapeDist2;
                                float2 param_32 = shapeNear;
                                nearest(param_28, param_29, param_30, param_31, param_32);
                                shapeDist2 = param_31;
                                shapeNear = param_32;
                            }
                        }
                        float2 param_33 = sa;
                        float2 param_34 = sb;
                        float2 param_35 = sc;
                        float param_36 = invAaX;
                        float param_37 = shapeWinding;
                        float param_38 = shapeCrossWeight;
                        crossings(param_33, param_34, param_35, param_36, param_37, param_38);
                        shapeWinding = param_37;
                        shapeCrossWeight = param_38;
                    }
                }
            }
        }
    }
    float _1780;
    if (crisp) {
        float param_39 = winding;
        float param_40 = crossWeight;
        float param_41 = dist2;
        float2 param_42 = near;
        float2 param_43 = dpdx;
        float2 param_44 = dpdy;
        float param_45 = aaScale;
        _1780 = crispAlpha(param_39, param_40, param_41, param_42, param_43, param_44, param_45);
    }
    else {
        _1780 = 0.0f;
    }
    float fillAlpha = _1780;
    float _1802;
    if (blur) {
        _1802 = min(abs(blurWinding), 1.0f);
    }
    else {
        _1802 = fillAlpha;
    }
    float alpha = _1802;
    if (!inner) {
        return alpha;
    }
    float param_46 = shapeWinding;
    float param_47 = shapeCrossWeight;
    float param_48 = shapeDist2;
    float2 param_49 = shapeNear;
    float2 param_50 = dpdx;
    float2 param_51 = dpdy;
    float param_52 = aaScale;
    float shapeAlpha = crispAlpha(param_46, param_47, param_48, param_49, param_50, param_51, param_52);
    float crispInner = max(shapeAlpha - fillAlpha, 0.0f);
    if (!blur) {
        return crispInner;
    }
    float shadow = (1.0f - alpha) * shapeAlpha;
    float _1850;
    if (innerBlend) {
        _1850 = lerp(crispInner, shadow, innerFade);
    }
    else {
        _1850 = shadow * innerFade;
    }
    return _1850;
}

float tileNone(float t, float fw) {
    if (fw <= 0.0f) {
        return 0.0f;
    }
    float h = fw * 0.5f;
    float cover = clamp((min(t + h, 1.0f) - max(t - h, 0.0f)) / fw, 0.0f, 1.0f);
    float _1909;
    if (true) {
        _1909 = cover;
    }
    else {
        _1909 = step(0.5f, cover);
    }
    return _1909;
}

float tileNoneRadial(float t, float fw, float offset) {
    if (fw <= 0.0f) {
        return 0.0f;
    }
    float lo = t - (fw * 0.5f);
    float hi = t + (fw * 0.5f);
    float hole = (-2.0f) * offset;
    float cover = clamp((max(min(hi, 1.0f) - max(lo, hole - 1.0f), 0.0f) - max(min(hi, 0.0f) - max(lo, hole), 0.0f)) / fw, 0.0f, 1.0f);
    float _1958;
    if (true) {
        _1958 = cover;
    }
    else {
        _1958 = step(0.5f, cover);
    }
    return _1958;
}

float atan2Turns(float y, float x) {
    float ax = abs(x);
    float ay = abs(y);
    float z = min(ax, ay) / max(max(ax, ay), 9.9999996826552253889678874634872e-21f);
    float a = (0.16846226155757904052734375f - (0.0434622503817081451416015625f * z)) * z;
    if (ay > ax) {
        a = 0.25f - a;
    }
    if (x < 0.0f) {
        a = 0.5f - a;
    }
    float _2007;
    if (y < 0.0f) {
        _2007 = -a;
    }
    else {
        _2007 = a;
    }
    return _2007;
}

float tile(float t, float mode) {
    if (mode == 2.0f) {
        return abs(t - (2.0f * floor((t * 0.5f) + 0.5f)));
    }
    if (mode == 1.0f) {
        return frac(t);
    }
    return clamp(t, 0.0f, 1.0f);
}

float4 ramp(float t, float colors, float transitions) {
    float param = colors;
    float4 color = fetch(param);
    int n = int(transitions);
    float stop = colors + 1.0f;
    for (int i = 0; i < 15; i++) {
        if (i >= n) {
            break;
        }
        float param_1 = stop;
        float4 s = fetch(param_1);
        if (t <= s.x) {
            break;
        }
        float param_2 = stop + 1.0f;
        color += (fetch(param_2) * min((t - s.x) * s.y, 1.0f));
        stop += 2.0f;
    }
    float3 param_3 = color.xyz;
    float param_4 = color.w;
    float3 _2102 = spineLinearPma(param_3, param_4);
    color.x = _2102.x;
    color.y = _2102.y;
    color.z = _2102.z;
    return color;
}

float4 paintSample(float2 uv, float2 uvdx, float2 uvdy) {
    return u_paint.SampleGrad(_u_paint_sampler, uv, uvdx, uvdy);
}

float4 sampled(float record, float4 r0, float4 r1, float2 p, float2 dpdx, float2 dpdy) {
    float param = record + 2.0f;
    float4 r2 = fetch(param);
    float type = r1.y;
    float2 _2124;
    if (type == 6.0f) {
        _2124 = window();
    }
    else {
        _2124 = p;
    }
    float2 at = _2124;
    float tiles = mod(r1.x, 16.0f);
    float tileY = floor(tiles * 0.25f);
    float tileX = tiles - (tileY * 4.0f);
    float2 st = float2(dot(r0.xy, at) + r2.z, dot(r0.zw, at) + r2.w);
    float param_1 = st.x;
    float param_2 = tileX;
    float param_3 = st.y;
    float param_4 = tileY;
    float2 uv = r1.zw + (float2(tile(param_1, param_2), tile(param_3, param_4)) * r2.xy);
    if (type >= 5.0f) {
        float2 param_5 = uv;
        return abs((r1.x * 0.0625f) - sample0(u_feather, _u_feather_sampler, param_5).x).xxxx;
    }
    float2 stdx = float2(dot(r0.xy, dpdx), dot(r0.zw, dpdx));
    float2 stdy = float2(dot(r0.xy, dpdy), dot(r0.zw, dpdy));
    float2 param_6 = uv;
    float2 param_7 = stdx * r2.xy;
    float2 param_8 = stdy * r2.xy;
    float4 color = paintSample(param_6, param_7, param_8);
    if (_2029_u_flags.x == 2.0f) {
        float _2240 = color.w;
        float4 _2241 = color;
        float3 _2243 = _2241.xyz * _2240;
        color.x = _2243.x;
        color.y = _2243.y;
        color.z = _2243.z;
    }
    if (tileX == 3.0f) {
        float param_9 = st.x;
        float param_10 = abs(stdx.x) + abs(stdy.x);
        color *= tileNone(param_9, param_10);
    }
    if (tileY == 3.0f) {
        float param_11 = st.y;
        float param_12 = abs(stdx.y) + abs(stdy.y);
        color *= tileNone(param_11, param_12);
    }
    return color;
}

float4 paint(inout float record, float2 p, float2 dpdx, float2 dpdy, inout bool gradient) {
    float param = record;
    float4 r0 = fetch(param);
    float param_1 = record + 1.0f;
    float4 r1 = fetch(param_1);
    float4 color = 1.0f.xxxx;
    float type = r1.y;
    if (type < 4.0f) {
        gradient = true;
        float colors = record + 2.0f;
        float cover = 1.0f;
        bool none = r1.z == 3.0f;
        float t;
        if (type == 0.0f) {
            t = dot(p - r0.xy, r0.zw);
            if (none) {
                float param_2 = t;
                float param_3 = abs(dot(r0.zw, dpdx)) + abs(dot(r0.zw, dpdy));
                cover = tileNone(param_2, param_3);
            }
        }
        else {
            if (type == 1.0f) {
                float2 d = p - r0.xy;
                t = (length(d) * r0.z) - r0.w;
                if (none) {
                    float d2 = dot(d, d);
                    float2 _2373;
                    if (d2 > 0.0f) {
                        _2373 = d * (r0.z * rsqrt(d2));
                    }
                    else {
                        _2373 = float2(r0.z, 0.0f);
                    }
                    float2 dt = _2373;
                    float param_4 = t;
                    float param_5 = abs(dot(dt, dpdx)) + abs(dot(dt, dpdy));
                    float param_6 = r0.w;
                    cover = tileNoneRadial(param_4, param_5, param_6);
                }
            }
            else {
                if (type == 3.0f) {
                    float2 d_1 = p - r0.xy;
                    float2 param_7 = r0.zw;
                    float2 param_8 = d_1;
                    float param_9 = det(param_7, param_8);
                    float param_10 = dot(r0.zw, d_1);
                    t = frac(atan2Turns(param_9, param_10));
                }
                else {
                    float param_11 = colors;
                    float4 focal = fetch(param_11);
                    colors += 1.0f;
                    float2 d_2 = (p - r0.xy) * r0.z;
                    float de = dot(d_2, focal.xy);
                    float root = sqrt((de * de) + (dot(d_2, d_2) * focal.w));
                    t = ((root - de) * focal.z) - r0.w;
                    if (none) {
                        float2 dt_1 = ((((focal.xy * de) + (d_2 * focal.w)) / max(root, 9.9999996826552253889678874634872e-21f).xx) - focal.xy) * (focal.z * r0.z);
                        float param_12 = t;
                        float param_13 = abs(dot(dt_1, dpdx)) + abs(dot(dt_1, dpdy));
                        float param_14 = r0.w;
                        cover = tileNoneRadial(param_12, param_13, param_14);
                    }
                }
            }
        }
        float param_15 = t;
        float param_16 = r1.z;
        float param_17 = tile(param_15, param_16);
        float param_18 = colors;
        float param_19 = r1.x;
        color = ramp(param_17, param_18, param_19) * cover;
        if (r1.w == 0.0f) {
            return color;
        }
        record += r1.w;
        float param_20 = record;
        r0 = fetch(param_20);
        float param_21 = record + 1.0f;
        r1 = fetch(param_21);
    }
    float param_22 = record;
    float4 param_23 = r0;
    float4 param_24 = r1;
    float2 param_25 = p;
    float2 param_26 = dpdx;
    float2 param_27 = dpdy;
    color *= sampled(param_22, param_23, param_24, param_25, param_26, param_27);
    bool _2561 = r1.y == 4.0f;
    bool _2567;
    if (_2561) {
        _2567 = r1.x >= 16.0f;
    }
    else {
        _2567 = _2561;
    }
    if (_2567) {
        record += floor(r1.x * 0.0625f);
        float param_28 = record;
        float param_29 = record + 1.0f;
        float param_30 = record;
        float4 param_31 = fetch(param_28);
        float4 param_32 = fetch(param_29);
        float2 param_33 = p;
        float2 param_34 = dpdx;
        float2 param_35 = dpdy;
        color *= sampled(param_30, param_31, param_32, param_33, param_34, param_35);
    }
    return color;
}

float dither(float2 p) {
    return frac(52.98291778564453125f * frac(dot(p, float2(0.067110560834407806396484375f, 0.005837149918079376220703125f)))) - 0.5f;
}

float4 shapeColor(float4 slab, float slabTexel, bool gap, float2 dpdx, float2 dpdy, inout bool covered, inout bool gradient, out float polygonRecord) {
    float paintRecord = -1.0f;
    float featherRecord = -1.0f;
    float aaScale = 1.0f;
    bool dark = false;
    gradient = false;
    polygonRecord = -1.0f;
    if (slab.w >= 0.0f) {
        if (slab.w <= 1.0f) {
            aaScale = slab.w;
        }
        else {
            paintRecord = slab.w - 2.0f;
        }
    }
    else {
        if (slab.w <= (-2.0f)) {
            featherRecord = (-slab.w) - 2.0f;
        }
        else {
            float param = slab.z + 1.0f;
            float4 appearance = fetch(param);
            paintRecord = appearance.x;
            featherRecord = appearance.y;
            aaScale = appearance.z;
            float polygonBits = floor(appearance.w * 0.5f);
            dark = (appearance.w - (polygonBits * 2.0f)) > 0.5f;
            polygonRecord = polygonBits - 1.0f;
        }
    }
    float4 _2950;
    if (featherRecord >= 0.0f) {
        float param_1 = featherRecord;
        _2950 = fetch(param_1);
    }
    else {
        _2950 = float4(-1.0f, 0.0f, 0.0f, 0.0f);
    }
    float4 feather = _2950;
    float2 p = v_local - feather.yz;
    float4 param_2 = slab;
    float param_3 = slabTexel;
    bool param_4 = gap;
    float2 param_5 = p;
    float2 param_6 = p - v_local;
    float2 param_7 = dpdx;
    float2 param_8 = dpdy;
    float param_9 = aaScale;
    float4 param_10 = feather;
    float _2987 = coverage(param_2, param_3, param_4, param_5, param_6, param_7, param_8, param_9, param_10);
    float alpha = _2987;
    covered = alpha > 0.0f;
    if (!covered) {
        return 0.0f.xxxx;
    }
    float param_11 = slab.z;
    float4 color = fetch(param_11);
    float4 param_12 = color;
    float _3004 = lightRecord(param_12);
    color = param_12;
    float keep = _3004;
    float4 _3009;
    if (paintRecord >= 0.0f) {
        float param_13 = paintRecord;
        float2 param_14 = p;
        float2 param_15 = dpdx;
        float2 param_16 = dpdy;
        bool param_17 = gradient;
        float4 _3022 = paint(param_13, param_14, param_15, param_16, param_17);
        gradient = param_17;
        _3009 = _3022;
    }
    else {
        _3009 = 1.0f.xxxx;
    }
    float4 paintColor = _3009;
    if (dark) {
        float param_18 = slab.z + 2.0f;
        float4 darkColor = fetch(param_18);
        float param_19 = slab.z + 3.0f;
        float4 style = fetch(param_19);
        float3 param_20 = darkColor.xyz;
        float param_21 = color.w;
        float3 _3047 = spineLinearPma(param_20, param_21);
        darkColor.x = _3047.x;
        darkColor.y = _3047.y;
        darkColor.z = _3047.z;
        float3 param_22 = style.xyz;
        float param_23 = style.w;
        float3 _3060 = spineLinearPma(param_22, param_23);
        style.x = _3060.x;
        style.y = _3060.y;
        style.z = _3060.z;
        paintColor *= style;
        color = float4((darkColor.xyz * (paintColor.w.xxx - paintColor.xyz)) + (color.xyz * paintColor.xyz), paintColor.w * color.w);
    }
    else {
        color *= paintColor;
    }
    color.w *= keep;
    if (false && (alpha < 1.0f)) {
        float2 param_24 = gl_FragCoord.xy;
        alpha = clamp(alpha + (dither(param_24) * 0.0039215688593685626983642578125f), 0.0f, 1.0f);
    }
    return color * alpha;
}

float3 spineSrgb(float3 c) {
    return max((pow(c, 0.4166666567325592041015625f.xxx) * 1.05499994754791259765625f) - 0.054999999701976776123046875f.xxx, 0.0f.xxx);
}

float4 spineSrgbPma(float4 color) {
    float4 _343;
    if (color.w > 0.0f) {
        float3 param = min(color.xyz / color.w.xxx, 1.0f.xxx);
        _343 = float4(spineSrgb(param) * color.w, color.w);
    }
    else {
        float3 param_1 = color.xyz;
        _343 = float4(spineSrgb(param_1), 0.0f);
    }
    return _343;
}

float clipLuminance(float4 color) {
    return dot(color.xyz, float3(0.2125000059604644775390625f, 0.7153999805450439453125f, 0.07209999859333038330078125f));
}

float clipRemap(float c, float perPixel) {
    return clamp(((c - _2029_u_clipMap.x) / max(_2029_u_clipMap.y, min(perPixel, 2.0f * min(c, 1.0f - c)))) + 0.5f, 0.0f, 1.0f);
}

float4 remapSource(float value, float alpha) {
    bool _inverse = mod(_2029_u_clipMap.w, 2.0f) == 1.0f;
    float none = float(_inverse);
    float _2689;
    if (_inverse) {
        _2689 = alpha - value;
    }
    else {
        _2689 = value;
    }
    float2 c = _2689.xx + (float2(none, 1.0f - none) * (1.0f - alpha));
    float2 dx = ddx(c);
    float2 dy = ddy(c);
    float2 perPixel = sqrt((dx * dx) + (dy * dy));
    float param = c.x;
    float param_1 = perPixel.x;
    float over = clipRemap(param, param_1);
    float param_2 = c.y;
    float param_3 = perPixel.y;
    float full = clipRemap(param_2, param_3);
    float background = _2029_u_clipMap.z;
    float param_4 = 1.0f - none;
    float param_5 = 0.0f;
    float range = clipRemap(param_4, param_5) - background;
    float _2752;
    if (range != 0.0f) {
        _2752 = min(1.0f - ((full - over) / range), 1.0f);
    }
    else {
        _2752 = 0.0f;
    }
    float a = _2752;
    return float4((over - ((1.0f - a) * background)).xxx, a);
}

float4 coverageOutput(inout float4 color) {
    float value = color.w;
    if (_2029_u_flags.z >= 2.0f) {
        float4 param = color;
        color = spineSrgbPma(param);
        float4 param_1 = color;
        value = clipLuminance(param_1);
    }
    if (_2029_u_clipMap.y > 0.0f) {
        float param_2 = value;
        float param_3 = color.w;
        return remapSource(param_2, param_3);
    }
    if (_2029_u_flags.z == 1.0f) {
        return color.w.xxxx;
    }
    float _2816;
    if (_2029_u_flags.z == 3.0f) {
        _2816 = color.w - value;
    }
    else {
        _2816 = value;
    }
    return float4(_2816.xxx, color.w);
}

float4 spinePreblend(inout float4 color, float preblend) {
    if (preblend == 4.0f) {
        float _232 = color.w;
        float4 _236 = color;
        float3 _239 = _236.xyz + ((1.0f - _232) * 0.5f).xxx;
        color.x = _239.x;
        color.y = _239.y;
        color.z = _239.z;
    }
    else {
        if (preblend == 3.0f) {
            float _256 = color.w;
            float4 _257 = color;
            float3 _260 = _256.xxx - _257.xyz;
            color.x = _260.x;
            color.y = _260.y;
            color.z = _260.z;
        }
        else {
            if (preblend == 2.0f) {
                float _274 = color.w;
                float4 _276 = color;
                float3 _279 = _276.xyz + (1.0f - _274).xxx;
                color.x = _279.x;
                color.y = _279.y;
                color.z = _279.z;
            }
        }
    }
    return color;
}

float4 preblendOutput(inout float4 color) {
    if (_2029_u_flags.y == 4.0f) {
        float4 param = color;
        color = spineSrgbPma(param);
    }
    float4 param_1 = color;
    float param_2 = _2029_u_flags.y;
    float4 _2848 = spinePreblend(param_1, param_2);
    return _2848;
}

void frag_main() {
    float2 dpdx = ddx(v_local);
    float2 dpdy = ddy(v_local);
    bool gap = v_slab < 0.0f;
    float slabTexel = abs(v_slab);
    float param = slabTexel;
    float4 slab = fetch(param);
    bool covered;
    bool gradient;
    float polygonRecord;
    if (_2029_u_flags.z != 0.0f) {
        bool _3146 = !gap;
        bool _3152;
        if (_3146) {
            _3152 = slab.y < 0.0f;
        }
        else {
            _3152 = _3146;
        }
        float4 color;
        if (_3152) {
            float4 param_1 = slab;
            color = featherColor(param_1);
        }
        else {
            float4 param_2 = slab;
            float param_3 = slabTexel;
            bool param_4 = gap;
            float2 param_5 = dpdx;
            float2 param_6 = dpdy;
            bool param_7;
            bool param_8;
            float param_9;
            float4 _3176 = shapeColor(param_2, param_3, param_4, param_5, param_6, param_7, param_8, param_9);
            covered = param_7;
            gradient = param_8;
            polygonRecord = param_9;
            color = _3176;
        }
        float4 param_10 = color;
        float4 _3184 = coverageOutput(param_10);
        fragColor = _3184;
        return;
    }
    bool _3187 = !gap;
    bool _3193;
    if (_3187) {
        _3193 = slab.y < 0.0f;
    }
    else {
        _3193 = _3187;
    }
    if (_3193) {
        float4 param_11 = slab;
        fragColor = featherColor(param_11);
        float4 param_12 = fragColor;
        float4 _3201 = preblendOutput(param_12);
        fragColor = _3201;
        return;
    }
    float4 param_13 = slab;
    float param_14 = slabTexel;
    bool param_15 = gap;
    float2 param_16 = dpdx;
    float2 param_17 = dpdy;
    bool param_18;
    bool param_19;
    float param_20;
    float4 _3217 = shapeColor(param_13, param_14, param_15, param_16, param_17, param_18, param_19, param_20);
    covered = param_18;
    gradient = param_19;
    polygonRecord = param_20;
    float4 color_1 = _3217;
    if (!covered) {
        float4 param_21 = 0.0f.xxxx;
        float param_22 = _2029_u_flags.y;
        float4 _3229 = spinePreblend(param_21, param_22);
        fragColor = _3229;
        return;
    }
    bool _3232 = true && gradient;
    bool _3239;
    if (_3232) {
        _3239 = color_1.w > 0.996078431606292724609375f;
    }
    else {
        _3239 = _3232;
    }
    if (_3239) {
        float4 _3242 = color_1;
        float2 param_23 = gl_FragCoord.xy + 0.0f.xx;
        float3 _3254 = clamp(_3242.xyz + (dither(param_23) * 0.0039215688593685626983642578125f).xxx, 0.0f.xxx, 1.0f.xxx);
        color_1.x = _3254.x;
        color_1.y = _3254.y;
        color_1.z = _3254.z;
    }
    float param_24 = polygonRecord;
    fragColor = color_1 * clipSample(param_24);
    float4 param_25 = fragColor;
    float4 _3268 = preblendOutput(param_25);
    fragColor = _3268;
}

SPIRV_Cross_Output main(SPIRV_Cross_Input stage_input) {
    gl_FragCoord = stage_input.gl_FragCoord;
    gl_FragCoord.w = 1.0 / gl_FragCoord.w;
    v_position = stage_input.v_position;
    v_local = stage_input.v_local;
    v_slab = stage_input.v_slab;
    frag_main();
    SPIRV_Cross_Output stage_output;
    stage_output.fragColor = fragColor;
    return stage_output;
}
