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

#ifndef Spine_ColorTimeline_h
#define Spine_ColorTimeline_h

#include <spine/CurveTimeline.h>
#include <spine/SlotTimeline.h>
#include <spine/GroupTimeline.h>
#include <spine/Color.h>

namespace spine {
	/// The base class for timelines that change a Color.
	class SP_API RGBATimeline : public CurveTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 5;

		RGBATimeline(size_t frameCount, size_t bezierCount);

		virtual ~RGBATimeline();

		/// Sets the time and color for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float r, float g, float b, float a);

	protected:
		int _apply(Color &color, Color &setup, float time, float alpha, MixFrom from, int lastFrame);
	};

	/// The base class for timelines that change the RGB of a Color.
	class SP_API RGBTimeline : public CurveTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 4;

		RGBTimeline(size_t frameCount, size_t bezierCount);

		virtual ~RGBTimeline();

		/// Sets the time and color for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float r, float g, float b);

	protected:
		int _apply(Color &color, Color &setup, float time, float alpha, MixFrom from, int lastFrame);
	};

	/// The base class for timelines that change the alpha of a Color.
	class SP_API AlphaTimeline : public CurveTimeline1 {
		RTTI_DECL

	public:
		AlphaTimeline(size_t frameCount, size_t bezierCount);

		virtual ~AlphaTimeline();

	protected:
		int _apply(Color &color, Color &setup, float time, float alpha, MixFrom from, int lastFrame);
	};

	/// The base class for timelines that change a light Color, alpha, and the RGB of a dark Color for tint black.
	class SP_API RGBA2Timeline : public CurveTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 8;

		RGBA2Timeline(size_t frameCount, size_t bezierCount);

		virtual ~RGBA2Timeline();

		/// Sets the time and color for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float r, float g, float b, float a, float r2, float g2, float b2);

	protected:
		int _apply(Color &light, Color &dark, Color &setupLight, Color &setupDark, float time, float alpha, MixFrom from, int lastFrame);
	};

	/// The base class for timelines that change the RGB of a light Color and a dark Color for tint black.
	class SP_API RGB2Timeline : public CurveTimeline {
		RTTI_DECL

	public:
		static const int ENTRIES = 7;

		RGB2Timeline(size_t frameCount, size_t bezierCount);

		virtual ~RGB2Timeline();

		/// Sets the time and color for the specified frame.
		/// @param frame Between 0 and frameCount, inclusive.
		/// @param time The frame time in seconds.
		void setFrame(int frame, float time, float r, float g, float b, float r2, float g2, float b2);

	protected:
		int _apply(Color &light, Color &dark, Color &setupLight, Color &setupDark, float time, float alpha, MixFrom from, int lastFrame);
	};

	/// Changes SlotPose::getColor().
	class SP_API SlotRGBATimeline : public RGBATimeline, public SlotTimeline {
		RTTI_DECL

	public:
		SlotRGBATimeline(size_t frameCount, size_t bezierCount, int slotIndex);

		virtual ~SlotRGBATimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _slotIndex;
	};

	/// Changes GroupPose::getColor().
	class SP_API GroupRGBATimeline : public RGBATimeline, public GroupTimeline {
		RTTI_DECL

	public:
		GroupRGBATimeline(size_t frameCount, size_t bezierCount, int groupIndex);

		virtual ~GroupRGBATimeline();

		virtual int getGroupIndex() override {
			return _groupIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _groupIndex;
	};

	/// Changes RGB for a slot's SlotPose::getColor().
	class SP_API SlotRGBTimeline : public RGBTimeline, public SlotTimeline {
		RTTI_DECL

	public:
		SlotRGBTimeline(size_t frameCount, size_t bezierCount, int slotIndex);

		virtual ~SlotRGBTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _slotIndex;
	};

	/// Changes RGB for a group's GroupPose::getColor().
	class SP_API GroupRGBTimeline : public RGBTimeline, public GroupTimeline {
		RTTI_DECL

	public:
		GroupRGBTimeline(size_t frameCount, size_t bezierCount, int groupIndex);

		virtual ~GroupRGBTimeline();

		virtual int getGroupIndex() override {
			return _groupIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _groupIndex;
	};

	/// Changes alpha for a slot's SlotPose::getColor().
	class SP_API SlotAlphaTimeline : public AlphaTimeline, public SlotTimeline {
		RTTI_DECL

	public:
		SlotAlphaTimeline(size_t frameCount, size_t bezierCount, int slotIndex);

		virtual ~SlotAlphaTimeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _slotIndex;
	};

	/// Changes alpha for a group's GroupPose::getColor().
	class SP_API GroupAlphaTimeline : public AlphaTimeline, public GroupTimeline {
		RTTI_DECL

	public:
		GroupAlphaTimeline(size_t frameCount, size_t bezierCount, int groupIndex);

		virtual ~GroupAlphaTimeline();

		virtual int getGroupIndex() override {
			return _groupIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _groupIndex;
	};

	/// Changes SlotPose::getColor() and SlotPose::getDarkColor() for tint black.
	class SP_API SlotRGBA2Timeline : public RGBA2Timeline, public SlotTimeline {
		RTTI_DECL

	public:
		SlotRGBA2Timeline(size_t frameCount, size_t bezierCount, int slotIndex);

		virtual ~SlotRGBA2Timeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _slotIndex;
	};

	/// Changes GroupPose::getColor() and GroupPose::getDarkColor() for tint black.
	class SP_API GroupRGBA2Timeline : public RGBA2Timeline, public GroupTimeline {
		RTTI_DECL

	public:
		GroupRGBA2Timeline(size_t frameCount, size_t bezierCount, int groupIndex);

		virtual ~GroupRGBA2Timeline();

		virtual int getGroupIndex() override {
			return _groupIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _groupIndex;
	};

	/// Changes RGB for a slot's SlotPose::getColor() and SlotPose::getDarkColor() for tint black.
	class SP_API SlotRGB2Timeline : public RGB2Timeline, public SlotTimeline {
		RTTI_DECL

	public:
		SlotRGB2Timeline(size_t frameCount, size_t bezierCount, int slotIndex);

		virtual ~SlotRGB2Timeline();

		virtual int getSlotIndex() override {
			return _slotIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _slotIndex;
	};

	/// Changes RGB for a group's GroupPose::getColor() and GroupPose::getDarkColor() for tint black.
	class SP_API GroupRGB2Timeline : public RGB2Timeline, public GroupTimeline {
		RTTI_DECL

	public:
		GroupRGB2Timeline(size_t frameCount, size_t bezierCount, int groupIndex);

		virtual ~GroupRGB2Timeline();

		virtual int getGroupIndex() override {
			return _groupIndex;
		}

		virtual int apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						  bool constrained, int lastFrame) override;

	private:
		int _groupIndex;
	};

}

#endif /* Spine_ColorTimeline_h */
