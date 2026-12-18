declare class ISpriteObjectType<InstType extends IInstance = IInstance> extends IObjectType<InstType>
{
	getAnimation(name: string): IAnimation | null;
	getAllAnimations(): IAnimation[];

	addAnimation(animName: string): IAnimation;
	removeAnimation(animName: string): void;

	addAnimationFrame(animName: string, where: number): IAnimationFrame;
	removeAnimationFrame(animName: string, where: number): void;
}