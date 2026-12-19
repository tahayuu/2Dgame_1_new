#pragma once
#include "GimmickAdapter.h"
#include "GimmickFactory.h"
#include "StageEditorInternal.h"
#include <cmath>
#include <iostream>
#include <memory>
inline int RunGimmickRoundTripTests() {
    auto stage = std::make_unique<Stage>();
    auto second = std::make_unique<Stage>();
    int failures = 0;
    auto check = [&](bool ok, const char* name) {
        if (!ok) { ++failures; std::cerr << "FAIL: " << name << '\n'; }
    };
    auto equal = [](const PlacedObject& a, const PlacedObject& b) {
        auto near = [](float x, float y) { return std::fabs(x-y) < 0.001f; };
        if (a.type != b.type || !near(a.rect.x,b.rect.x) || !near(a.rect.y,b.rect.y) ||
            !near(a.rect.width,b.rect.width) || !near(a.rect.height,b.rect.height) ||
            a.text != b.text || a.spriteId != b.spriteId || !near(a.rotation,b.rotation) ||
            a.flipX != b.flipX || a.flipY != b.flipY) return false;
        for (int i=0; i<MAX_OBJ_PARAMS; ++i) if (!near(a.params[i],b.params[i])) return false;
        return true;
    };
    {
        PlacedObject input{EditorObjectType::TOUCH_BREAK_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->touchBreakBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->touchBreakBlocks.GetInitial(0));
                check(equal(a,b), "TOUCH_BREAK_BLOCK canonical round trip");
            } else check(false, "TOUCH_BREAK_BLOCK second Add");
        } else check(false, "TOUCH_BREAK_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::BOTTOM_BREAK_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->bottomBreakBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->bottomBreakBlocks.GetInitial(0));
                check(equal(a,b), "BOTTOM_BREAK_BLOCK canonical round trip");
            } else check(false, "BOTTOM_BREAK_BLOCK second Add");
        } else check(false, "BOTTOM_BREAK_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::BREAKABLE_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->breakableBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->breakableBlocks.GetInitial(0));
                check(equal(a,b), "BREAKABLE_BLOCK canonical round trip");
            } else check(false, "BREAKABLE_BLOCK second Add");
        } else check(false, "BREAKABLE_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::GRAVITY_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->gravityBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->gravityBlocks.GetInitial(0));
                check(equal(a,b), "GRAVITY_BLOCK canonical round trip");
            } else check(false, "GRAVITY_BLOCK second Add");
        } else check(false, "GRAVITY_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::ITEM_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->itemBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->itemBlocks.GetInitial(0));
                check(equal(a,b), "ITEM_BLOCK canonical round trip");
            } else check(false, "ITEM_BLOCK second Add");
        } else check(false, "ITEM_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::ICE_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->icePlatforms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->icePlatforms.GetInitial(0));
                check(equal(a,b), "ICE_PLATFORM canonical round trip");
            } else check(false, "ICE_PLATFORM second Add");
        } else check(false, "ICE_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_DOWN_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->moveDownPlatforms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->moveDownPlatforms.GetInitial(0));
                check(equal(a,b), "MOVE_DOWN_PLATFORM canonical round trip");
            } else check(false, "MOVE_DOWN_PLATFORM second Add");
        } else check(false, "MOVE_DOWN_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::MAGNET, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->magnets.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->magnets.GetInitial(0));
                check(equal(a,b), "MAGNET canonical round trip");
            } else check(false, "MAGNET second Add");
        } else check(false, "MAGNET first Add");
    }
    {
        PlacedObject input{EditorObjectType::CLEAR_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->clearBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->clearBlocks.GetInitial(0));
                check(equal(a,b), "CLEAR_BLOCK canonical round trip");
            } else check(false, "CLEAR_BLOCK second Add");
        } else check(false, "CLEAR_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::CLEAR_BLOCK_X, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->clearBlocksX.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->clearBlocksX.GetInitial(0));
                check(equal(a,b), "CLEAR_BLOCK_X canonical round trip");
            } else check(false, "CLEAR_BLOCK_X second Add");
        } else check(false, "CLEAR_BLOCK_X first Add");
    }
    {
        PlacedObject input{EditorObjectType::JUMP_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->jumpPlatfroms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->jumpPlatfroms.GetInitial(0));
                check(equal(a,b), "JUMP_PLATFORM canonical round trip");
            } else check(false, "JUMP_PLATFORM second Add");
        } else check(false, "JUMP_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::KNOCKBACK_WALL, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->knockBackWalls.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->knockBackWalls.GetInitial(0));
                check(equal(a,b), "KNOCKBACK_WALL canonical round trip");
            } else check(false, "KNOCKBACK_WALL second Add");
        } else check(false, "KNOCKBACK_WALL first Add");
    }
    {
        PlacedObject input{EditorObjectType::CIRCLE_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->circlePlatforms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->circlePlatforms.GetInitial(0));
                check(equal(a,b), "CIRCLE_PLATFORM canonical round trip");
            } else check(false, "CIRCLE_PLATFORM second Add");
        } else check(false, "CIRCLE_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_PLATFORM_X, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->movePlatformsX.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->movePlatformsX.GetInitial(0));
                check(equal(a,b), "MOVE_PLATFORM_X canonical round trip");
            } else check(false, "MOVE_PLATFORM_X second Add");
        } else check(false, "MOVE_PLATFORM_X first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_HAZARD, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->moveHazards.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->moveHazards.GetInitial(0));
                check(equal(a,b), "MOVE_HAZARD canonical round trip");
            } else check(false, "MOVE_HAZARD second Add");
        } else check(false, "MOVE_HAZARD first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_HAZARD_EXT_Y, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->moveHazardsExtY.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->moveHazardsExtY.GetInitial(0));
                check(equal(a,b), "MOVE_HAZARD_EXT_Y canonical round trip");
            } else check(false, "MOVE_HAZARD_EXT_Y second Add");
        } else check(false, "MOVE_HAZARD_EXT_Y first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_DOWN_HAZARD_EXT_Y, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->moveDownHazardsExtY.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->moveDownHazardsExtY.GetInitial(0));
                check(equal(a,b), "MOVE_DOWN_HAZARD_EXT_Y canonical round trip");
            } else check(false, "MOVE_DOWN_HAZARD_EXT_Y second Add");
        } else check(false, "MOVE_DOWN_HAZARD_EXT_Y first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_HAZARD_RIGHT_X, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->moveHazardsRight.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->moveHazardsRight.GetInitial(0));
                check(equal(a,b), "MOVE_HAZARD_RIGHT_X canonical round trip");
            } else check(false, "MOVE_HAZARD_RIGHT_X second Add");
        } else check(false, "MOVE_HAZARD_RIGHT_X first Add");
    }
    {
        PlacedObject input{EditorObjectType::TRACKING_HAZARD, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->trackingHazards.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->trackingHazards.GetInitial(0));
                check(equal(a,b), "TRACKING_HAZARD canonical round trip");
            } else check(false, "TRACKING_HAZARD second Add");
        } else check(false, "TRACKING_HAZARD first Add");
    }
    {
        PlacedObject input{EditorObjectType::ROTATING_BALL, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->rotatingBalls.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->rotatingBalls.GetInitial(0));
                check(equal(a,b), "ROTATING_BALL canonical round trip");
            } else check(false, "ROTATING_BALL second Add");
        } else check(false, "ROTATING_BALL first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_ROTATING_BALL, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->moveRotatingBalls.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->moveRotatingBalls.GetInitial(0));
                check(equal(a,b), "MOVE_ROTATING_BALL canonical round trip");
            } else check(false, "MOVE_ROTATING_BALL second Add");
        } else check(false, "MOVE_ROTATING_BALL first Add");
    }
    {
        PlacedObject input{EditorObjectType::ROLLING_BALL, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->rollingBalls.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->rollingBalls.GetInitial(0));
                check(equal(a,b), "ROLLING_BALL canonical round trip");
            } else check(false, "ROLLING_BALL second Add");
        } else check(false, "ROLLING_BALL first Add");
    }
    {
        PlacedObject input{EditorObjectType::FALLING_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->fallingPlatforms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->fallingPlatforms.GetInitial(0));
                check(equal(a,b), "FALLING_PLATFORM canonical round trip");
            } else check(false, "FALLING_PLATFORM second Add");
        } else check(false, "FALLING_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::UPRISING_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->upRisingPlatforms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->upRisingPlatforms.GetInitial(0));
                check(equal(a,b), "UPRISING_PLATFORM canonical round trip");
            } else check(false, "UPRISING_PLATFORM second Add");
        } else check(false, "UPRISING_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::UP_DOWN_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->upDouwnPlatforms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->upDouwnPlatforms.GetInitial(0));
                check(equal(a,b), "UP_DOWN_PLATFORM canonical round trip");
            } else check(false, "UP_DOWN_PLATFORM second Add");
        } else check(false, "UP_DOWN_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::FALLING_TEXT, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->fallingTexts.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->fallingTexts.GetInitial(0));
                check(equal(a,b), "FALLING_TEXT canonical round trip");
            } else check(false, "FALLING_TEXT second Add");
        } else check(false, "FALLING_TEXT first Add");
    }
    {
        PlacedObject input{EditorObjectType::COMMENT_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        input.text = "round trip";
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->commentBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->commentBlocks.GetInitial(0));
                check(equal(a,b), "COMMENT_BLOCK canonical round trip");
            } else check(false, "COMMENT_BLOCK second Add");
        } else check(false, "COMMENT_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::DEATH_BLOCK, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->deathBlocks.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->deathBlocks.GetInitial(0));
                check(equal(a,b), "DEATH_BLOCK canonical round trip");
            } else check(false, "DEATH_BLOCK second Add");
        } else check(false, "DEATH_BLOCK first Add");
    }
    {
        PlacedObject input{EditorObjectType::CURSOR_BOTTOM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->cursorBottoms.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->cursorBottoms.GetInitial(0));
                check(equal(a,b), "CURSOR_BOTTOM canonical round trip");
            } else check(false, "CURSOR_BOTTOM second Add");
        } else check(false, "CURSOR_BOTTOM first Add");
    }
    {
        PlacedObject input{EditorObjectType::SPIKE_BOUNCER, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->spikeBouncers.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->spikeBouncers.GetInitial(0));
                check(equal(a,b), "SPIKE_BOUNCER canonical round trip");
            } else check(false, "SPIKE_BOUNCER second Add");
        } else check(false, "SPIKE_BOUNCER first Add");
    }
    {
        PlacedObject input{EditorObjectType::CRANE_LAUNCH_PAD, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->craneLaunchPads.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->craneLaunchPads.GetInitial(0));
                check(equal(a,b), "CRANE_LAUNCH_PAD canonical round trip");
            } else check(false, "CRANE_LAUNCH_PAD second Add");
        } else check(false, "CRANE_LAUNCH_PAD first Add");
    }
    {
        PlacedObject input{EditorObjectType::TEMP_FLOOR, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->tempFloors.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->tempFloors.GetInitial(0));
                check(equal(a,b), "TEMP_FLOOR canonical round trip");
            } else check(false, "TEMP_FLOOR second Add");
        } else check(false, "TEMP_FLOOR first Add");
    }
    {
        PlacedObject input{EditorObjectType::TEMP_FLOOR_SWITCH, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->tempFloorSwitches.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->tempFloorSwitches.GetInitial(0));
                check(equal(a,b), "TEMP_FLOOR_SWITCH canonical round trip");
            } else check(false, "TEMP_FLOOR_SWITCH second Add");
        } else check(false, "TEMP_FLOOR_SWITCH first Add");
    }
    {
        PlacedObject input{EditorObjectType::DECOR_ARROW, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->decorArrows.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->decorArrows.GetInitial(0));
                check(equal(a,b), "DECOR_ARROW canonical round trip");
            } else check(false, "DECOR_ARROW second Add");
        } else check(false, "DECOR_ARROW first Add");
    }
    {
        PlacedObject input{EditorObjectType::EVENT_CHANGER, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->eventChangers.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->eventChangers.GetInitial(0));
                check(equal(a,b), "EVENT_CHANGER canonical round trip");
            } else check(false, "EVENT_CHANGER second Add");
        } else check(false, "EVENT_CHANGER first Add");
    }
    {
        PlacedObject input{EditorObjectType::DRAG_PIECE, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->dragPieces.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->dragPieces.GetInitial(0));
                check(equal(a,b), "DRAG_PIECE canonical round trip");
            } else check(false, "DRAG_PIECE second Add");
        } else check(false, "DRAG_PIECE first Add");
    }
    {
        PlacedObject input{EditorObjectType::SNAP_SLOT, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->snapSlots.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->snapSlots.GetInitial(0));
                check(equal(a,b), "SNAP_SLOT canonical round trip");
            } else check(false, "SNAP_SLOT second Add");
        } else check(false, "SNAP_SLOT first Add");
    }
    {
        PlacedObject input{EditorObjectType::DISTANCE_TRIGGER_PIECE, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::ToPlacedObject(stage->distanceTriggerPieces.GetInitial(0));
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::ToPlacedObject(second->distanceTriggerPieces.GetInitial(0));
                check(equal(a,b), "DISTANCE_TRIGGER_PIECE canonical round trip");
            } else check(false, "DISTANCE_TRIGGER_PIECE second Add");
        } else check(false, "DISTANCE_TRIGGER_PIECE first Add");
    }
    {
        PlacedObject input{EditorObjectType::PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromPlatform(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromPlatform(*second, 0);
                check(equal(a,b), "PLATFORM canonical round trip");
                
            } else check(false, "PLATFORM second Add");
        } else check(false, "PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::BACK_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromBackPlatform(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromBackPlatform(*second, 0);
                check(equal(a,b), "BACK_PLATFORM canonical round trip");
                
            } else check(false, "BACK_PLATFORM second Add");
        } else check(false, "BACK_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::HAZARD, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromHazard(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromHazard(*second, 0);
                check(equal(a,b), "HAZARD canonical round trip");
                
            } else check(false, "HAZARD second Add");
        } else check(false, "HAZARD first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVE_UP_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromMoveUpPlatform(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromMoveUpPlatform(*second, 0);
                check(equal(a,b), "MOVE_UP_PLATFORM canonical round trip");
                
            } else check(false, "MOVE_UP_PLATFORM second Add");
        } else check(false, "MOVE_UP_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::BATTERY_HUMAN, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromBatteryHuman(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromBatteryHuman(*second, 0);
                check(equal(a,b), "BATTERY_HUMAN canonical round trip");
                
            } else check(false, "BATTERY_HUMAN second Add");
        } else check(false, "BATTERY_HUMAN first Add");
    }
    {
        PlacedObject input{EditorObjectType::CURSOR_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromCursorPlatform(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromCursorPlatform(*second, 0);
                check(equal(a,b), "CURSOR_PLATFORM canonical round trip");
                
            } else check(false, "CURSOR_PLATFORM second Add");
        } else check(false, "CURSOR_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::SPLIT_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromSplitPlatform(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromSplitPlatform(*second, 0);
                check(equal(a,b), "SPLIT_PLATFORM canonical round trip");
                
            } else check(false, "SPLIT_PLATFORM second Add");
        } else check(false, "SPLIT_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::MOVEPLATFORMYXY, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromMovePlatformYXY(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromMovePlatformYXY(*second, 0);
                check(equal(a,b), "MOVEPLATFORMYXY canonical round trip");
                
            } else check(false, "MOVEPLATFORMYXY second Add");
        } else check(false, "MOVEPLATFORMYXY first Add");
    }
    {
        PlacedObject input{EditorObjectType::SWITCH_PLATFORM, {100,200,80,80}};
        InitDefaultParams(input);
        Rectangle button{120, 150, 40, 40};
        if (GimmickFactory::AddToStage(input,*stage, &button)) {
            auto a = GimmickAdapter::FromSwitchPlatform(*stage, 0);
            auto btn = GimmickAdapter::FromSwitchButton(*stage, 0);
            check(btn.rect.x == button.x && btn.rect.y == button.y, "switch button position");
            if (GimmickFactory::AddToStage(a,*second, &btn.rect)) {
                auto b = GimmickAdapter::FromSwitchPlatform(*second, 0);
                check(equal(a,b), "SWITCH_PLATFORM canonical round trip");
                check(equal(btn, GimmickAdapter::FromSwitchButton(*second, 0)), "SWITCH_BUTTON round trip");
            } else check(false, "SWITCH_PLATFORM second Add");
        } else check(false, "SWITCH_PLATFORM first Add");
    }
    {
        PlacedObject input{EditorObjectType::EXIT_DOOR, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromExitDoor(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromExitDoor(*second, 0);
                check(equal(a,b), "EXIT_DOOR canonical round trip");
                
            } else check(false, "EXIT_DOOR second Add");
        } else check(false, "EXIT_DOOR first Add");
    }
    {
        PlacedObject input{EditorObjectType::WARP_HOLE, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromWarpHole(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromWarpHole(*second, 0);
                check(equal(a,b), "WARP_HOLE canonical round trip");
                
            } else check(false, "WARP_HOLE second Add");
        } else check(false, "WARP_HOLE first Add");
    }
    {
        PlacedObject input{EditorObjectType::LAYER_DOOR, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromLayerDoor(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromLayerDoor(*second, 0);
                check(equal(a,b), "LAYER_DOOR canonical round trip");
                
            } else check(false, "LAYER_DOOR second Add");
        } else check(false, "LAYER_DOOR first Add");
    }
    {
        PlacedObject input{EditorObjectType::ELEVATOR, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromElevator(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromElevator(*second, 0);
                check(equal(a,b), "ELEVATOR canonical round trip");
                
            } else check(false, "ELEVATOR second Add");
        } else check(false, "ELEVATOR first Add");
    }
    {
        PlacedObject input{EditorObjectType::SPRING, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromSpring(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromSpring(*second, 0);
                check(equal(a,b), "SPRING canonical round trip");
                
            } else check(false, "SPRING second Add");
        } else check(false, "SPRING first Add");
    }
    {
        PlacedObject input{EditorObjectType::OJISAN_PUNCH_AREA, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromOjisanPunchArea(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromOjisanPunchArea(*second, 0);
                check(equal(a,b), "OJISAN_PUNCH_AREA canonical round trip");
                
            } else check(false, "OJISAN_PUNCH_AREA second Add");
        } else check(false, "OJISAN_PUNCH_AREA first Add");
    }
    {
        PlacedObject input{EditorObjectType::DECOR_SPRITE, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromDecoSprite(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromDecoSprite(*second, 0);
                check(equal(a,b), "DECOR_SPRITE canonical round trip");
                
            } else check(false, "DECOR_SPRITE second Add");
        } else check(false, "DECOR_SPRITE first Add");
    }
    {
        PlacedObject input{EditorObjectType::CRANE, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromCrane(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromCrane(*second, 0);
                check(equal(a,b), "CRANE canonical round trip");
                
            } else check(false, "CRANE second Add");
        } else check(false, "CRANE first Add");
    }
    {
        PlacedObject input{EditorObjectType::SAVE_POINT, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromSavePoint(*stage, 0);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromSavePoint(*second, 0);
                check(equal(a,b), "SAVE_POINT canonical round trip");
                
            } else check(false, "SAVE_POINT second Add");
        } else check(false, "SAVE_POINT first Add");
    }
    {
        PlacedObject input{EditorObjectType::RESPAWN, {100,200,80,80}};
        InitDefaultParams(input);
        if (GimmickFactory::AddToStage(input,*stage)) {
            auto a = GimmickAdapter::FromRespawn(*stage);
            if (GimmickFactory::AddToStage(a,*second)) {
                auto b = GimmickAdapter::FromRespawn(*second);
                check(equal(a,b), "RESPAWN canonical round trip");
                
            } else check(false, "RESPAWN second Add");
        } else check(false, "RESPAWN first Add");
    }
    StageEditor editor{};
    EditorImportFromStage(editor,*stage);
    for (auto type : {EditorObjectType::TOUCH_BREAK_BLOCK, EditorObjectType::BOTTOM_BREAK_BLOCK, EditorObjectType::BREAKABLE_BLOCK, EditorObjectType::GRAVITY_BLOCK, EditorObjectType::ITEM_BLOCK, EditorObjectType::ICE_PLATFORM, EditorObjectType::MOVE_DOWN_PLATFORM, EditorObjectType::MAGNET, EditorObjectType::CLEAR_BLOCK, EditorObjectType::CLEAR_BLOCK_X, EditorObjectType::JUMP_PLATFORM, EditorObjectType::KNOCKBACK_WALL, EditorObjectType::CIRCLE_PLATFORM, EditorObjectType::MOVE_PLATFORM_X, EditorObjectType::MOVE_HAZARD, EditorObjectType::MOVE_HAZARD_EXT_Y, EditorObjectType::MOVE_DOWN_HAZARD_EXT_Y, EditorObjectType::MOVE_HAZARD_RIGHT_X, EditorObjectType::TRACKING_HAZARD, EditorObjectType::ROTATING_BALL, EditorObjectType::MOVE_ROTATING_BALL, EditorObjectType::ROLLING_BALL, EditorObjectType::FALLING_PLATFORM, EditorObjectType::UPRISING_PLATFORM, EditorObjectType::UP_DOWN_PLATFORM, EditorObjectType::FALLING_TEXT, EditorObjectType::COMMENT_BLOCK, EditorObjectType::DEATH_BLOCK, EditorObjectType::CURSOR_BOTTOM, EditorObjectType::SPIKE_BOUNCER, EditorObjectType::CRANE_LAUNCH_PAD, EditorObjectType::TEMP_FLOOR, EditorObjectType::TEMP_FLOOR_SWITCH, EditorObjectType::DECOR_ARROW, EditorObjectType::EVENT_CHANGER, EditorObjectType::DRAG_PIECE, EditorObjectType::SNAP_SLOT, EditorObjectType::DISTANCE_TRIGGER_PIECE, EditorObjectType::PLATFORM, EditorObjectType::BACK_PLATFORM, EditorObjectType::HAZARD, EditorObjectType::MOVE_UP_PLATFORM, EditorObjectType::BATTERY_HUMAN, EditorObjectType::CURSOR_PLATFORM, EditorObjectType::SPLIT_PLATFORM, EditorObjectType::MOVEPLATFORMYXY, EditorObjectType::SWITCH_PLATFORM, EditorObjectType::EXIT_DOOR, EditorObjectType::WARP_HOLE, EditorObjectType::LAYER_DOOR, EditorObjectType::ELEVATOR, EditorObjectType::SPRING, EditorObjectType::OJISAN_PUNCH_AREA, EditorObjectType::DECOR_SPRITE, EditorObjectType::CRANE, EditorObjectType::SAVE_POINT, EditorObjectType::RESPAWN, EditorObjectType::SWITCH_BUTTON}) {
        int count=0;
        for (const auto& o : editor.objects) if (o.type == type) ++count;
        check(count==1,"import count");
    }
    std::cout << "Round trip failures: " << failures << '\n';
    return failures ? 1 : 0;
}
