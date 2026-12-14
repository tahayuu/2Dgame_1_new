#pragma once
#include "raylib.h"

// 危険物は接触判定のみを返す。死亡処理は Player 側で行う。
class IHazard {
public:
	virtual ~IHazard() = default;
	virtual bool HitPlayer(const Rectangle& player) const = 0;
};
