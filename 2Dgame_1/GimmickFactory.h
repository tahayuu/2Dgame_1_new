#pragma once

struct Stage;
struct PlacedObject;

class GimmickFactory {
public:
	static bool AddToStage(const PlacedObject& object,Stage& stage);

};