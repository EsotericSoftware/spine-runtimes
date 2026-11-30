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

package com.esotericsoftware.spine.gdx;

import static com.badlogic.gdx.graphics.GL20.*;
import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.Gdx;
import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.glutils.ShapeRenderer;
import com.badlogic.gdx.graphics.glutils.ShapeRenderer.ShapeType;
import com.badlogic.gdx.math.Vector2;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Disposable;
import com.badlogic.gdx.utils.FloatArray;

import com.esotericsoftware.spine.Bone;
import com.esotericsoftware.spine.BonePose;
import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.SkeletonBounds;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.BoundingBoxAttachment;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;
import com.esotericsoftware.spine.attachments.PathAttachment;
import com.esotericsoftware.spine.attachments.PointAttachment;
import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.attachments.ScissorAttachment;
import com.esotericsoftware.spine.vector.ShapeAttachment;

/** Renders debug lines for a skeleton. */
public class SkeletonRendererDebug implements Disposable {
	static public final Color boneLineColor = new Color(Color.RED);
	static public final Color boneOriginColor = new Color(Color.GREEN);
	static public final Color attachmentLineColor = new Color(0, 0, 1, 0.5f);
	static public final Color triangleLineColor = new Color(1, 0.64f, 0, 0.5f);
	static public final Color aabbColor = new Color(0, 1, 0, 0.5f);
	static public final Color shapeLineColor = new Color(0, 0.91f, 0.42f, 1);
	static public final Color shapeControlColor = new Color(0, 0.91f, 0.42f, 0.4f);

	private final ShapeRenderer shapes;
	private boolean ownsShapes;
	private boolean drawBones = true, drawRegionAttachments = true, drawBoundingBoxes = true, drawPoints = true;
	private boolean drawMeshHull = true, drawMeshTriangles = true, drawPaths = true, drawClipping = true, drawShapes = true;
	private final SkeletonBounds bounds = new SkeletonBounds();
	private float[] vertices = new float[32];
	private float scale = 1;
	private float boneWidth = 2;
	private final Vector2 temp1 = new Vector2(), temp2 = new Vector2();

	public SkeletonRendererDebug () {
		shapes = new ShapeRenderer();
		ownsShapes = true;
	}

	public SkeletonRendererDebug (ShapeRenderer shapes) {
		if (shapes == null) throw new IllegalArgumentException("shapes cannot be null.");
		this.shapes = shapes;
	}

	/** Call outside batch begin and end: leaves blending enabled with straight alpha blending. */
	public void draw (Skeleton skeleton) {
		if (skeleton == null) throw new IllegalArgumentException("skeleton cannot be null.");

		Gdx.gl.glEnable(GL_BLEND);
		Gdx.gl.glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		ShapeRenderer shapes = this.shapes;
		Bone[] bones = skeleton.getBones().items;
		Slot[] slots = skeleton.getSlots().items;
		int boneCount = skeleton.getBones().size, slotCount = skeleton.getSlots().size;

		shapes.begin(ShapeType.Filled);

		if (drawBones) {
			for (int i = 0; i < boneCount; i++) {
				Bone bone = bones[i];
				if (bone.getParent() == null || !bone.isActive()) continue;
				float length = bone.getData().getLength(), width = boneWidth;
				if (length == 0) {
					length = 8;
					width /= 2;
					shapes.setColor(boneOriginColor);
				} else
					shapes.setColor(boneLineColor);
				BonePose applied = bone.getAppliedPose();
				float x = length * applied.getA() + applied.getWorldX();
				float y = length * applied.getC() + applied.getWorldY();
				shapes.rectLine(applied.getWorldX(), applied.getWorldY(), x, y, width * scale);
			}
			shapes.x(skeleton.getX(), skeleton.getY(), 4 * scale);
		}

		if (drawPoints) {
			shapes.setColor(boneOriginColor);
			for (int i = 0; i < slotCount; i++) {
				Slot slot = slots[i];
				if (!slot.getBone().isActive()) continue;
				if (!(slot.getAppliedPose().getAttachment() instanceof PointAttachment point)) continue;
				point.computeWorldPosition(slot.getBone().getAppliedPose(), temp1);
				temp2.set(8, 0).rotate(point.computeWorldRotation(slot.getBone().getAppliedPose())).add(temp1);
				shapes.rectLine(temp1, temp2, boneWidth / 2 * scale);
			}
		}

		shapes.end();
		shapes.begin(ShapeType.Line);

		if (drawRegionAttachments) {
			shapes.setColor(attachmentLineColor);
			for (int i = 0; i < slotCount; i++) {
				Slot slot = slots[i];
				if (!slot.getBone().isActive()) continue;
				if (slot.getAppliedPose().getAttachment() instanceof RegionAttachment region) {
					float[] vertices = this.vertices;
					float[] offsets = region.getOffsets(slot.getAppliedPose());
					region.computeWorldVertices(slot, offsets, vertices, 0);
					shapes.line(vertices[0], vertices[1], vertices[2], vertices[3]);
					shapes.line(vertices[2], vertices[3], vertices[4], vertices[5]);
					shapes.line(vertices[4], vertices[5], vertices[6], vertices[7]);
					shapes.line(vertices[6], vertices[7], vertices[0], vertices[1]);
				}
			}
		}

		if (drawMeshHull || drawMeshTriangles) {
			for (int i = 0; i < slotCount; i++) {
				Slot slot = slots[i];
				if (!slot.getBone().isActive()) continue;
				if (!(slot.getAppliedPose().getAttachment() instanceof MeshAttachment mesh)) continue;
				float[] vertices = this.vertices = size(this.vertices, mesh.getWorldVerticesLength());
				mesh.computeWorldVertices(skeleton, slot, vertices, 0);
				short[] triangles = mesh.getTriangles();
				int hullLength = mesh.getHullLength();
				if (drawMeshTriangles) {
					shapes.setColor(triangleLineColor);
					for (int ii = 0, nn = triangles.length; ii < nn; ii += 3) {
						int v1 = triangles[ii] * 2, v2 = triangles[ii + 1] * 2, v3 = triangles[ii + 2] * 2;
						shapes.triangle(vertices[v1], vertices[v1 + 1], //
							vertices[v2], vertices[v2 + 1], //
							vertices[v3], vertices[v3 + 1] //
						);
					}
				}
				if (drawMeshHull && hullLength > 0) {
					shapes.setColor(attachmentLineColor);
					float lastX = vertices[hullLength - 2], lastY = vertices[hullLength - 1];
					for (int ii = 0, nn = hullLength; ii < nn; ii += 2) {
						float x = vertices[ii], y = vertices[ii + 1];
						shapes.line(x, y, lastX, lastY);
						lastX = x;
						lastY = y;
					}
				}
			}
		}

		if (drawBoundingBoxes) {
			SkeletonBounds bounds = this.bounds;
			bounds.update(skeleton, true);
			shapes.setColor(aabbColor);
			shapes.rect(bounds.getMinX(), bounds.getMinY(), bounds.getWidth(), bounds.getHeight());
			Array<FloatArray> polygons = bounds.getPolygons();
			Array<BoundingBoxAttachment> boxes = bounds.getBoundingBoxes();
			for (int i = 0, n = polygons.size; i < n; i++) {
				FloatArray polygon = polygons.items[i];
				shapes.setColor(boxes.items[i].getColor());
				shapes.polygon(polygon.items, 0, polygon.size);
			}
		}

		if (drawClipping) {
			for (int i = 0; i < slotCount; i++) {
				Slot slot = slots[i];
				if (!slot.getBone().isActive()) continue;
				Attachment attachment = slot.getAppliedPose().getAttachment();
				if (attachment instanceof ScissorAttachment scissor) {
					float[] rect = this.vertices = size(this.vertices, 4);
					scissor.computeWorldRectangle(skeleton, slot, rect, 0);
					shapes.setColor(scissor.getColor());
					shapes.rect(rect[0], rect[1], rect[2] - rect[0], rect[3] - rect[1]);
					continue;
				}
				if (!(attachment instanceof ClippingAttachment clip)) continue;
				int nn = clip.getWorldVerticesLength();
				float[] vertices = this.vertices = size(this.vertices, nn);
				clip.computeWorldVertices(skeleton, slot, vertices, 0);
				shapes.setColor(clip.getColor());
				for (int ii = 2; ii < nn; ii += 2)
					shapes.line(vertices[ii - 2], vertices[ii - 1], vertices[ii], vertices[ii + 1]);
				shapes.line(vertices[0], vertices[1], vertices[nn - 2], vertices[nn - 1]);
			}
		}

		if (drawPaths) {
			for (int i = 0; i < slotCount; i++) {
				Slot slot = slots[i];
				if (!slot.getBone().isActive()) continue;
				if (!(slot.getAppliedPose().getAttachment() instanceof PathAttachment path)) continue;
				int nn = path.getWorldVerticesLength();
				float[] vertices = this.vertices = size(this.vertices, nn);
				path.computeWorldVertices(skeleton, slot, vertices, 0);
				Color color = path.getColor();
				float x1 = vertices[2], y1 = vertices[3], x2 = 0, y2 = 0;
				if (path.getClosed()) {
					shapes.setColor(color);
					float cx1 = vertices[0], cy1 = vertices[1], cx2 = vertices[nn - 2], cy2 = vertices[nn - 1];
					x2 = vertices[nn - 4];
					y2 = vertices[nn - 3];
					shapes.curve(x1, y1, cx1, cy1, cx2, cy2, x2, y2, 32);
					shapes.setColor(Color.LIGHT_GRAY);
					shapes.line(x1, y1, cx1, cy1);
					shapes.line(x2, y2, cx2, cy2);
				}
				nn -= 4;
				for (int ii = 4; ii < nn; ii += 6) {
					float cx1 = vertices[ii], cy1 = vertices[ii + 1], cx2 = vertices[ii + 2], cy2 = vertices[ii + 3];
					x2 = vertices[ii + 4];
					y2 = vertices[ii + 5];
					shapes.setColor(color);
					shapes.curve(x1, y1, cx1, cy1, cx2, cy2, x2, y2, 32);
					shapes.setColor(Color.LIGHT_GRAY);
					shapes.line(x1, y1, cx1, cy1);
					shapes.line(x2, y2, cx2, cy2);
					x1 = x2;
					y1 = y2;
				}
			}
		}

		if (drawShapes) {
			for (int i = 0; i < slotCount; i++) {
				Slot slot = slots[i];
				if (!slot.getBone().isActive()) continue;
				if (!(slot.getAppliedPose().getAttachment() instanceof ShapeAttachment shape)) continue;
				int nn = shape.getControlLength();
				float[] vertices = this.vertices = size(this.vertices, nn);
				shape.computeWorldVertices(skeleton, slot, 0, nn, vertices, 0);
				int[] contours = shape.getContours(), split = shape.getSplitContours();
				for (int ii = 0, cn = contours.length, si = 0; ii < cn; ii++) {
					int contour = contours[ii], start = contour >> 1, end = (ii + 1 < cn ? contours[ii + 1] >> 1 : nn) - 2;
					shapes.setColor(shapeControlColor);
					for (int p = start; p < end; p += 2)
						shapes.line(vertices[p], vertices[p + 1], vertices[p + 2], vertices[p + 3]);
					shapes.setColor(shapeLineColor);
					if ((contour & 1) != 0) shapes.line(vertices[end], vertices[end + 1], vertices[start], vertices[start + 1]);
					if (split != null && si < split.length && split[si] == ii) {
						si++;
						for (int p = start; p < end; p += 6) {
							shapes.curve(vertices[p], vertices[p + 1], vertices[p + 2], vertices[p + 3], vertices[p + 4],
								vertices[p + 5], vertices[p + 6], vertices[p + 7], 16);
						}
						continue;
					}
					for (int p = start; p < end; p += 4) {
						float x1 = vertices[p], y1 = vertices[p + 1], cx = vertices[p + 2], cy = vertices[p + 3];
						float x2 = vertices[p + 4], y2 = vertices[p + 5];
						shapes.curve(x1, y1, (x1 + cx * 2) / 3, (y1 + cy * 2) / 3, (x2 + cx * 2) / 3, (y2 + cy * 2) / 3, x2, y2, 16);
					}
				}
			}
		}

		shapes.end();
		shapes.begin(ShapeType.Filled);

		if (drawBones) {
			shapes.setColor(boneOriginColor);
			for (int i = 0; i < boneCount; i++) {
				Bone bone = bones[i];
				if (!bone.isActive()) continue;
				shapes.circle(bone.getAppliedPose().getWorldX(), bone.getAppliedPose().getWorldY(), 3 * scale, 8);
			}
		}

		if (drawPoints) {
			shapes.setColor(boneOriginColor);
			for (int i = 0; i < slotCount; i++) {
				Slot slot = slots[i];
				if (!slot.getBone().isActive()) continue;
				if (!(slot.getAppliedPose().getAttachment() instanceof PointAttachment point)) continue;
				point.computeWorldPosition(slot.getBone().getAppliedPose(), temp1);
				shapes.circle(temp1.x, temp1.y, 3 * scale, 8);
			}
		}

		shapes.end();
	}

	public ShapeRenderer getShapeRenderer () {
		return shapes;
	}

	public void setBones (boolean bones) {
		drawBones = bones;
	}

	public void setScale (float scale) {
		this.scale = scale;
	}

	public void setRegionAttachments (boolean regionAttachments) {
		drawRegionAttachments = regionAttachments;
	}

	public void setBoundingBoxes (boolean boundingBoxes) {
		drawBoundingBoxes = boundingBoxes;
	}

	public void setMeshHull (boolean meshHull) {
		drawMeshHull = meshHull;
	}

	public void setMeshTriangles (boolean meshTriangles) {
		drawMeshTriangles = meshTriangles;
	}

	public void setPaths (boolean paths) {
		drawPaths = paths;
	}

	public void setPoints (boolean points) {
		drawPoints = points;
	}

	public void setClipping (boolean clipping) {
		drawClipping = clipping;
	}

	public void setShapes (boolean shapes) {
		drawShapes = shapes;
	}

	/** Disposes the shape renderer, if this created it. */
	public void dispose () {
		if (ownsShapes) shapes.dispose();
	}
}
