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
    row_major float4x4 _1984_u_projection : packoffset(c0);
    float4 _1984_u_viewport : packoffset(c4);
    float4 _1984_u_clipMap : packoffset(c5);
    float4 _1984_u_textureMap : packoffset(c6);
    float4 _1984_u_flags : packoffset(c7);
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
    float3 _317;
    if (alpha > 0.0f) {
        float3 param = min(rgb / alpha.xxx, 1.0f.xxx);
        _317 = spineLinear(param) * alpha;
    }
    else {
        float3 param_1 = rgb;
        _317 = spineLinear(param_1);
    }
    return _317;
}

float lightRecord(inout float4 color) {
    float additive = floor(color.w * 0.5f);
    color.w -= (additive * 2.0f);
    float3 param = color.xyz;
    float param_1 = color.w;
    float3 _391 = spineLinearPma(param, param_1);
    color.x = _391.x;
    color.y = _391.y;
    color.z = _391.z;
    return 1.0f - (additive * 0.0039215688593685626983642578125f);
}

float2 window() {
    return ((v_position.xy / v_position.z.xx) * _1984_u_viewport.zw) + _1984_u_viewport.xy;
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
    if (_1984_u_flags.w != 0.0f) {
        float2 param_2 = (window() * _1984_u_clipMap.xy) + _1984_u_clipMap.zw;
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
    float _2820 = lightRecord(param_2);
    color = param_2;
    float keep = _2820;
    color.w *= keep;
    float2 param_3 = (window() * mapping.xy) + mapping.zw;
    float param_4 = slab.z;
    return color * (sample0(u_feather, _u_feather_sampler, param_3).x * clipSample(param_4));
}

float2 rootCode(float y1, float y2, float y3) {
    int code = 11892 >> ((int(y1 < 0.0f) | ((y2 < 0.0f) ? 2 : 0)) | ((y3 < 0.0f) ? 4 : 0));
    return float2(float((code & 1) != 0), float((code & 256) != 0));
}

float wholeCrossings(float y1, float y2, float y3) {
    float param = y1;
    float param_1 = y2;
    float param_2 = y3;
    float2 code = rootCode(param, param_1, param_2);
    return code.x - code.y;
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
            float _772;
            if (b.y < 0.0f) {
                _772 = -root;
            }
            else {
                _772 = root;
            }
            float q = b.y + _772;
            float2 _784;
            if (b.y < 0.0f) {
                _784 = float2(q / a.y, p1.y / q);
            }
            else {
                _784 = float2(p1.y / q, q / a.y);
            }
            t = _784;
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
    float _1072;
    if (curve != 0.0f) {
        _1072 = (a.y - b.y) / curve;
    }
    else {
        _1072 = 0.0f;
    }
    float tExtremum = _1072;
    float _1090;
    if ((tExtremum > 0.0f) && (tExtremum < 1.0f)) {
        _1090 = (((curve * tExtremum) + (2.0f * (b.y - a.y))) * tExtremum) + a.y;
    }
    else {
        _1090 = yMax;
    }
    float yExtremum = _1090;
    float ySpan = yMax - yMin;
    float spans = 2.0f;
    if (true) {
        spans = clamp(ceil((((xSpan * min(ySpan, 2.0f * radius)) / max(ySpan, 9.9999996826552253889678874634872e-21f)) * 0.5f) * invRadius), 2.0f, 3.0f);
    }
    float spanLo = max(yMin, -radius);
    float interval = (min(yMax, radius) - spanLo) / spans;
    if (interval > 0.0f) {
        for (int i = 0; i < 3; i++) {
            bool _1164;
            if (true) {
                _1164 = float(i) >= spans;
            }
            else {
                _1164 = true;
            }
            if (_1164) {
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
        float _503;
        if (chord2 > 0.0f) {
            _503 = 1.0f / chord2;
        }
        else {
            _503 = 0.0f;
        }
        float invChord2 = _503;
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
    float _936;
    if (cover > 0.5f) {
        _936 = -dist;
    }
    else {
        _936 = dist;
    }
    return lerp(clamp(0.5f - (_936 / aa), 0.0f, 1.0f), cover, crossWeight);
}

float coverage(float4 slab, float2 p, float2 shapeShift, float2 dpdx, float2 dpdy, float aaScale, float4 feather) {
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
                bool _1335 = innerFade < 1.0f;
                bool _1348;
                if (_1335) {
                    bool _1340 = feather.y != 0.0f;
                    bool _1347;
                    if (!_1340) {
                        _1347 = feather.z != 0.0f;
                    }
                    else {
                        _1347 = _1340;
                    }
                    _1348 = _1347;
                }
                else {
                    _1348 = _1335;
                }
                innerBlend = _1348;
            }
        }
        else {
            blur = feather.x > (min(footprint.x, footprint.y) * 0.5f);
        }
    }
    bool crisp = (!blur) || innerBlend;
    float _1369;
    if (inner) {
        _1369 = abs(shapeShift.x);
    }
    else {
        _1369 = 0.0f;
    }
    float window_1 = (aa + radius) + _1369;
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
        float param = indexTexel;
        float4 _indices = fetch(param);
        indexTexel += 1.0f;
        for (int lane = 0; lane < 4; lane++) {
            if ((i + lane) >= count) {
                break;
            }
            float segment = slab.x - _indices.x;
            _indices = _indices.yzwx;
            float param_1 = segment;
            float4 ys = fetch(param_1);
            float ay = ys.x - p.y;
            float by = ys.y - p.y;
            float cy = ys.z - p.y;
            float xLo = ys.w - p.x;
            if (xLo > window_1) {
                if (blur) {
                    blurWinding += (smoothstep(-1.0f, 1.0f, ay * invRadius) - smoothstep(-1.0f, 1.0f, cy * invRadius));
                }
                if (crisp) {
                    float param_2 = ay;
                    float param_3 = by;
                    float param_4 = cy;
                    winding += wholeCrossings(param_2, param_3, param_4);
                }
                if (inner) {
                    float param_5 = ay + shapeShift.y;
                    float param_6 = by + shapeShift.y;
                    float param_7 = cy + shapeShift.y;
                    shapeWinding += wholeCrossings(param_5, param_6, param_7);
                }
                continue;
            }
            float param_8 = segment + 1.0f;
            float4 xs = fetch(param_8);
            float xHi = xs.w - p.x;
            if (xHi < (-window_1)) {
                continue;
            }
            float2 a = float2(xs.x - p.x, ay);
            float2 b = float2(xs.y - p.x, by);
            float2 c = float2(xs.z - p.x, cy);
            if (blur) {
                float2 param_9 = a;
                float2 param_10 = b;
                float2 param_11 = c;
                float param_12 = xHi - xLo;
                float param_13 = radius;
                float param_14 = invRadius;
                float param_15 = blurWinding;
                blurSegment(param_9, param_10, param_11, param_12, param_13, param_14, param_15);
                blurWinding = param_15;
            }
            bool _1591;
            if (crisp) {
                _1591 = xHi >= (-aa);
            }
            else {
                _1591 = crisp;
            }
            if (_1591) {
                if (true) {
                    float dx = max(max(xLo, -xHi), 0.0f);
                    if ((dx * dx) < dist2) {
                        float2 param_16 = a;
                        float2 param_17 = b;
                        float2 param_18 = c;
                        float param_19 = dist2;
                        float2 param_20 = near;
                        nearest(param_16, param_17, param_18, param_19, param_20);
                        dist2 = param_19;
                        near = param_20;
                    }
                }
                float2 param_21 = a;
                float2 param_22 = b;
                float2 param_23 = c;
                float param_24 = invAaX;
                float param_25 = winding;
                float param_26 = crossWeight;
                crossings(param_21, param_22, param_23, param_24, param_25, param_26);
                winding = param_25;
                crossWeight = param_26;
            }
            if (inner) {
                float2 sa = a + shapeShift;
                float2 sb = b + shapeShift;
                float2 sc = c + shapeShift;
                float shapeLo = xLo + shapeShift.x;
                float shapeHi = xHi + shapeShift.x;
                if (shapeLo > aa) {
                    float param_27 = sa.y;
                    float param_28 = sb.y;
                    float param_29 = sc.y;
                    shapeWinding += wholeCrossings(param_27, param_28, param_29);
                }
                else {
                    if (shapeHi >= (-aa)) {
                        if (true) {
                            float shapeDx = max(max(shapeLo, -shapeHi), 0.0f);
                            if ((shapeDx * shapeDx) < shapeDist2) {
                                float2 param_30 = sa;
                                float2 param_31 = sb;
                                float2 param_32 = sc;
                                float param_33 = shapeDist2;
                                float2 param_34 = shapeNear;
                                nearest(param_30, param_31, param_32, param_33, param_34);
                                shapeDist2 = param_33;
                                shapeNear = param_34;
                            }
                        }
                        float2 param_35 = sa;
                        float2 param_36 = sb;
                        float2 param_37 = sc;
                        float param_38 = invAaX;
                        float param_39 = shapeWinding;
                        float param_40 = shapeCrossWeight;
                        crossings(param_35, param_36, param_37, param_38, param_39, param_40);
                        shapeWinding = param_39;
                        shapeCrossWeight = param_40;
                    }
                }
            }
        }
    }
    float _1735;
    if (crisp) {
        float param_41 = winding;
        float param_42 = crossWeight;
        float param_43 = dist2;
        float2 param_44 = near;
        float2 param_45 = dpdx;
        float2 param_46 = dpdy;
        float param_47 = aaScale;
        _1735 = crispAlpha(param_41, param_42, param_43, param_44, param_45, param_46, param_47);
    }
    else {
        _1735 = 0.0f;
    }
    float fillAlpha = _1735;
    float _1757;
    if (blur) {
        _1757 = min(abs(blurWinding), 1.0f);
    }
    else {
        _1757 = fillAlpha;
    }
    float alpha = _1757;
    if (!inner) {
        return alpha;
    }
    float param_48 = shapeWinding;
    float param_49 = shapeCrossWeight;
    float param_50 = shapeDist2;
    float2 param_51 = shapeNear;
    float2 param_52 = dpdx;
    float2 param_53 = dpdy;
    float param_54 = aaScale;
    float shapeAlpha = crispAlpha(param_48, param_49, param_50, param_51, param_52, param_53, param_54);
    float crispInner = max(shapeAlpha - fillAlpha, 0.0f);
    if (!blur) {
        return crispInner;
    }
    float shadow = (1.0f - alpha) * shapeAlpha;
    float _1805;
    if (innerBlend) {
        _1805 = lerp(crispInner, shadow, innerFade);
    }
    else {
        _1805 = shadow * innerFade;
    }
    return _1805;
}

float tileNone(float t, float fw) {
    if (fw <= 0.0f) {
        return 0.0f;
    }
    float h = fw * 0.5f;
    float cover = clamp((min(t + h, 1.0f) - max(t - h, 0.0f)) / fw, 0.0f, 1.0f);
    float _1864;
    if (true) {
        _1864 = cover;
    }
    else {
        _1864 = step(0.5f, cover);
    }
    return _1864;
}

float tileNoneRadial(float t, float fw, float offset) {
    if (fw <= 0.0f) {
        return 0.0f;
    }
    float lo = t - (fw * 0.5f);
    float hi = t + (fw * 0.5f);
    float hole = (-2.0f) * offset;
    float cover = clamp((max(min(hi, 1.0f) - max(lo, hole - 1.0f), 0.0f) - max(min(hi, 0.0f) - max(lo, hole), 0.0f)) / fw, 0.0f, 1.0f);
    float _1913;
    if (true) {
        _1913 = cover;
    }
    else {
        _1913 = step(0.5f, cover);
    }
    return _1913;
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
    float _1962;
    if (y < 0.0f) {
        _1962 = -a;
    }
    else {
        _1962 = a;
    }
    return _1962;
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
    float3 _2057 = spineLinearPma(param_3, param_4);
    color.x = _2057.x;
    color.y = _2057.y;
    color.z = _2057.z;
    return color;
}

float4 paintSample(float2 uv, float2 uvdx, float2 uvdy) {
    return u_paint.SampleGrad(_u_paint_sampler, uv, uvdx, uvdy);
}

float4 sampled(float record, float4 r0, float4 r1, float2 p, float2 dpdx, float2 dpdy) {
    float param = record + 2.0f;
    float4 r2 = fetch(param);
    float type = r1.y;
    float2 _2079;
    if (type == 6.0f) {
        _2079 = window();
    }
    else {
        _2079 = p;
    }
    float2 at = _2079;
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
    if (_1984_u_flags.x == 2.0f) {
        float _2195 = color.w;
        float4 _2196 = color;
        float3 _2198 = _2196.xyz * _2195;
        color.x = _2198.x;
        color.y = _2198.y;
        color.z = _2198.z;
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
                    float2 _2328;
                    if (d2 > 0.0f) {
                        _2328 = d * (r0.z * rsqrt(d2));
                    }
                    else {
                        _2328 = float2(r0.z, 0.0f);
                    }
                    float2 dt = _2328;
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
    bool _2516 = r1.y == 4.0f;
    bool _2522;
    if (_2516) {
        _2522 = r1.x >= 16.0f;
    }
    else {
        _2522 = _2516;
    }
    if (_2522) {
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

float4 shapeColor(float4 slab, float2 dpdx, float2 dpdy, inout bool covered, inout bool gradient, out float polygonRecord) {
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
    float4 _2905;
    if (featherRecord >= 0.0f) {
        float param_1 = featherRecord;
        _2905 = fetch(param_1);
    }
    else {
        _2905 = float4(-1.0f, 0.0f, 0.0f, 0.0f);
    }
    float4 feather = _2905;
    float2 p = v_local - feather.yz;
    float4 param_2 = slab;
    float2 param_3 = p;
    float2 param_4 = p - v_local;
    float2 param_5 = dpdx;
    float2 param_6 = dpdy;
    float param_7 = aaScale;
    float4 param_8 = feather;
    float alpha = coverage(param_2, param_3, param_4, param_5, param_6, param_7, param_8);
    covered = alpha > 0.0f;
    if (!covered) {
        return 0.0f.xxxx;
    }
    float param_9 = slab.z;
    float4 color = fetch(param_9);
    float4 param_10 = color;
    float _2955 = lightRecord(param_10);
    color = param_10;
    float keep = _2955;
    float4 _2960;
    if (paintRecord >= 0.0f) {
        float param_11 = paintRecord;
        float2 param_12 = p;
        float2 param_13 = dpdx;
        float2 param_14 = dpdy;
        bool param_15 = gradient;
        float4 _2973 = paint(param_11, param_12, param_13, param_14, param_15);
        gradient = param_15;
        _2960 = _2973;
    }
    else {
        _2960 = 1.0f.xxxx;
    }
    float4 paintColor = _2960;
    if (dark) {
        float param_16 = slab.z + 2.0f;
        float4 darkColor = fetch(param_16);
        float param_17 = slab.z + 3.0f;
        float4 style = fetch(param_17);
        float3 param_18 = darkColor.xyz;
        float param_19 = color.w;
        float3 _2998 = spineLinearPma(param_18, param_19);
        darkColor.x = _2998.x;
        darkColor.y = _2998.y;
        darkColor.z = _2998.z;
        float3 param_20 = style.xyz;
        float param_21 = style.w;
        float3 _3011 = spineLinearPma(param_20, param_21);
        style.x = _3011.x;
        style.y = _3011.y;
        style.z = _3011.z;
        paintColor *= style;
        color = float4((darkColor.xyz * (paintColor.w.xxx - paintColor.xyz)) + (color.xyz * paintColor.xyz), paintColor.w * color.w);
    }
    else {
        color *= paintColor;
    }
    color.w *= keep;
    if (false && (alpha < 1.0f)) {
        float2 param_22 = gl_FragCoord.xy;
        alpha = clamp(alpha + (dither(param_22) * 0.0039215688593685626983642578125f), 0.0f, 1.0f);
    }
    return color * alpha;
}

float3 spineSrgb(float3 c) {
    return max((pow(c, 0.4166666567325592041015625f.xxx) * 1.05499994754791259765625f) - 0.054999999701976776123046875f.xxx, 0.0f.xxx);
}

float4 spineSrgbPma(float4 color) {
    float4 _340;
    if (color.w > 0.0f) {
        float3 param = min(color.xyz / color.w.xxx, 1.0f.xxx);
        _340 = float4(spineSrgb(param) * color.w, color.w);
    }
    else {
        float3 param_1 = color.xyz;
        _340 = float4(spineSrgb(param_1), 0.0f);
    }
    return _340;
}

float clipLuminance(float4 color) {
    return dot(color.xyz, float3(0.2125000059604644775390625f, 0.7153999805450439453125f, 0.07209999859333038330078125f));
}

float clipRemap(float c, float perPixel) {
    return clamp(((c - _1984_u_clipMap.x) / max(_1984_u_clipMap.y, min(perPixel, 2.0f * min(c, 1.0f - c)))) + 0.5f, 0.0f, 1.0f);
}

float4 remapSource(float value, float alpha) {
    bool _inverse = mod(_1984_u_clipMap.w, 2.0f) == 1.0f;
    float none = float(_inverse);
    float _2644;
    if (_inverse) {
        _2644 = alpha - value;
    }
    else {
        _2644 = value;
    }
    float2 c = _2644.xx + (float2(none, 1.0f - none) * (1.0f - alpha));
    float2 dx = ddx(c);
    float2 dy = ddy(c);
    float2 perPixel = sqrt((dx * dx) + (dy * dy));
    float param = c.x;
    float param_1 = perPixel.x;
    float over = clipRemap(param, param_1);
    float param_2 = c.y;
    float param_3 = perPixel.y;
    float full = clipRemap(param_2, param_3);
    float background = _1984_u_clipMap.z;
    float param_4 = 1.0f - none;
    float param_5 = 0.0f;
    float range = clipRemap(param_4, param_5) - background;
    float _2707;
    if (range != 0.0f) {
        _2707 = min(1.0f - ((full - over) / range), 1.0f);
    }
    else {
        _2707 = 0.0f;
    }
    float a = _2707;
    return float4((over - ((1.0f - a) * background)).xxx, a);
}

float4 coverageOutput(inout float4 color) {
    float value = color.w;
    if (_1984_u_flags.z >= 2.0f) {
        float4 param = color;
        color = spineSrgbPma(param);
        float4 param_1 = color;
        value = clipLuminance(param_1);
    }
    if (_1984_u_clipMap.y > 0.0f) {
        float param_2 = value;
        float param_3 = color.w;
        return remapSource(param_2, param_3);
    }
    if (_1984_u_flags.z == 1.0f) {
        return color.w.xxxx;
    }
    float _2771;
    if (_1984_u_flags.z == 3.0f) {
        _2771 = color.w - value;
    }
    else {
        _2771 = value;
    }
    return float4(_2771.xxx, color.w);
}

float4 spinePreblend(inout float4 color, float preblend) {
    if (preblend == 4.0f) {
        float _229 = color.w;
        float4 _233 = color;
        float3 _236 = _233.xyz + ((1.0f - _229) * 0.5f).xxx;
        color.x = _236.x;
        color.y = _236.y;
        color.z = _236.z;
    }
    else {
        if (preblend == 3.0f) {
            float _253 = color.w;
            float4 _254 = color;
            float3 _257 = _253.xxx - _254.xyz;
            color.x = _257.x;
            color.y = _257.y;
            color.z = _257.z;
        }
        else {
            if (preblend == 2.0f) {
                float _271 = color.w;
                float4 _273 = color;
                float3 _276 = _273.xyz + (1.0f - _271).xxx;
                color.x = _276.x;
                color.y = _276.y;
                color.z = _276.z;
            }
        }
    }
    return color;
}

float4 preblendOutput(inout float4 color) {
    if (_1984_u_flags.y == 4.0f) {
        float4 param = color;
        color = spineSrgbPma(param);
    }
    float4 param_1 = color;
    float param_2 = _1984_u_flags.y;
    float4 _2803 = spinePreblend(param_1, param_2);
    return _2803;
}

void frag_main() {
    float2 dpdx = ddx(v_local);
    float2 dpdy = ddy(v_local);
    float slabTexel = v_slab;
    float param = slabTexel;
    float4 slab = fetch(param);
    bool covered;
    bool gradient;
    float polygonRecord;
    if (_1984_u_flags.z != 0.0f) {
        float4 color;
        if (slab.y < 0.0f) {
            float4 param_1 = slab;
            color = featherColor(param_1);
        }
        else {
            float4 param_2 = slab;
            float2 param_3 = dpdx;
            float2 param_4 = dpdy;
            bool param_5;
            bool param_6;
            float param_7;
            float4 _3114 = shapeColor(param_2, param_3, param_4, param_5, param_6, param_7);
            covered = param_5;
            gradient = param_6;
            polygonRecord = param_7;
            color = _3114;
        }
        float4 param_8 = color;
        float4 _3122 = coverageOutput(param_8);
        fragColor = _3122;
        return;
    }
    if (slab.y < 0.0f) {
        float4 param_9 = slab;
        fragColor = featherColor(param_9);
        float4 param_10 = fragColor;
        float4 _3134 = preblendOutput(param_10);
        fragColor = _3134;
        return;
    }
    float4 param_11 = slab;
    float2 param_12 = dpdx;
    float2 param_13 = dpdy;
    bool param_14;
    bool param_15;
    float param_16;
    float4 _3146 = shapeColor(param_11, param_12, param_13, param_14, param_15, param_16);
    covered = param_14;
    gradient = param_15;
    polygonRecord = param_16;
    float4 color_1 = _3146;
    if (!covered) {
        float4 param_17 = 0.0f.xxxx;
        float param_18 = _1984_u_flags.y;
        float4 _3158 = spinePreblend(param_17, param_18);
        fragColor = _3158;
        return;
    }
    bool _3161 = true && gradient;
    bool _3168;
    if (_3161) {
        _3168 = color_1.w > 0.996078431606292724609375f;
    }
    else {
        _3168 = _3161;
    }
    if (_3168) {
        float4 _3171 = color_1;
        float2 param_19 = gl_FragCoord.xy + 0.0f.xx;
        float3 _3183 = clamp(_3171.xyz + (dither(param_19) * 0.0039215688593685626983642578125f).xxx, 0.0f.xxx, 1.0f.xxx);
        color_1.x = _3183.x;
        color_1.y = _3183.y;
        color_1.z = _3183.z;
    }
    float param_20 = polygonRecord;
    fragColor = color_1 * clipSample(param_20);
    float4 param_21 = fragColor;
    float4 _3197 = preblendOutput(param_21);
    fragColor = _3197;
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
