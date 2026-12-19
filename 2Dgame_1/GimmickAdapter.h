#pragma once
struct PlacedObject;
struct TouchBreakBlock;
struct BottomBreakBlock;
struct BreakableBlock;
struct GravityBlock;

class GimmickAdapter {
public:
	static PlacedObject ToPlacedObject(const TouchBreakBlock& block);
	static PlacedObject ToPlacedObject(const BottomBreakBlock& block);
	static PlacedObject ToPlacedObject(const BreakableBlock& block);
	static PlacedObject ToPlacedObject(const GravityBlock& block);
};