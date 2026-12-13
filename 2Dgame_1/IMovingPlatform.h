#pragma once
#include "raylib.h"
class IMovingPlatform {
public:
	virtual ~IMovingPlatform() = default;
	virtual Rectangle GetBounds() const = 0;
	virtual void UpdateMotion(float dt) = 0;
	virtual Vector2 GetDelta()const = 0;
};
