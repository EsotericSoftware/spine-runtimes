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

#include <spine/SkeletonClipping.h>

#include <spine/ClippingAttachment.h>
#include <spine/MathUtil.h>
#include <spine/Slot.h>

#include <cfloat>
#include <climits>
#include <cstring>

using namespace spine;

SkeletonClipping::SkeletonClipping()
	: _clipAttachment(NULL), _inverse(false), _convex(false), _prepared(false), _single(false), _decomposed(false), _triangulated(false),
	  _triangles(NULL), _version(0), _maxClippedVertices(0), _minX(0), _minY(0), _maxX(0), _maxY(0) {
	_clippingPolygons.ensureCapacity(1);
}

size_t SkeletonClipping::clipStart(Skeleton &skeleton, Slot &slot, ClippingAttachment *clip) {
	if (_clipAttachment != NULL) return 0;
	int n = (int) clip->getWorldVerticesLength();
	if (n < 6) return 0;
	clip->computeWorldVertices(skeleton, slot, _clippingPolygon.setSize(n, 0).buffer(), 0);
	clipStart(clip);
	prepareClip();
	return _clippingPolygons.size();
}

void SkeletonClipping::clipStartVertices(ClippingAttachment *clip, float *vertices, int offset, int count) {
	if (_clipAttachment != NULL) return;
	if (count < 6) return;
	memcpy(_clippingPolygon.setSize(count, 0).buffer(), vertices + offset, sizeof(float) * count);
	clipStart(clip);
}

void SkeletonClipping::clipStart(ClippingAttachment *clip) {
	_version++;
	_clipAttachment = clip;
	_inverse = clip->getInverse();
	_convex = clip->getConvex();
}

void SkeletonClipping::prepare() {
	if (_prepared || _clipAttachment == NULL) return;
	_prepared = true;
	bool convexPolygon = makeClockwise(_clippingPolygon);
	_single = convexPolygon || _inverse || _convex;
	if (_single) {
		if (!convexPolygon) makeConvex(_clippingPolygon);
		float x = _clippingPolygon[0], y = _clippingPolygon[1];
		_clippingPolygon.add(x);
		_clippingPolygon.add(y);
	}
}

void SkeletonClipping::prepareClip() {
	prepare();
	if (_decomposed || _clipAttachment == NULL) return;
	_decomposed = true;
	if (_single)
		_clippingPolygons.add(&_clippingPolygon);
	else {
		Array<Array<float> *> &polygons = _triangulator.decompose(_clippingPolygon, triangulate());
		for (size_t i = 0, n = polygons.size(); i < n; i++) _clippingPolygons.add(polygons[i]);
	}
	Array<float> **polygons = _clippingPolygons.buffer();
	long long count;
	if (_inverse) {
		long long edges = (long long) ((polygons[0]->size() - 2) >> 1);
		count = edges * (edges + 5);
	} else {
		count = 0;
		for (size_t i = 0, n = _clippingPolygons.size(); i < n; i++) count += 3 + (long long) ((polygons[i]->size() - 2) >> 1);
	}
	_maxClippedVertices = count < INT_MAX ? (int) count : INT_MAX;
	float *v = _clippingPolygon.buffer();
	float minX = v[0], minY = v[1], maxX = minX, maxY = minY;
	for (size_t i = 2, n = _clippingPolygon.size(); i < n; i += 2) {
		float x = v[i], y = v[i + 1];
		if (x < minX) minX = x;
		if (y < minY) minY = y;
		if (x > maxX) maxX = x;
		if (y > maxY) maxY = y;
	}
	_minX = minX;
	_minY = minY;
	_maxX = maxX;
	_maxY = maxY;
}

void SkeletonClipping::clipEnd(Slot &slot) {
	if (_clipAttachment != NULL && _clipAttachment->_endSlot == &slot._data) clipEnd();
}

void SkeletonClipping::clipEnd() {
	if (_clipAttachment == NULL) return;
	_clipAttachment = NULL;
	_prepared = false;
	_triangulated = false;
	if (_decomposed) {
		_decomposed = false;
		_clippingPolygons.clear();
	}
}

bool SkeletonClipping::isClipping() {
	return _clipAttachment != NULL;
}

ClippingAttachment *SkeletonClipping::getClipAttachment() {
	return _clipAttachment;
}

int SkeletonClipping::getVersion() {
	return _version;
}

bool SkeletonClipping::getInverse() {
	return _inverse;
}

Array<float> &SkeletonClipping::getPolygon() {
	prepare();
	return _clippingPolygon;
}

Array<int> &SkeletonClipping::triangulate() {
	prepare();
	if (_triangulated) return *_triangles;
	_triangulated = true;
	Array<float> &polygon = _clippingPolygon;
	if (_single) {
		// Without the closing point.
		size_t size = polygon.size();
		float x = polygon[size - 2], y = polygon[size - 1];
		polygon.setSize(size - 2, 0);
		_triangles = &_triangulator.triangulate(polygon);
		polygon.add(x);
		polygon.add(y);
	} else
		_triangles = &_triangulator.triangulate(polygon);
	return *_triangles;
}

ClippingVisibility SkeletonClipping::visibility(float *vertices, int offset, int vertexCount) {
	prepareClip();
	float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
	for (int i = offset, n = offset + (vertexCount << 1); i < n; i += 2) {
		float x = vertices[i], y = vertices[i + 1];
		if (x < minX) minX = x;
		if (y < minY) minY = y;
		if (x > maxX) maxX = x;
		if (y > maxY) maxY = y;
	}
	if (maxX <= _minX || minX >= _maxX || maxY <= _minY || minY >= _maxY) return _inverse ? ClippingVisibility_Visible : ClippingVisibility_Hidden;
	if (_clippingPolygons.size() == 1 && minX >= _minX && maxX <= _maxX && minY >= _minY && maxY <= _maxY) {
		Array<float> &polygon = *_clippingPolygons[0];
		if (inside(polygon, minX, minY) && inside(polygon, maxX, minY) && inside(polygon, maxX, maxY) && inside(polygon, minX, maxY))
			return _inverse ? ClippingVisibility_Hidden : ClippingVisibility_Visible;
	}
	return ClippingVisibility_Partial;
}

int SkeletonClipping::maxClippedVertices() {
	prepareClip();
	return _maxClippedVertices;
}

static void fan(Array<unsigned short> &triangles, unsigned short index, int vertexCount) {
	size_t s = triangles.size();
	unsigned short *t = triangles.setSize(s + 3 * (vertexCount - 2), 0).buffer();
	for (int i = 1, n = vertexCount - 1; i < n; i++, s += 3) {
		t[s] = index;
		t[s + 1] = (unsigned short) (index + i);
		t[s + 2] = (unsigned short) (index + i + 1);
	}
}

bool SkeletonClipping::clipTriangles(float *vertices, unsigned short *triangles, size_t trianglesLength) {
	prepareClip();
	Array<float> &clippedVertices = _clippedVertices;
	clippedVertices.clear();
	Array<unsigned short> &clippedTriangles = _clippedTriangles;
	clippedTriangles.clear();
	unsigned short index = 0;

	if (_inverse) {
		Array<float> *polygon = _clippingPolygons[0];
		for (size_t i = 0; i < trianglesLength; i += 3) {
			int t = triangles[i] << 1;
			float x1 = vertices[t], y1 = vertices[t + 1];
			t = triangles[i + 1] << 1;
			float x2 = vertices[t], y2 = vertices[t + 1];
			t = triangles[i + 2] << 1;
			float x3 = vertices[t], y3 = vertices[t + 1];
			clipInverse(x1, y1, x2, y2, x3, y3, polygon);

			float *iv = _inverseVertices.buffer();
			for (size_t offset = 0, nn = _inverseVertices.size(); offset < nn;) {
				int polygonSize = (int) iv[offset++];
				int vertexCount = polygonSize >> 1;
				size_t s = clippedVertices.size();
				float *cv = clippedVertices.setSize(s + polygonSize, 0).buffer();
				memcpy(cv + s, iv + offset, sizeof(float) * polygonSize);
				fan(clippedTriangles, index, vertexCount);
				index += (unsigned short) vertexCount;
				offset += polygonSize;
			}
		}
		return true;
	}

	Array<float> &clipOutput = _clipOutput;
	Array<float> **polygons = _clippingPolygons.buffer();
	int polygonsCount = (int) _clippingPolygons.size();
	bool clipped = false, hidden = false;
	for (size_t i = 0; i < trianglesLength; i += 3) {
		int t = triangles[i] << 1;
		float x1 = vertices[t], y1 = vertices[t + 1];
		t = triangles[i + 1] << 1;
		float x2 = vertices[t], y2 = vertices[t + 1];
		t = triangles[i + 2] << 1;
		float x3 = vertices[t], y3 = vertices[t + 1];
		ClippingVisibility visibility = triangleVisibility(x1, y1, x2, y2, x3, y3);
		if (visibility == ClippingVisibility_Hidden) {
			hidden = true;
			continue;
		}
		for (int p = 0; p < polygonsCount; p++) {
			size_t s = clippedVertices.size();
			if (visibility == ClippingVisibility_Partial && clip(x1, y1, x2, y2, x3, y3, polygons[p])) {
				clipped = true;
				int clipOutputLength = (int) clipOutput.size();
				if (clipOutputLength == 0) continue;
				int clipOutputCount = clipOutputLength >> 1;
				float *cv = clippedVertices.setSize(s + clipOutputLength, 0).buffer();
				memcpy(cv + s, clipOutput.buffer(), sizeof(float) * clipOutputLength);
				fan(clippedTriangles, index, clipOutputCount);
				index += (unsigned short) clipOutputCount;
			} else {
				float *cv = clippedVertices.setSize(s + 6, 0).buffer();
				cv[s] = x1;
				cv[s + 1] = y1;
				cv[s + 2] = x2;
				cv[s + 3] = y2;
				cv[s + 4] = x3;
				cv[s + 5] = y3;
				fan(clippedTriangles, index, 3);
				index += 3;
				break;
			}
		}
	}
	return clipped || hidden;
}

bool SkeletonClipping::clipTriangles(Array<float> &vertices, Array<unsigned short> &triangles, Array<float> &uvs, size_t stride) {
	return clipTriangles(vertices.buffer(), triangles.buffer(), triangles.size(), uvs.buffer(), stride);
}

bool SkeletonClipping::clipTriangles(float *vertices, unsigned short *triangles, size_t trianglesLength, float *uvs, size_t stride) {
	prepareClip();
	Array<float> &clippedVertices = _clippedVertices;
	clippedVertices.clear();
	Array<unsigned short> &clippedTriangles = _clippedTriangles;
	clippedTriangles.clear();
	Array<float> &clippedUVs = _clippedUVs;
	clippedUVs.clear();
	unsigned short index = 0;

	if (_inverse) {
		Array<float> *polygon = _clippingPolygons[0];
		for (size_t i = 0; i < trianglesLength; i += 3) {
			int t1 = triangles[i], t2 = triangles[i + 1], t3 = triangles[i + 2];
			float x1 = vertices[t1 * stride], y1 = vertices[t1 * stride + 1];
			float x2 = vertices[t2 * stride], y2 = vertices[t2 * stride + 1];
			float x3 = vertices[t3 * stride], y3 = vertices[t3 * stride + 1];
			clipInverse(x1, y1, x2, y2, x3, y3, polygon);
			size_t nn = _inverseVertices.size();
			if (nn == 0) continue;

			float u1 = uvs[t1 << 1], v1 = uvs[(t1 << 1) + 1];
			float u2 = uvs[t2 << 1], v2 = uvs[(t2 << 1) + 1];
			float u3 = uvs[t3 << 1], v3 = uvs[(t3 << 1) + 1];
			float d0 = y2 - y3, d1 = x3 - x2, d2 = x1 - x3, d4 = y3 - y1, d = 1 / (d0 * d2 + d1 * (y1 - y3));
			float *iv = _inverseVertices.buffer();
			for (size_t offset = 0; offset < nn;) {
				int polygonSize = (int) iv[offset++];
				int vertexCount = polygonSize >> 1;
				size_t s = clippedVertices.size();
				float *cv = clippedVertices.setSize(s + polygonSize, 0).buffer();
				float *cu = clippedUVs.setSize(s + polygonSize, 0).buffer();
				for (int ii = 0; ii < polygonSize; ii += 2, s += 2) {
					float x = iv[offset + ii], y = iv[offset + ii + 1];
					cv[s] = x;
					cv[s + 1] = y;
					float c0 = x - x3, c1 = y - y3, a = (d0 * c0 + d1 * c1) * d, b = (d4 * c0 + d2 * c1) * d, c = 1 - a - b;
					cu[s] = u1 * a + u2 * b + u3 * c;
					cu[s + 1] = v1 * a + v2 * b + v3 * c;
				}
				fan(clippedTriangles, index, vertexCount);
				index += (unsigned short) vertexCount;
				offset += polygonSize;
			}
		}
		return true;
	}

	Array<float> &clipOutput = _clipOutput;
	Array<float> **polygons = _clippingPolygons.buffer();
	int polygonsCount = (int) _clippingPolygons.size();
	bool clipped = false, hidden = false;
	for (size_t i = 0; i < trianglesLength; i += 3) {
		int t1 = triangles[i], t2 = triangles[i + 1], t3 = triangles[i + 2];
		float x1 = vertices[t1 * stride], y1 = vertices[t1 * stride + 1];
		float x2 = vertices[t2 * stride], y2 = vertices[t2 * stride + 1];
		float x3 = vertices[t3 * stride], y3 = vertices[t3 * stride + 1];
		ClippingVisibility visibility = triangleVisibility(x1, y1, x2, y2, x3, y3);
		if (visibility == ClippingVisibility_Hidden) {
			hidden = true;
			continue;
		}
		float u1 = uvs[t1 << 1], v1 = uvs[(t1 << 1) + 1];
		float u2 = uvs[t2 << 1], v2 = uvs[(t2 << 1) + 1];
		float u3 = uvs[t3 << 1], v3 = uvs[(t3 << 1) + 1];
		float d0 = 0, d1 = 0, d2 = 0, d4 = 0, d = 0;
		for (int p = 0; p < polygonsCount; p++) {
			size_t s = clippedVertices.size();
			if (visibility == ClippingVisibility_Partial && clip(x1, y1, x2, y2, x3, y3, polygons[p])) {
				clipped = true;
				int clipOutputLength = (int) clipOutput.size();
				if (clipOutputLength == 0) continue;
				int clipOutputCount = clipOutputLength >> 1;
				if (d == 0) {
					d0 = y2 - y3;
					d1 = x3 - x2;
					d2 = x1 - x3;
					d4 = y3 - y1;
					d = 1 / (d0 * d2 - d1 * d4);
				}

				float *cv = clippedVertices.setSize(s + clipOutputLength, 0).buffer();
				float *cu = clippedUVs.setSize(s + clipOutputLength, 0).buffer();
				float *co = clipOutput.buffer();
				for (int ii = 0; ii < clipOutputLength; ii += 2, s += 2) {
					float x = co[ii], y = co[ii + 1];
					cv[s] = x;
					cv[s + 1] = y;
					float c0 = x - x3, c1 = y - y3, a = (d0 * c0 + d1 * c1) * d, b = (d4 * c0 + d2 * c1) * d, c = 1 - a - b;
					cu[s] = u1 * a + u2 * b + u3 * c;
					cu[s + 1] = v1 * a + v2 * b + v3 * c;
				}
				fan(clippedTriangles, index, clipOutputCount);
				index += (unsigned short) clipOutputCount;
			} else {
				float *cv = clippedVertices.setSize(s + 6, 0).buffer();
				cv[s] = x1;
				cv[s + 1] = y1;
				cv[s + 2] = x2;
				cv[s + 3] = y2;
				cv[s + 4] = x3;
				cv[s + 5] = y3;
				float *cu = clippedUVs.setSize(s + 6, 0).buffer();
				cu[s] = u1;
				cu[s + 1] = v1;
				cu[s + 2] = u2;
				cu[s + 3] = v2;
				cu[s + 4] = u3;
				cu[s + 5] = v3;
				fan(clippedTriangles, index, 3);
				index += 3;
				break;
			}
		}
	}
	return clipped || hidden;
}

Array<float> &SkeletonClipping::getClippedVertices() {
	return _clippedVertices;
}

Array<unsigned short> &SkeletonClipping::getClippedTriangles() {
	return _clippedTriangles;
}

Array<float> &SkeletonClipping::getClippedUVs() {
	return _clippedUVs;
}

ClippingVisibility SkeletonClipping::triangleVisibility(float x1, float y1, float x2, float y2, float x3, float y3) {
	float minX = MathUtil::min(x1, MathUtil::min(x2, x3)), maxX = MathUtil::max(x1, MathUtil::max(x2, x3));
	float minY = MathUtil::min(y1, MathUtil::min(y2, y3)), maxY = MathUtil::max(y1, MathUtil::max(y2, y3));
	if (maxX <= _minX || minX >= _maxX || maxY <= _minY || minY >= _maxY) return ClippingVisibility_Hidden;
	if (_clippingPolygons.size() != 1 || minX < _minX || maxX > _maxX || minY < _minY || maxY > _maxY) return ClippingVisibility_Partial;
	Array<float> &polygon = *_clippingPolygons[0];
	float *v = polygon.buffer();
	for (int i = 0, last = (int) polygon.size() - 4; i <= last; i += 2) {
		float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
		if (ey * (edgeX - x1) - ex * (edgeY - y1) <= 0 || ey * (edgeX - x2) - ex * (edgeY - y2) <= 0 || ey * (edgeX - x3) - ex * (edgeY - y3) <= 0)
			return ClippingVisibility_Partial;
	}
	return ClippingVisibility_Visible;
}

bool SkeletonClipping::clip(float x1, float y1, float x2, float y2, float x3, float y3, Array<float> *polygon) {
	Array<float> &originalOutput = _clipOutput;
	bool clipped = false;

	Array<float> *input, *output;// Avoid copy at the end.
	if (polygon->size() % 4 >= 2) {
		input = &_clipOutput;
		output = &_scratch;
	} else {
		input = &_scratch;
		output = &_clipOutput;
	}

	float *v = polygon->buffer(), *iv = input->setSize(8, 0).buffer();
	iv[0] = x1;
	iv[1] = y1;
	iv[2] = x2;
	iv[3] = y2;
	iv[4] = x3;
	iv[5] = y3;
	iv[6] = x1;
	iv[7] = y1;

	for (int i = 0, last = (int) polygon->size() - 4; i <= last; i += 2) {
		float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
		int n = (int) input->size(), o = 0;
		iv = input->buffer();
		float *ov = output->setSize(n << 1, 0).buffer();// At most 2 vertices per edge.
		x1 = iv[0];
		y1 = iv[1];
		float s1 = ey * (edgeX - x1) - ex * (edgeY - y1);
		for (int ii = 2; ii < n; ii += 2) {
			x2 = iv[ii];
			y2 = iv[ii + 1];
			float s2 = ey * (edgeX - x2) - ex * (edgeY - y2);
			if (s1 > 0 && s2 > 0) {// v1 in, v2 in
				ov[o] = x2;
				ov[o + 1] = y2;
				o += 2;
			} else if (s1 > 0 || s2 > 0) {// Crossing.
				float t = s1 / (s1 - s2); // From the classifying distances, so 0 <= t <= 1.
				ov[o] = x1 + (x2 - x1) * t;
				ov[o + 1] = y1 + (y2 - y1) * t;
				o += 2;
				clipped = true;
				if (s2 > 0) {// v1 out, v2 in
					ov[o] = x2;
					ov[o + 1] = y2;
					o += 2;
				}
			} else// v1 out, v2 out
				clipped = true;
			x1 = x2;
			y1 = y2;
			s1 = s2;
		}
		if (o == 0) {// All outside.
			originalOutput.clear();
			return true;
		}
		ov[o] = ov[0];
		ov[o + 1] = ov[1];
		output->setSize(o + 2, 0);

		Array<float> *temp = output;
		output = input;
		input = temp;
	}

	if (&originalOutput != input) {
		originalOutput.clear();
		float *values = input->buffer();
		for (size_t i = 0, n = input->size() - 2; i < n; i++) originalOutput.add(values[i]);
	} else
		originalOutput.setSize(originalOutput.size() - 2, 0);

	return clipped;
}

void SkeletonClipping::clipInverse(float x1, float y1, float x2, float y2, float x3, float y3, Array<float> *polygon) {
	Array<float> &inverseVertices = _inverseVertices;
	inverseVertices.clear();

	Array<float> *input, *output;// Avoid copy at the end.
	if (polygon->size() % 4 >= 2) {
		input = &_clipOutput;
		output = &_scratch;
	} else {
		input = &_scratch;
		output = &_clipOutput;
	}

	float *v = polygon->buffer(), *iv = input->setSize(8, 0).buffer();
	iv[0] = x1;
	iv[1] = y1;
	iv[2] = x2;
	iv[3] = y2;
	iv[4] = x3;
	iv[5] = y3;
	iv[6] = x1;
	iv[7] = y1;

	for (int i = 0, last = (int) polygon->size() - 4; i <= last; i += 2) {
		float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
		int n = (int) input->size(), o = 0, fragmentStart = (int) inverseVertices.size(), f = fragmentStart + 1;
		iv = input->buffer();
		float *ov = output->setSize(n << 1, 0).buffer();// At most 2 vertices per edge.
		float *fv = inverseVertices.setSize(fragmentStart + (n << 1), 0).buffer();
		x1 = iv[0];
		y1 = iv[1];
		float s1 = ey * (edgeX - x1) - ex * (edgeY - y1);
		for (int ii = 2; ii < n; ii += 2) {
			x2 = iv[ii];
			y2 = iv[ii + 1];
			float s2 = ey * (edgeX - x2) - ex * (edgeY - y2);
			if (s1 > 0 && s2 > 0) {// v1 in, v2 in
				ov[o] = x2;
				ov[o + 1] = y2;
				o += 2;
			} else if (s1 > 0 || s2 > 0) {// Crossing.
				float t = s1 / (s1 - s2), cx = x1 + (x2 - x1) * t, cy = y1 + (y2 - y1) * t;
				ov[o] = cx;
				ov[o + 1] = cy;
				o += 2;
				fv[f] = cx;
				fv[f + 1] = cy;
				f += 2;
				if (s2 > 0) {// v1 out, v2 in
					ov[o] = x2;
					ov[o + 1] = y2;
					o += 2;
				} else {// v1 in, v2 out
					fv[f] = x2;
					fv[f + 1] = y2;
					f += 2;
				}
			} else {// v1 out, v2 out
				fv[f] = x2;
				fv[f + 1] = y2;
				f += 2;
			}
			x1 = x2;
			y1 = y2;
			s1 = s2;
		}

		int fragmentSize = f - fragmentStart - 1;
		if (fragmentSize >= 6) {
			fv[fragmentStart] = (float) fragmentSize;
			inverseVertices.setSize(f, 0);
		} else
			inverseVertices.setSize(fragmentStart, 0);

		if (o == 0) break;// All outside.
		ov[o] = ov[0];
		ov[o + 1] = ov[1];
		output->setSize(o + 2, 0);

		Array<float> *temp = output;
		output = input;
		input = temp;
	}
}

bool SkeletonClipping::inside(Array<float> &polygon, float x, float y) {
	float *v = polygon.buffer();
	for (int i = 0, last = (int) polygon.size() - 4; i <= last; i += 2) {
		float edgeX = v[i], edgeY = v[i + 1], ex = edgeX - v[i + 2], ey = edgeY - v[i + 3];
		if (ey * (edgeX - x) - ex * (edgeY - y) <= 0) return false;
	}
	return true;
}

bool SkeletonClipping::makeClockwise(Array<float> &polygon) {
	float *v = polygon.buffer();
	int n = (int) polygon.size(), flips = 0;
	bool noCW = true, noCCW = true;
	float x = v[n - 2], y = v[n - 1], dx = x - v[n - 4], dy = y - v[n - 3], dir = dx != 0 ? dx : dy, area = 0;
	for (int i = 0; i < n; i += 2) {
		float nx = v[i], ny = v[i + 1], ndx = nx - x, ndy = ny - y, ndir = ndx != 0 ? ndx : ndy;
		area += x * ny - nx * y;
		float cross = dx * ndy - dy * ndx;
		noCCW &= cross <= 0;
		noCW &= cross >= 0;
		if (dir * ndir <= 0) flips++;
		x = nx;
		y = ny;
		dx = ndx;
		dy = ndy;
		dir = ndir;
	}
	if (area >= 0) {
		for (int i = 0, lastX = n - 2, half = n >> 1; i < half; i += 2) {
			float tx = v[i], ty = v[i + 1];
			int other = lastX - i;
			v[i] = v[other];
			v[i + 1] = v[other + 1];
			v[other] = tx;
			v[other + 1] = ty;
		}
		return noCW && flips <= 2;
	}
	return noCCW && flips <= 2;
}

void SkeletonClipping::makeConvex(Array<float> &polygon) {
	int n = (int) polygon.size();
	float *v = polygon.setSize(n << 1, 0).buffer();// The hull can briefly hold more points than the polygon.
	float *sorted = _clipOutput.setSize(n, 0).buffer();
	for (int i = 0; i < n; i++) sorted[i] = v[i];
	for (int i = 2; i < n; i += 2) {
		float x = sorted[i], y = sorted[i + 1];
		int p = i - 2;
		for (; p >= 0 && (sorted[p] > x || (sorted[p] == x && sorted[p + 1] > y)); p -= 2) {
			sorted[p + 2] = sorted[p];
			sorted[p + 3] = sorted[p + 1];
		}
		sorted[p + 2] = x;
		sorted[p + 3] = y;
	}
	v[0] = sorted[0];
	v[1] = sorted[1];
	v[2] = sorted[2];
	v[3] = sorted[3];
	int s = 4;
	for (int i = 4; i < n; i += 2, s += 2) {
		float x = sorted[i], y = sorted[i + 1];
		while ((v[s - 2] - v[s - 4]) * (y - v[s - 3]) - (v[s - 1] - v[s - 3]) * (x - v[s - 4]) >= 0) {
			s -= 2;
			if (s == 2) break;
		}
		v[s] = x;
		v[s + 1] = y;
	}
	v[s] = sorted[n - 4];
	v[s + 1] = sorted[n - 3];
	int t = s;
	s += 2;
	for (int i = n - 6; i >= 0; i -= 2, s += 2) {
		float x = sorted[i], y = sorted[i + 1];
		while ((v[s - 2] - v[s - 4]) * (y - v[s - 3]) - (v[s - 1] - v[s - 3]) * (x - v[s - 4]) >= 0) {
			s -= 2;
			if (s == t) break;
		}
		v[s] = x;
		v[s + 1] = y;
	}
	polygon.setSize(s - 2, 0);
}
