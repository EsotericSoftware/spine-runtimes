
/** Represents an actively running timeline.
 * @see {@link https://www.construct.net/make-games/manuals/construct-3/scripting/scripting-reference/interfaces/itimelinestate | ITimelineState documentation } */
declare class ITimelineState extends ITimelineStateBase
{
	readonly name: string;

	resetHierarchies(): void;
}
