
/** Represents the result of casting a ray with the Line-of-sight behavior.
 * @see {@link https://www.construct.net/make-games/manuals/construct-3/scripting/scripting-reference/behavior-interfaces/line-of-sight | ILOSBehaviorInstance documentation } */
declare class ILOSBehaviorRay
{
	readonly didCollide: boolean;
	readonly hitX: number;
	readonly hitY: number;
	readonly hitZ: number;
	getHitPosition(): Vec2Arr;
	getHitPosition3d(): Vec3Arr;
	readonly hitDistance: number;
	readonly hitUid: number;
	getNormalX(length: number): number;
	getNormalY(length: number): number;
	getNormalZ(length: number): number;
	getNormal(length: number): Vec2Arr;
	getNormal3d(length: number): Vec3Arr;
	readonly normalAngle: number;
	getReflectionX(length: number): number;
	getReflectionY(length: number): number;
	getReflectionZ(length: number): number;
	getReflection(length: number): Vec2Arr;
	getReflection3d(length: number): Vec3Arr;
	readonly reflectionAngle: number;
}
