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

#include <spine/ShapeAttachment.h>

#include <assert.h>

#include <spine/Bone.h>
#include <spine/Feather.h>
#include <spine/Fill.h>
#include <spine/MathUtil.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/Stroke.h>
#include <spine/Style.h>

#include <float.h>

using namespace spine;

RTTI_IMPL(ShapeAttachment, VertexAttachment)

static void aabb(float *points, int count, float *output) {
	float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
	for (int i = 0; i < count; i += 2) {
		float x = points[i], y = points[i + 1];
		if (x < minX) minX = x;
		if (x > maxX) maxX = x;
		if (y < minY) minY = y;
		if (y > maxY) maxY = y;
	}
	output[0] = minX;// minX > maxX when count is 0.
	output[1] = minY;
	output[2] = maxX;
	output[3] = maxY;
}

int ShapeAttachment::nextVersion() {
	static int nextVersion = 0;
	return nextVersion++;
}

ShapeAttachment::ShapeAttachment(const String &name)
	: VertexAttachment(name), _color(1, 1, 1, 1), _controlLength(0), _version(nextVersion()), _sourceShape(NULL), _styleContours(false),
	  _strokes(false), _styleBlends(false), _rigidStyles(0), _cubicWeightedVertexCount(0), _derivedVersion(-1) {
	_controlBounds[0] = _controlBounds[1] = _controlBounds[2] = _controlBounds[3] = 0;
}

ShapeAttachment::ShapeAttachment(const String &name, Array<Style *> &styles)
	: VertexAttachment(name), _color(1, 1, 1, 1), _controlLength(0), _version(nextVersion()), _sourceShape(NULL), _styleContours(false),
	  _strokes(false), _styleBlends(false), _rigidStyles(0), _cubicWeightedVertexCount(0), _derivedVersion(-1) {
	_controlBounds[0] = _controlBounds[1] = _controlBounds[2] = _controlBounds[3] = 0;
	_styles.addAll(styles);
}

ShapeAttachment::~ShapeAttachment() {
	for (size_t i = 0, n = _styles.size(); i < n; i++) delete _styles[i];
}

void ShapeAttachment::updateStyleBlock() {
	int size = 0;
	size_t n = _styles.size();
	for (size_t i = 0; i < n; i++) {
		_styles[i]->_attachment = this;
		size = _styles[i]->layout(size);
	}
	if ((int) _styleBlock.size() != size) {
		_styleBlock.clear();
		_styleBlock.setSize(size, 0);
	}
	for (size_t i = 0; i < n; i++) _styles[i]->write(_styleBlock);
	updateStyleFlags();
	updateStyleBounds();
}

void ShapeAttachment::updateStyle(Style &style) {
	updateStyleFlags();
	updateStyleBounds(style);
}

void ShapeAttachment::updateStyleFlags() {
	bool lists = false, stroked = false, blends = false;
	int rigid = 0;
	for (size_t i = 0, n = _styles.size(); i < n; i++) {
		Style *style = _styles[i];
		if (style->_hasContours) lists = true;
		if (style->_bone >= 0) rigid++;
		if (style->getRTTI().instanceOf(Stroke::rtti)) stroked = true;
		if (style->_hasBlend) blends = true;
	}
	_styleContours = lists;
	_strokes = stroked;
	_styleBlends = blends;
	_rigidStyles = rigid;
}

void ShapeAttachment::modified() {
	if (_sourceShape == NULL) {
		_version = nextVersion();// Unique across attachments: caches key by identity and version.
		float *vertices = _vertices.buffer();
		if ((int) getUnweightedVertexCount() >= _controlLength) {
			aabb(vertices, _controlLength, _controlBounds);
			size_t size = _contours.size() << 2;
			if (_contourBounds.size() != size) {
				_contourBounds.clear();
				_contourBounds.setSize(size, 0);
			}
			computeContourBounds(vertices, 0, _contours, _controlLength, NULL, _contourBounds);
		}
		if (_bones.size() > 0) {
			deriveWeightedOffsets();
			deriveDistinctBones();
		}
		_derivedVersion = _version;
	} else {
		copySourceGeometry();
		_derivedVersion = _sourceShape->_version;
	}
	updateStyleBounds();
}

void ShapeAttachment::updateStyleBounds() {
	for (size_t i = 0, n = _styles.size(); i < n; i++) updateStyleBounds(*_styles[i]);
}

void ShapeAttachment::updateStyleBounds(Style &style) {
	ShapeAttachment *geometry = _sourceShape != NULL ? _sourceShape : this;
	if (geometry->_derivedVersion != geometry->_version) return;
	Array<int> *list = style._hasContours ? &style._contours : NULL;
	if ((int) getUnweightedVertexCount() >= _controlLength) {
		if (list != NULL) contourUnion(geometry->_contourBounds, list, (int) list->size(), style._bounds);
	} else if (style._bone >= 0)
		geometry->rigidBounds(list, style._bounds);
}

void ShapeAttachment::rigidBounds(Array<int> *list, float *bounds) {
	float *vertices = _vertices.buffer();
	Array<int> &contours = _contours, &offsets = _weightedOffsets;
	int contourCount = (int) contours.size(), controlLength = _controlLength;
	float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
	for (int ci = 0, cn = list == NULL ? contourCount : (int) list->size(); ci < cn; ci++) {
		int contour = list == NULL ? ci : (*list)[ci];
		for (int i = contours[contour] >> 1, v = offsets[(contour << 1) + 1],
				 n = contour + 1 < contourCount ? contours[contour + 1] >> 1 : controlLength;
			 i < n; i += 2, v += 3) {
			float x = vertices[v], y = vertices[v + 1];
			if (x < minX) minX = x;
			if (x > maxX) maxX = x;
			if (y < minY) minY = y;
			if (y > maxY) maxY = y;
		}
	}
	bounds[0] = minX;
	bounds[1] = minY;
	bounds[2] = maxX;
	bounds[3] = maxY;
}

int ShapeAttachment::getVersion() {
	return _sourceShape == NULL ? _version : _sourceShape->getVersion();
}

Color &ShapeAttachment::getColor() {
	return _color;
}

ShapeAttachment *ShapeAttachment::getSourceShape() {
	return _sourceShape;
}

void ShapeAttachment::setSourceShape(ShapeAttachment *sourceShape) {
	_sourceShape = sourceShape;
	copySourceGeometry();
}

void ShapeAttachment::copySourceGeometry() {
	// The reference runtime shares the source's arrays. They are copied here, so modified() copies them again.
	ShapeAttachment *sourceShape = _sourceShape;
	if (sourceShape != NULL) {
		setBones(sourceShape->_bones);
		setVertices(sourceShape->_vertices);
		setWorldVerticesLength(sourceShape->_worldVerticesLength);
		setWeightedVertexCount(sourceShape->_weightedVertexCount);
		_contours.clearAndAddAll(sourceShape->_contours);
		_controlLength = sourceShape->_controlLength;
		_splitContours.clearAndAddAll(sourceShape->_splitContours);
		_cubicContours.clearAndAddAll(sourceShape->_cubicContours);
		_splits.clearAndAddAll(sourceShape->_splits);
		_cubicBones.clearAndAddAll(sourceShape->_cubicBones);
		_cubicVertices.clearAndAddAll(sourceShape->_cubicVertices);
		_cubicWeightedVertexCount = sourceShape->_cubicWeightedVertexCount;
	}
}

void ShapeAttachment::copyStyles(Array<Style *> &styles, Array<Style *> &copies) {
	copies.ensureCapacity(styles.size());
	for (size_t i = 0, n = styles.size(); i < n; i++) copies.add(styles[i]->copy());
}

ShapeAttachment &ShapeAttachment::newLinkedShape() {
	Array<Style *> styles;
	copyStyles(_styles, styles);
	ShapeAttachment *shape = new (__FILE__, __LINE__) ShapeAttachment(getName(), styles);
	shape->setTimelineAttachment(getTimelineAttachment());
	shape->_color.set(_color);
	if (hasGroups()) shape->setGroups(getGroups());
	shape->_rigidContours.clearAndAddAll(_rigidContours);
	shape->setSourceShape(_sourceShape != NULL ? _sourceShape : this);
	shape->updateStyleBlock();
	shape->modified();
	return *shape;
}

Style *ShapeAttachment::findStyle(const String &name) {
	for (size_t i = 0, n = _styles.size(); i < n; i++)
		if (_styles[i]->_name == name) return _styles[i];
	return NULL;
}

Array<Style *> &ShapeAttachment::getStyles() {
	return _styles;
}

Array<int> &ShapeAttachment::getContours() {
	return _contours;
}

void ShapeAttachment::setContours(Array<int> &contours) {
	_contours.clearAndAddAll(contours);
}

int ShapeAttachment::getControlLength() {
	return _controlLength;
}

void ShapeAttachment::setControlLength(int controlLength) {
	_controlLength = controlLength;
}

Array<int> &ShapeAttachment::getSplitContours() {
	return _splitContours;
}

void ShapeAttachment::setSplitContours(Array<int> &splitContours) {
	_splitContours.clearAndAddAll(splitContours);
}

Array<float> &ShapeAttachment::getSetupBlock() {
	return _styleBlock;
}

bool ShapeAttachment::hasSetupBlock() {
	return true;
}

Array<int> &ShapeAttachment::getRigidContours() {
	return _rigidContours;
}

void ShapeAttachment::setRigidContours(Array<int> &rigidContours) {
	_rigidContours.clearAndAddAll(rigidContours);
}

int ShapeAttachment::getRigidStyleCount() {
	return _rigidStyles;
}

bool ShapeAttachment::getStyleBlends() {
	return _styleBlends;
}

Array<int> &ShapeAttachment::getWeightedOffsets() {
	return derived()->_weightedOffsets;
}

void ShapeAttachment::deriveWeightedOffsets() {
	Array<int> &contours = _contours, &bones = _bones;
	int n = (int) contours.size(), split = (int) getUnweightedVertexCount(), size = (n + 1) << 1;
	if ((int) _weightedOffsets.size() != size) {
		_weightedOffsets.clear();
		_weightedOffsets.setSize(size, 0);
	}
	Array<int> &offsets = _weightedOffsets;
	for (int c = 0, i = split, v = 0, b = split; c <= n; c++) {
		for (int start = c < n ? contours[c] >> 1 : _controlLength; i < start; i += 2) {
			int influences = bones[v];
			v += influences + 1;
			b += influences * 3;
		}
		offsets[c << 1] = v;
		offsets[(c << 1) + 1] = b;
	}
}

Array<int> &ShapeAttachment::getDistinctBones() {
	return derived()->_distinctBones;
}

void ShapeAttachment::deriveDistinctBones() {
	Array<int> &bones = _bones;
	int n = (int) bones.size(), max = -1, count = 0;
	for (int i = 0; i < n; i += bones[i] + 1)
		for (int b = i + 1, end = b + bones[i]; b < end; b++) max = MathUtil::max(max, bones[b]);
	Array<bool> used;
	used.setSize(max + 1, false);
	for (int i = 0; i < n; i += bones[i] + 1) {
		for (int b = i + 1, end = b + bones[i]; b < end; b++) {
			if (!used[bones[b]]) {
				used[bones[b]] = true;
				count++;
			}
		}
	}
	_distinctBones.clear();
	_distinctBones.setSize(count, 0);
	for (int b = 0, i = 0; i < count; b++)
		if (used[b]) _distinctBones[i++] = b;
}

ShapeAttachment *ShapeAttachment::derived() {
	// modified() must be called after changing the geometry, and on linked shapes after their source was modified (it copies the
	// source's geometry). The reference runtime throws otherwise. Not synced here: getters may be called from multiple threads.
	assert(_sourceShape == NULL ? _derivedVersion == _version
								: _derivedVersion == _sourceShape->_version && _sourceShape->_derivedVersion == _sourceShape->_version);
	return _sourceShape != NULL ? _sourceShape : this;
}

bool ShapeAttachment::getWorldBounds(Skeleton &skeleton, Slot &slot, float *bounds, Array<float> &scratch) {
	int worldCount = visibleLength(slot);
	if (worldCount == -1) return false;
	ShapeAttachment *geometry = derived();// Checks modified() was called before the geometry is read.
	Array<float> &deform = slot.getAppliedPose().getDeform();
	int unweighted = (int) getUnweightedVertexCount();
	if (unweighted >= _controlLength) {
		float *hull;
		if (deform.size() > 0) {
			aabb(deform.buffer(), _controlLength, bounds);// Scratch, overwritten below.
			hull = bounds;
		} else
			hull = geometry->_controlBounds;
		float hminX = hull[0], hminY = hull[1], hmaxX = hull[2], hmaxY = hull[3];
		if (hminX > hmaxX) return false;// NaN.
		BonePose &bone = slot.getBone().getAppliedPose();
		float a = bone.getA(), b = bone.getB(), c = bone.getC(), d = bone.getD();
		float worldX = bone.getWorldX(), worldY = bone.getWorldY();
		float ax = a * hminX, bx = a * hmaxX, ay = b * hminY, by = b * hmaxY;
		float cx = c * hminX, dx = c * hmaxX, cy = d * hminY, dy = d * hmaxY;
		return pad(&skeleton, slot, NULL, deform.size() > 0 ? deform.buffer() : _vertices.buffer(), 0, unweighted,
				   MathUtil::min(ax, bx) + MathUtil::min(ay, by) + worldX, MathUtil::min(cx, dx) + MathUtil::min(cy, dy) + worldY,
				   MathUtil::max(ax, bx) + MathUtil::max(ay, by) + worldX, MathUtil::max(cx, dx) + MathUtil::max(cy, dy) + worldY, bounds, &scratch);
	}
	scratch.setSize(worldCount, 0);
	float *points = scratch.buffer();
	computeWorldVertices(skeleton, slot, 0, worldCount, points, 0);
	aabb(points, _controlLength, bounds);
	if (bounds[0] > bounds[2]) return false;// NaN.
	return pad(&skeleton, slot, points, NULL, 0, 0, bounds[0], bounds[1], bounds[2], bounds[3], bounds, NULL);
}

int ShapeAttachment::visibleLength(Slot &slot) {
	if (_controlLength == 0 || _styles.size() == 0) return -1;
	Array<float> &block = slot.getAppliedPose().getBlock();
	int length = -1;
	for (size_t i = 0, n = _styles.size(); i < n; i++) {
		Style *style = _styles[i];
		if (block[style->_blockIndex + Style::VISIBLE] == 0) continue;
		if (length == -1) length = _controlLength;
		Feather *feather = style->_feather;
		if (feather != NULL && !feather->_inner) length = MathUtil::max(length, feather->_anchor + 4);
	}
	return length;
}

bool ShapeAttachment::pad(Skeleton *skeleton, Slot &slot, float *world, float *local, int localOffset, int localLength, float minX, float minY,
						  float maxX, float maxY, float *bounds, Array<float> *scratch) {
	Array<float> &block = slot.getAppliedPose().getBlock();
	BonePose &bone = slot.getBone().getAppliedPose();
	float a = bone.getA(), b = bone.getB(), c = bone.getC(), d = bone.getD();
	float extentX = MathUtil::sqrt(a * a + b * b), extentY = MathUtil::sqrt(c * c + d * d);
	float padX = 0, padY = 0;
	for (size_t i = 0, n = _styles.size(); i < n; i++) {
		Style *style = _styles[i];
		if (block[style->_blockIndex + Style::VISIBLE] == 0) continue;
		Stroke *stroke = style->getRTTI().instanceOf(Stroke::rtti) ? static_cast<Stroke *>(style) : NULL;
		bool isLocal = style->getLocal();
		float fpadX = 0, fpadY = 0;
		Feather *feather = style->_feather;
		if (feather != NULL && !feather->_inner) {
			float ox, oy;
			int p = feather->_anchor;
			if (world != NULL) {
				ox = world[p + 2] - world[p];
				oy = world[p + 3] - world[p + 1];
			} else if (p + 4 <= localLength) {
				int q = localOffset + p;
				float lx = local[q + 2] - local[q], ly = local[q + 3] - local[q + 1];
				ox = a * lx + b * ly;
				oy = c * lx + d * ly;
			} else {
				scratch->setSize(4, 0);
				float *anchors = scratch->buffer();
				computeWorldVertices(*skeleton, slot, p, 4, anchors, 0);
				ox = anchors[2] - anchors[0];
				oy = anchors[3] - anchors[1];
			}
			float strength = MathUtil::max(block[style->_blockFeather], 0.0f);
			fpadX = strength * (isLocal ? extentX : 1) + MathUtil::abs(ox);
			fpadY = strength * (isLocal ? extentY : 1) + MathUtil::abs(oy);
		}
		if (stroke != NULL) {
			float reach = Stroke::reach(block[style->_blockIndex + Stroke::WIDTH], stroke->getJoin(),
										block[style->_blockIndex + Stroke::MITER_LIMIT]);
			padX = MathUtil::max(padX, reach * (isLocal ? extentX : 1) + fpadX);
			padY = MathUtil::max(padY, reach * (isLocal ? extentY : 1) + fpadY);
		} else {
			padX = MathUtil::max(padX, fpadX);
			padY = MathUtil::max(padY, fpadY);
		}
	}
	// TODO(render): the overloads with a post-world transform are not ported.
	bounds[0] = minX - padX;
	bounds[1] = minY - padY;
	bounds[2] = maxX + padX;
	bounds[3] = maxY + padY;
	return true;
}

Array<int> &ShapeAttachment::getCubicContours() {
	return _cubicContours;
}

void ShapeAttachment::setCubicContours(Array<int> &cubicContours) {
	_cubicContours.clearAndAddAll(cubicContours);
}

Array<float> &ShapeAttachment::getSplits() {
	return _splits;
}

void ShapeAttachment::setSplits(Array<float> &splits) {
	_splits.clearAndAddAll(splits);
}

Array<int> &ShapeAttachment::getCubicBones() {
	return _cubicBones;
}

void ShapeAttachment::setCubicBones(Array<int> &cubicBones) {
	_cubicBones.clearAndAddAll(cubicBones);
}

Array<float> &ShapeAttachment::getCubicVertices() {
	return _cubicVertices;
}

void ShapeAttachment::setCubicVertices(Array<float> &cubicVertices) {
	_cubicVertices.clearAndAddAll(cubicVertices);
}

int ShapeAttachment::getCubicWeightedVertexCount() {
	return _cubicWeightedVertexCount;
}

void ShapeAttachment::setCubicWeightedVertexCount(int cubicWeightedVertexCount) {
	_cubicWeightedVertexCount = cubicWeightedVertexCount;
}

Attachment &ShapeAttachment::copy() {
	ShapeAttachment *copy = new (__FILE__, __LINE__) ShapeAttachment(getName());
	VertexAttachment::copyTo(*copy);
	copy->_color.set(_color);
	copyStyles(_styles, copy->_styles);
	copy->_rigidContours.clearAndAddAll(_rigidContours);
	copy->_sourceShape = _sourceShape;
	copy->_contours.clearAndAddAll(_contours);
	copy->_splitContours.clearAndAddAll(_splitContours);
	copy->_controlLength = _controlLength;
	copy->_cubicContours.clearAndAddAll(_cubicContours);
	copy->_splits.clearAndAddAll(_splits);
	copy->_cubicBones.clearAndAddAll(_cubicBones);
	copy->_cubicVertices.clearAndAddAll(_cubicVertices);
	copy->_cubicWeightedVertexCount = _cubicWeightedVertexCount;
	copy->updateStyleBlock();
	copy->modified();
	return *copy;
}

void ShapeAttachment::computeContourBounds(float *points, int offset, Array<int> &contours, int controlLength, Array<int> *list,
										   Array<float> &bounds) {
	for (int ci = 0, cn = list == NULL ? (int) contours.size() : (int) list->size(); ci < cn; ci++)
		contourBounds(points, offset, contours, controlLength, list == NULL ? ci : (*list)[ci], bounds);
}

void ShapeAttachment::contourBounds(float *points, int offset, Array<int> &contours, int controlLength, int c, Array<float> &bounds) {
	int n = (int) contours.size(), b = c << 2;
	float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
	for (int i = offset + (contours[c] >> 1), end = offset + (c + 1 < n ? contours[c + 1] >> 1 : controlLength); i < end; i += 2) {
		float x = points[i], y = points[i + 1];
		if (x < minX) minX = x;
		if (x > maxX) maxX = x;
		if (y < minY) minY = y;
		if (y > maxY) maxY = y;
	}
	bounds[b] = minX;
	bounds[b + 1] = minY;
	bounds[b + 2] = maxX;
	bounds[b + 3] = maxY;
}

void ShapeAttachment::contourUnion(Array<float> &bounds, Array<int> *list, int count, float *output) {
	float minX = FLT_MAX, minY = FLT_MAX, maxX = -FLT_MAX, maxY = -FLT_MAX;
	for (int i = 0; i < count; i++) {
		int b = (list == NULL ? i : (*list)[i]) << 2;
		float v = bounds[b];
		if (v < minX) minX = v;
		v = bounds[b + 1];
		if (v < minY) minY = v;
		v = bounds[b + 2];
		if (v > maxX) maxX = v;
		v = bounds[b + 3];
		if (v > maxY) maxY = v;
	}
	output[0] = minX;
	output[1] = minY;
	output[2] = maxX;
	output[3] = maxY;
}
