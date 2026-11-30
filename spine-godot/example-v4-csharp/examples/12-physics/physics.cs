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

using Godot;
using System;

public partial class physics : Node2D
{
	private SpineSprite celestial_circus;
	
	private float last_x = -1;
	private float last_y = -1;
	private bool isMouseOver = false;

	public override void _Ready()
	{
		celestial_circus = GetNode<SpineSprite>("celestial-circus");
		celestial_circus.GetAnimationState().SetAnimation("wind-idle", true, 0);
		celestial_circus.GetAnimationState().SetAnimation("eyeblink-long", true, 1);
		celestial_circus.GetAnimationState().SetAnimation("stars", true, 2);
	}

	public override void _Process(double delta)
	{	
		if (Input.IsMouseButtonPressed(MouseButton.Left) && isMouseOver){
			var pos = GetViewport().GetMousePosition();
			if(last_x != -1){
				var dx = pos.X - last_x;
				var dy = pos.Y - last_y;
				celestial_circus.GlobalPosition += new Vector2(dx, dy);
				celestial_circus.GetSkeleton().PhysicsTranslate(dx * 1 / celestial_circus.Scale.X, dy * 1 / celestial_circus.Scale.Y);
			}
			last_x = pos.X;
			last_y = pos.Y;
		}
		else{
			last_x = -1;
			last_y = -1;
		}
	}

	private void _on_area_2d_mouse_entered()
	{
		isMouseOver = true;
	}

	private void _on_area_2d_mouse_exited()
	{
		isMouseOver = false;
	}
}
