#pragma once

struct Stage;
struct Rectangle;
struct PlacedObject;

class GimmickFactory {
public:
	static bool AddToStage(const PlacedObject& object, Stage& stage, const Rectangle* switchButtonRect = nullptr);

};