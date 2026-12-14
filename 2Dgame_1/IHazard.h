#pragma once
#include "raylib.h"
class IHazard {
public:
    virtual ~IHazard() = default;

    virtual bool HitPlayer(const Rectangle& player) const = 0;
};