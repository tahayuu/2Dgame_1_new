#include "GimmickAdapter.h"
#include "StageEditorInternal.h"

namespace {
    template<typename T>
    PlacedObject ConvertRectObject(const T& gimmick, EditorObjectType type, bool initializeDefaults = true) {
        PlacedObject object = {
            type,
            gimmick.rect
        };
        if (initializeDefaults) InitDefaultParams(object);
        return object;
    }
}

PlacedObject GimmickAdapter::ToPlacedObject(const TouchBreakBlock& block) {
    return ConvertRectObject(block,EditorObjectType::TOUCH_BREAK_BLOCK);
}


PlacedObject GimmickAdapter::ToPlacedObject(const BottomBreakBlock& block) {
    return ConvertRectObject(block, EditorObjectType::BOTTOM_BREAK_BLOCK);
}


PlacedObject GimmickAdapter::ToPlacedObject(const BreakableBlock& block) {
    return ConvertRectObject(block, EditorObjectType::BREAKABLE_BLOCK);
}


PlacedObject GimmickAdapter::ToPlacedObject(const GravityBlock& block) {
    return ConvertRectObject(block, EditorObjectType::GRAVITY_BLOCK);
}

PlacedObject GimmickAdapter::ToPlacedObject(const ItemBlock& block) {
    PlacedObject o = ConvertRectObject(block, EditorObjectType::ITEM_BLOCK);
    o.params[0] = static_cast<float>(block.spawnType);
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const SpikeBouncer& sb) {
    PlacedObject o = ConvertRectObject(sb, EditorObjectType::SPIKE_BOUNCER, false);
    o.params[0] = sb.bounceVelosity.x;
    o.params[1] = sb.bounceVelosity.y;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const FallingPlatform& block) {
    PlacedObject o = ConvertRectObject(block, EditorObjectType::FALLING_PLATFORM, false);
    o.params[0] = block.fallDelay;
    o.params[1] = block.fallSpeed;
    o.params[2] = (float)block.detectMode;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MovePlatformX& block) {
    PlacedObject o = ConvertRectObject(block, EditorObjectType::MOVE_PLATFORM_X, false);
    o.params[0] = block.moveSpeed; o.params[1] = block.moveDistance;
    o.params[2] = block.delay; return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const RotatingBall& b) {
    PlacedObject o = { EditorObjectType::ROTATING_BALL,
    { b.center.x - b.armLength, b.center.y - b.armLength, b.armLength * 2, b.armLength * 2 } };
    o.params[0] = b.radius;
    o.params[1] = b.angularSpeed;
    o.params[2] = b.armLength; // ★
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const TrackingHazard& th) {
    PlacedObject o = ConvertRectObject(th, EditorObjectType::TRACKING_HAZARD, false);
    o.params[0] = th.speed;
    o.params[1] = th.trackingRange;
    o.params[2] = th.maxDistance;
    o.params[3] = th.returnToStart ? 1.0f : 0.0f;
    return o;
}
