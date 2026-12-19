#include "GimmickFactory.h"
#include "StageEditor.h"

bool GimmickFactory::AddToStage(
    const PlacedObject& object, Stage& stage) {

    switch (object.type) {

        case EditorObjectType::TOUCH_BREAK_BLOCK:
        {
            TouchBreakBlock block{};

            block.rect = object.rect;
            block.triggered = false;
            block.isBroken = false;
            block.timer = 0.0f;

            return stage.touchBreakBlocks.Add(block);
        }

        default:
        return false;


        case EditorObjectType::BOTTOM_BREAK_BLOCK:
        {
            BottomBreakBlock block{};
            block.rect = object.rect;
            return stage.bottomBreakBlocks.Add(block);
        }

        case EditorObjectType::BREAKABLE_BLOCK:
        {
            BreakableBlock block{};

            block.rect = object.rect;
            block.isBroken = false;

            return stage.breakableBlocks.Add(block);
        }

        case EditorObjectType::GRAVITY_BLOCK:
        {
            GravityBlock block{};

            block.rect = object.rect;
            return stage.gravityBlocks.Add(block);
        }
    }
}