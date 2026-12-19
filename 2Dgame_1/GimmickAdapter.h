#pragma once
struct PlacedObject;
struct TouchBreakBlock;
struct BottomBreakBlock;
struct BreakableBlock;
struct GravityBlock;

struct ItemBlock;
struct SpikeBouncer;
struct FallingPlatform;
struct MovePlatformX;
struct RotatingBall;
struct TrackingHazard;
struct EventChanger;
struct DragPiece;
struct SnapSlot;
struct DistanceTriggerPiece;
class GimmickAdapter {
public:
	static PlacedObject ToPlacedObject(const TouchBreakBlock& block);
	static PlacedObject ToPlacedObject(const BottomBreakBlock& block);
	static PlacedObject ToPlacedObject(const BreakableBlock& block);
	static PlacedObject ToPlacedObject(const GravityBlock& block);
    static PlacedObject ToPlacedObject(const ItemBlock& block);
    static PlacedObject ToPlacedObject(const SpikeBouncer& sb);
    static PlacedObject ToPlacedObject(const FallingPlatform& block);
    static PlacedObject ToPlacedObject(const MovePlatformX& block);
    static PlacedObject ToPlacedObject(const RotatingBall& b);
    static PlacedObject ToPlacedObject(const TrackingHazard& th);
    static PlacedObject ToPlacedObject(const EventChanger& ec);
    static PlacedObject ToPlacedObject(const DragPiece& piece);
    static PlacedObject ToPlacedObject(const SnapSlot& slot);
    static PlacedObject ToPlacedObject(const DistanceTriggerPiece& trigger);
};
