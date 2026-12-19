#include "GimmickAdapter.h"
#include "StageEditorInternal.h"

namespace {
    template<typename T>
    PlacedObject ConvertRectObject(const T& gimmick, EditorObjectType type) {
        PlacedObject object = {
            type,
            gimmick.rect
        };
        InitDefaultParams(object);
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
    PlacedObject o = ConvertRectObject(sb, EditorObjectType::SPIKE_BOUNCER);
    o.params[0] = sb.bounceVelosity.x;
    o.params[1] = sb.bounceVelosity.y;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const FallingPlatform& block) {
    PlacedObject o = ConvertRectObject(block, EditorObjectType::FALLING_PLATFORM);
    o.params[0] = block.fallDelay;
    o.params[1] = block.fallSpeed;
    o.params[2] = (float)block.detectMode;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MovePlatformX& block) {
    PlacedObject o = ConvertRectObject(block, EditorObjectType::MOVE_PLATFORM_X);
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
    PlacedObject o = ConvertRectObject(th, EditorObjectType::TRACKING_HAZARD);
    o.params[0] = th.speed;
    o.params[1] = th.trackingRange;
    o.params[2] = th.maxDistance;
    o.params[3] = th.returnToStart ? 1.0f : 0.0f;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const EventChanger& ec) {
    PlacedObject o = ConvertRectObject(ec, EditorObjectType::EVENT_CHANGER);
    o.params[0] = (float)ec.targetEventId;
    o.params[1] = (float)ec.changedSpriteId;
    o.params[2] = (float)ec.jumpMode;
    o.params[3] = ec.restoreOnExit ? 1.0f : 0.0f;
    o.params[4] = ec.oneShot ? 1.0f : 0.0f;
    o.params[5] = static_cast<float>(ec.inputSignalId);
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const DragPiece& piece) {

    PlacedObject o;
    o.type = EditorObjectType::DRAG_PIECE;
    o.rect = piece.initialRect;
    InitDefaultParams(o);

    o.params[0] = static_cast<float>(piece.groupId);
    o.params[1] = static_cast<float>(piece.pieceId);
    o.params[2] = static_cast<float>(piece.currentSlotId);
    o.params[3] = piece.returnOnMiss ? 1.0f : 0.0f;
    o.params[4] = piece.allowSwap ? 1.0f : 0.0f;
    o.params[5] = piece.lockOnSolve ? 1.0f : 0.0f;

    o.spriteId = piece.spriteId;
    o.rotation = piece.rotation;
    o.flipX = piece.flipX;
    o.flipY = piece.flipY;

    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const SnapSlot& slot) {

    PlacedObject o = ConvertRectObject(slot, EditorObjectType::SNAP_SLOT);

    o.params[0] = static_cast<float>(slot.groupId);
    o.params[1] = static_cast<float>(slot.slotId);
    o.params[2] = static_cast<float>(slot.requiredPieceId);
    o.params[3] = slot.snapRadius;
    o.params[4] = slot.showGuide ? 1.0f : 0.0f;
    o.params[5] = slot.lockOnCorrect ? 1.0f : 0.0f;

    o.spriteId = slot.spriteId;
    o.rotation = slot.rotation;
    o.flipX = slot.flipX;
    o.flipY = slot.flipY;

    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const DistanceTriggerPiece& trigger) {
    const DragPiece& piece = trigger.drag;
    PlacedObject o;

    o.type = EditorObjectType::DISTANCE_TRIGGER_PIECE;

    // プレイ中に動かされた位置ではなく
    // 初期配置位置をエディタへ戻す
    o.rect = piece.initialRect;
    InitDefaultParams(o);

    o.params[0] = static_cast<float>(trigger.outputSignalId);
    o.params[1] = trigger.detachDistance; o.params[2] = trigger.reattachDistance;
    o.params[3] = piece.returnOnMiss ? 1.0f : 0.0f;
    o.spriteId = piece.spriteId; o.rotation = piece.rotation; o.flipX = piece.flipX; o.flipY = piece.flipY;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const IcePlatform& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::ICE_PLATFORM);
    o.params[0] = value.friction; o.params[1] = value.iceAccel;
    o.params[2] = value.maxSlideSpeed; return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MoveDownPlatform& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::MOVE_DOWN_PLATFORM);
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const Magnet& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::MAGNET);
    o.params[0] = value.Force; o.params[1] = value.maxDistance;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const ClearBlock& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::CLEAR_BLOCK);
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const ClearBlockX& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::CLEAR_BLOCK_X);
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const JumpPlatfrom& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::JUMP_PLATFORM);
    o.params[0] = value.jumpVelocity.x;
    o.params[1] = value.jumpVelocity.y;
    o.params[2] = value.stopTimer;
    o.params[3] = value.delay;
    o.params[4] = value.withdraw;
    o.params[5] = value.jumpSpeed;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const KnockBackWall& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::KNOCKBACK_WALL);
    o.params[0] = value.knockBackVelocity.x;
    o.params[1] = value.knockBackVelocity.y;
    o.params[2] = value.withdraw;
    o.params[3] = value.delay;
    o.params[4] = value.limitStop;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const CirclePlatform& value) {
    float al = value.armLength;
    PlacedObject o = { EditorObjectType::CIRCLE_PLATFORM, { value.center.x - al, value.center.y - al, al * 2, al * 2 } };
    o.params[0] = value.radius;
    o.params[1] = value.angleSpeed;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MoveHazard& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::MOVE_HAZARD);
    o.params[0] = value.raiseHeight; o.params[1] = value.moveSpeed;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MoveHazardExtentionY& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::MOVE_HAZARD_EXT_Y);
    o.params[0] = value.raiseHeight;
    o.params[1] = value.moveSpeed;
    o.params[2] = (float)value.dir; // 1=上向き, -1=下向き
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MoveDownHazardExtentionY& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::MOVE_DOWN_HAZARD_EXT_Y);
    o.params[0] = value.raiseHeight;
    o.params[1] = value.moveSpeed;
    o.params[2] = value.tolelance;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MoveHazardRightX& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::MOVE_HAZARD_RIGHT_X);
    o.params[0] = value.raiseWidth; o.params[1] = value.moveSpeed;
    o.params[2] = value.delay;
    o.params[3] = (float)value.dir;
    o.params[4] = value.toleranceX;
    o.params[5] = value.toleranceY;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const MoveRotatingBall& value) {
    PlacedObject o = { EditorObjectType::MOVE_ROTATING_BALL,
    { value.center.x - value.armLength, value.center.y - value.armLength, value.armLength * 2, value.armLength * 2 } };
    o.params[0] = value.radius;
    o.params[1] = value.angularSpeed;
    o.params[2] = value.gravity;
    o.params[3] = value.reverse ? 1.0f : 0.0f;
    o.params[4] = value.armLength; // ★
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const RollingBall& value) {
    float r = value.radius > 0 ? value.radius : 15.0f;
    PlacedObject o = { EditorObjectType::ROLLING_BALL,
    { value.center.x - r, value.center.y - r, r * 2, r * 2 } };
    o.params[0] = r;
    o.params[1] = value.rollSpeed;
    o.params[2] = value.rollDerection;
    o.params[3] = value.waitForCursorClick ? 1.0f : 0.0f; // ★
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const UpRisingPlatform& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::UPRISING_PLATFORM);
    o.params[0] = value.riseDelay; o.params[1] = value.riseSpeed;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const UpDownPlatform& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::UP_DOWN_PLATFORM);
    o.params[0] = value.riseHeight; o.params[1] = value.riseSpeed;
    o.params[2] = value.fallSpeed;  o.params[3] = value.stopTimer;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const FallingText& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::FALLING_TEXT);
    o.params[0] = value.fallDelay;
    o.params[1] = value.gravity;
    o.params[2] = value.tolerance;
    o.params[3] = (float)value.fontSize;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const CommentBlock& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::COMMENT_BLOCK);
    o.params[0] = value.duration;
    o.text = value.message;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const Rectangle& value) {
    PlacedObject o = { EditorObjectType::DEATH_BLOCK, value };
    InitDefaultParams(o);
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const CursorBottom& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::CURSOR_BOTTOM);
    o.params[0] = (float)value.targetRollingBall;
    o.params[1] = value.oneShot ? 1.0f : 0.0f;
    o.params[2] = value.maxDistance;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const CraneLaunchPad& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::CRANE_LAUNCH_PAD);
    o.params[0] = value.launchVelY;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const TempFloor& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::TEMP_FLOOR);
    o.params[0] = value.showSec;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const TempFloorSwitch& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::TEMP_FLOOR_SWITCH);
    o.params[0] = (float)value.targetFloor;
    o.params[1] = value.oneShot ? 1.0f : 0.0f;
    return o;
}

PlacedObject GimmickAdapter::ToPlacedObject(const DecorArrow& value) {
    PlacedObject o = ConvertRectObject(value, EditorObjectType::DECOR_ARROW);
    o.params[0] = value.angleDeg;
    return o;
}
