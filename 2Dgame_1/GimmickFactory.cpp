#include "GimmickFactory.h"
#include "StageEditor.h"
#include "DialogManager.h"
#include <cmath>

bool GimmickFactory::AddToStage(
    const PlacedObject& object, Stage& stage, const Rectangle* switchButtonRect) {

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

        case EditorObjectType::ITEM_BLOCK:
        {
            ItemBlock block{};
            block.rect = object.rect;
            // p0 に保存された ItemType を使用する。範囲外の値は通常ジャンプ薬に戻す。
            int itemType = static_cast<int>(object.params[0]);
            if (itemType < static_cast<int>(ItemType::jumpPotion) ||
                itemType > static_cast<int>(ItemType::debuffPotion)) {
                itemType = static_cast<int>(ItemType::jumpPotion);
            }
            block.spawnType = static_cast<ItemType>(itemType);
            block.isActive = false;
            block.hasSpawned = false;
            return stage.itemBlocks.Add(block);
        }

        case EditorObjectType::ICE_PLATFORM:
        {
            IcePlatform ice{};

            ice.rect = object.rect;
            ice.friction = object.params[0];
            ice.iceAccel = object.params[1];
            ice.maxSlideSpeed = object.params[2];
            return stage.icePlatforms.Add(ice);
        }

        case EditorObjectType::MOVE_DOWN_PLATFORM: {
            MoveDownPlatform moveDown{};
            moveDown.rect = object.rect;
            return stage.moveDownPlatforms.Add(moveDown);
        }

        case EditorObjectType::MAGNET:
        {
            Magnet m{};
            m.rect = object.rect; m.Force = object.params[0]; m.maxDistance = object.params[1]; m.isActive = true;
            return stage.magnets.Add(m);
        }

        case EditorObjectType::CLEAR_BLOCK:
        {
            ClearBlock cb{};
            cb.rect = object.rect; cb.clearflag = false;
            return stage.clearBlocks.Add(cb);
        }

        case EditorObjectType::CLEAR_BLOCK_X:
        {
            ClearBlockX cbx{};
            cbx.rect = object.rect; cbx.clearflag = false;
            return stage.clearBlocksX.Add(cbx);
        }

        case EditorObjectType::JUMP_PLATFORM:
        {
            JumpPlatfrom j{};
            j.rect = object.rect; j.jumpVelocity = { object.params[0],object.params[1] }; j.startY = object.rect.y;
            j.stopTimer = object.params[2]; j.delay = object.params[3];
            j.withdraw = object.params[4]; j.jumpSpeed = object.params[5];
            return stage.jumpPlatfroms.Add(j);
        }

        case EditorObjectType::KNOCKBACK_WALL:
        {
            KnockBackWall w{};
            w.rect = object.rect; w.startX = object.rect.x; w.knockBackVelocity = { object.params[0],object.params[1] };
            w.withdraw = object.params[2]; w.delay = object.params[3]; w.limitStop = object.params[4];
            return stage.knockBackWalls.Add(w);
        }

        case EditorObjectType::CIRCLE_PLATFORM:
        {
            CirclePlatform cp{};
            cp.center = { object.rect.x + object.rect.width / 2, object.rect.y + object.rect.height / 2 };
            cp.radius = object.params[0];
            cp.angle = 0.0f;
            cp.angleSpeed = object.params[1];
            cp.armLength = object.rect.width / 2;
            cp.onPlayer = false;
            cp.vel = {};
            cp.prevPos = cp.getRectposition();

            return stage.circlePlatforms.Add(cp);
        }

        case EditorObjectType::MOVE_PLATFORM_X:
        {
            MovePlatformX m{};
            m.rect = object.rect;
            m.moveSpeed = object.params[0];
            m.moveDistance = object.params[1];
            m.timer = 0.0f;
            m.delay = object.params[2];
            m.triggerd = false;
            m.ismoved = false;
            m.onplayer = false;
            m.initialX = object.rect.x;
            m.prevX = object.rect.x;

            return stage.movePlatformsX.Add(m);
        }

        case EditorObjectType::MOVE_HAZARD:
        {
            MoveHazard h{};
            h.rect = object.rect; h.ismoved = false; h.triggerd = false;
            h.raiseHeight = object.params[0]; h.startY = object.rect.y; h.moveSpeed = object.params[1];
            return stage.moveHazards.Add(h);
        }

        case EditorObjectType::MOVE_HAZARD_EXT_Y:
        {
            MoveHazardExtentionY h{};
            h.rect = object.rect; h.ismoved = false; h.triggerd = false;
            h.raiseHeight = object.params[0]; h.startY = object.rect.y; h.moveSpeed = object.params[1];
            h.dir = (object.params[2] < 0.0f) ? -1 : 1; // 負値=下向き, 正値=上向き
            return stage.moveHazardsExtY.Add(h);
        }

        case EditorObjectType::MOVE_DOWN_HAZARD_EXT_Y:
        {
            MoveDownHazardExtentionY h{};
            h.rect = object.rect; h.ismoved = false; h.triggerd = false;
            h.raiseHeight = object.params[0]; h.startY = object.rect.y; h.moveSpeed = object.params[1]; h.dir = 1;
            h.tolelance = object.params[2];
            return stage.moveDownHazardsExtY.Add(h);
        }

        case EditorObjectType::MOVE_HAZARD_RIGHT_X:
        {
            MoveHazardRightX h{};
            h.rect = object.rect; h.ismoved = false; h.triggerd = false;
            h.raiseWidth = object.params[0]; h.startX = object.rect.x; h.moveSpeed = object.params[1];
            h.timer = 0; h.delay = object.params[2];
            h.dir = (object.params[3] < 0.0f) ? -1 : 1; // 負値=左向き, 正値=右向き
            h.toleranceX = object.params[4]; // 感知するX方向の許容範囲（エディタで編集可能に）
            h.toleranceY = object.params[5]; // 感知するY方向の許容範囲（エディタで編集可能に）
            return stage.moveHazardsRight.Add(h);
        }

        case EditorObjectType::TRACKING_HAZARD:
        {
            TrackingHazard h{};
            // p0=speed, p1=trackingRange, p2=maxDistance, p3=returnToStart(0/1)
            h.rect = object.rect; h.startPos = { object.rect.x,object.rect.y };
            h.speed = object.params[0]; h.trackingRange = object.params[1]; h.maxDistance = object.params[2];
            h.isTracking = false; h.returnToStart = (object.params[3] != 0.0f);
            return stage.trackingHazards.Add(h);
        }

        case EditorObjectType::ROTATING_BALL:
        {
            RotatingBall b{};
            b.center = { object.rect.x + object.rect.width / 2, object.rect.y + object.rect.height / 2 };
            b.radius = object.params[0]; b.angle = 0; b.angularSpeed = object.params[1];
            b.armLength = (object.params[2] > 0.0f) ? object.params[2] : object.rect.width / 2.0f;
            return stage.rotatingBalls.Add(b);
        }

        case EditorObjectType::MOVE_ROTATING_BALL:
        {
            MoveRotatingBall b{};
            b.center = { object.rect.x + object.rect.width / 2, object.rect.y + object.rect.height / 2 };
            b.radius = object.params[0]; b.angle = 0; b.angularSpeed = object.params[1]; b.armLength = (object.params[4] > 0.0f) ? object.params[4] : object.rect.width / 2.0f;
            b.gravity = object.params[2]; b.reverse = (object.params[3] != 0.0f);
            return stage.moveRotatingBalls.Add(b);
        }

        case EditorObjectType::ROLLING_BALL:
        {
            RollingBall b{};
            float r = (object.params[0] > 0.0f) ? object.params[0] : 15.0f;
            b.center = { object.rect.x + object.rect.width / 2, object.rect.y + object.rect.height / 2 };
            b.radius = r;
            b.rollSpeed = object.params[1];
            b.rollDerection = (fabsf(object.params[2]) < 0.001f) ? -1.0f : object.params[2];
            b.angle = 0.0f;
            b.vel = { 0.0f, 0.0f };
            b.onGround = false;
            b.waitForCursorClick = (object.params[3] != 0.0f); // ★
            b.activated = !b.waitForCursorClick;          // ★ 待機なら非アクティブ
            return stage.rollingBalls.Add(b);
        }

        case EditorObjectType::FALLING_PLATFORM:
        {
            FallingPlatform f{};
            f.rect = object.rect; f.isfalling = false; f.triggered = false;
            f.fallDelay = object.params[0];
            f.timer = 0;
            f.fallSpeed = object.params[1];
            f.detectMode = (int)object.params[2];
            if (f.detectMode < 0 || f.detectMode > 2) f.detectMode = 0;
            return stage.fallingPlatforms.Add(f);
        }

        case EditorObjectType::UPRISING_PLATFORM:
        {
            UpRisingPlatform u{};
            u.rect = object.rect; u.isrising = false; u.triggered = false;
            u.riseDelay = object.params[0]; u.timer = 0; u.riseSpeed = object.params[1]; u.timeOnUpRising = 0;
            return stage.upRisingPlatforms.Add(u);
        }

        case EditorObjectType::UP_DOWN_PLATFORM:
        {
            UpDownPlatform u{};
            u.rect = object.rect;
            u.isrising = false;
            u.riseHeight = object.params[0];
            u.riseSpeed = object.params[1];
            u.fallSpeed = object.params[2];
            u.upperY = u.rect.y - u.riseHeight;
            u.lowerY = u.rect.y;
            u.timer = 0;
            u.stopTimer = object.params[3];
            u.goingUp = true;
            u.onUpDownPlatform = false;

            return stage.upDouwnPlatforms.Add(u);
        }

        case EditorObjectType::FALLING_TEXT:
        {
            FallingText ft{};
            ft.rect = object.rect;
            ft.fallDelay = object.params[0];
            ft.gravity = object.params[1];
            ft.tolerance = object.params[2];
            ft.fontSize = (int)object.params[3];
            return stage.fallingTexts.Add(ft);
        }

        case EditorObjectType::COMMENT_BLOCK:
            {
                CommentBlock cb{};
                cb.rect = object.rect;
                // コメントブロックと DialogManager の接続点。
                // text が "@キー名" の形式なら、固定文ではなく辞書(ojisan_lines.text)から取得する。
                // これにより、同じステージ配置のまま台詞文言だけ差し替えやすくなる。
                if (!object.text.empty() && object.text[0] == '@') {
                    const std::string key = object.text.substr(1);
                    auto& dm = DialogManager::Instance();
                    cb.message = dm.Has(key) ? dm.Get(key, "") : object.text;
                }
                else {
                    cb.message = object.text;
                }
                // p0=duration（表示秒数）
                cb.duration = object.params[0];
                cb.triggered = false;
                cb.cooldown = 0.0f;
                return stage.commentBlocks.Add(cb);
            }

        case EditorObjectType::DEATH_BLOCK:
            return stage.deathBlocks.Add(object.rect);

        case EditorObjectType::CURSOR_BOTTOM:
        {
            CursorBottom cb{};
            cb.rect = object.rect;
            // p0=targetRollingBall, p1=oneShot(0/1), p2=maxDistance
            cb.targetRollingBall = (int)object.params[0];
            cb.oneShot = (object.params[1] != 0.0f);
            cb.maxDistance = object.params[2];
            cb.isActive = false;
            cb.triggered = false;
            return stage.cursorBottoms.Add(cb);
        }

        case EditorObjectType::SPIKE_BOUNCER:
        {
            SpikeBouncer sb{};
            sb.rect = object.rect;
            sb.bounceVelosity = { object.params[0], object.params[1] };
            sb.startY = object.rect.y;
            return stage.spikeBouncers.Add(sb);
        }

        case EditorObjectType::CRANE_LAUNCH_PAD:
        {
            CraneLaunchPad cl{};
            cl.rect = object.rect;
            cl.launchVelY = object.params[0];
            cl.triggered = false;
            return stage.craneLaunchPads.Add(cl);
        }

        case EditorObjectType::TEMP_FLOOR:
            {
                TempFloor tf{};
                tf.rect = object.rect;
                tf.showSec = (object.params[0] > 0.0f) ? object.params[0] : 2.0f;
                tf.timer = 0.0f;
                tf.visible = false;
                return stage.tempFloors.Add(tf);
            }

        case EditorObjectType::TEMP_FLOOR_SWITCH:
            {
                TempFloorSwitch sw{};
                sw.rect = object.rect;
                sw.targetFloor = (int)object.params[0];
                sw.oneShot = (object.params[1] != 0.0f);
                sw.triggered = false;
                sw.hover = false;
                return stage.tempFloorSwitches.Add(sw);
            }

        case EditorObjectType::DECOR_ARROW:
        {
            DecorArrow arrow{};
            arrow.rect = object.rect;
            arrow.angleDeg = object.params[0];
            return stage.decorArrows.Add(arrow);
        }

        case EditorObjectType::EVENT_CHANGER:
        {
            EventChanger ec{};
            ec.rect = object.rect;
            ec.targetEventId = static_cast<int>(object.params[0]);
            ec.changedSpriteId = static_cast<SpriteId>(static_cast<int>(object.params[1]));
            ec.jumpMode = static_cast<int>(object.params[2]);
            ec.restoreOnExit = object.params[3] != 0.0f;
            ec.oneShot = object.params[4] != 0.0f;
            ec.inputSignalId = static_cast<int>(object.params[5]);

            ec.triggered = false;
            ec.playerWasInside = false;
            ec.signalWasActive = false;
            ec.originalSpriteId = SpriteId::None;
            ec.originalJumpMode = 0;
            ec.originalStateSaved = false;
            return stage.eventChangers.Add(ec);
        }

        case EditorObjectType::DRAG_PIECE:
            {
                DragPiece piece{};

                piece.rect = object.rect;
                piece.initialRect = object.rect;

                piece.spriteId = object.spriteId;
                piece.rotation = object.rotation;
                piece.flipX = object.flipX;
                piece.flipY = object.flipY;

                piece.groupId = static_cast<int>(object.params[0]);
                piece.pieceId = static_cast<int>(object.params[1]);
                piece.currentSlotId = static_cast<int>(object.params[2]);

                piece.returnOnMiss = object.params[3] != 0.0f;
                piece.allowSwap = object.params[4] != 0.0f;
                piece.lockOnSolve = object.params[5] != 0.0f;

                piece.dragOriginSlotId = -1;
                piece.state = DragPieceState::FREE;
                piece.locked = false;
                piece.effectTimer = 0.0f;
                return stage.dragPieces.Add(piece);
            }

        case EditorObjectType::SNAP_SLOT:
            {
                SnapSlot slot{};

                slot.rect = object.rect;

                slot.spriteId = object.spriteId;
                slot.rotation = object.rotation;
                slot.flipX = object.flipX;
                slot.flipY = object.flipY;

                slot.groupId = static_cast<int>(object.params[0]);
                slot.slotId = static_cast<int>(object.params[1]);
                slot.requiredPieceId = static_cast<int>(object.params[2]);
                slot.snapRadius = object.params[3];

                slot.showGuide = object.params[4] != 0.0f;
                slot.lockOnCorrect = object.params[5] != 0.0f;

                slot.occupiedPieceId = -1;
                slot.highlighted = false;
                slot.effectTimer = 0.0f;
                return stage.snapSlots.Add(slot);
            }

        case EditorObjectType::DISTANCE_TRIGGER_PIECE:
            {
                DistanceTriggerPiece trigger{};

                // 前回の状態が残らないよう全体を初期化
                trigger = {};
                DragPiece& piece = trigger.drag;
                // DragPieceとして共通利用する情報
                piece.rect = object.rect;
                piece.initialRect = object.rect;
                piece.spriteId = object.spriteId;
                piece.rotation = object.rotation;
                piece.flipX = object.flipX;
                piece.flipY = object.flipY;

                // 距離トリガーはスロットを使わない
                piece.groupId = 0;
                piece.pieceId = 0;
                piece.currentSlotId = -1;
                piece.dragOriginSlotId = -1;

                piece.state = DragPieceState::FREE;
                piece.locked = false;

                piece.moveTimer = 0.0f;
                piece.moveDuration = 0.15f;
                piece.effectTimer = 0.0f;

                // エディタのreturnOnReleaseを
                // DragPieceのreturnOnMissへ保存する
                piece.returnOnMiss =
                    object.params[3] != 0.0f;

                // 距離トリガー専用パラメータ
                trigger.outputSignalId =
                    static_cast<int>(object.params[0]); trigger.detachDistance = object.params[1];
                trigger.reattachDistance = object.params[2]; trigger.detached = false;
                return stage.distanceTriggerPieces.Add(trigger);
            }

        case EditorObjectType::PLATFORM:
        {
            if (stage.platformCount < MAX_PLATFORMS) { stage.platforms[stage.platformCount++] = object.rect; return true; }
            return false;
        }

        case EditorObjectType::BACK_PLATFORM:
        {
            if (stage.backPlatformCount < MAX_PLATFORMS) { stage.backPlatforms[stage.backPlatformCount++] = object.rect; return true; }
            return false;
        }

        case EditorObjectType::HAZARD:
        {
            if (stage.hazardCount < MAX_HAZARDS) {
                const int i = stage.hazardCount++;

                stage.hazards[i] = object.rect;

                // スナップパズル完成時に無効化するグループID
                stage.hazardDisableSnapGroupIds[i] =
                    static_cast<int>(object.params[0]);

                // 距離トリガーなどの信号で無効化する信号ID
                stage.hazardDisableSignalIds[i] =
                    static_cast<int>(object.params[1]);
                return true;
            }
            return false;
        }

        case EditorObjectType::MOVE_UP_PLATFORM:
        {
            if (stage.moveUpPlatformCount < MAX_PLATFORMS) {
                int i = stage.moveUpPlatformCount++; stage.moveUpPlatforms[i].rect = object.rect;
                stage.moveUpplatformsInit[i] = stage.moveUpPlatforms[i];
                return true;
            }
            return false;
        }

        case EditorObjectType::CURSOR_PLATFORM:
        {
            if (stage.cursorPlatformCount < MAX_PLATFORMS) {
                int i = stage.cursorPlatformCount++; auto& p = stage.cursorPlatforms[i];
                p.rect = object.rect; p.followSpeed = object.params[0]; p.maxDistance = object.params[1]; p.isActive = true;
                stage.cursorplatformsInit[i] = p;
                return true;
            }
            return false;
        }

        case EditorObjectType::ELEVATOR:
        {
            if (stage.elevatorCount < Stage::MAX_ELEVATORS) {
                int i = stage.elevatorCount++; auto& e = stage.elevators[i];
                e.rect = object.rect;
                e.speed = object.params[0];
                e.upperY = object.rect.y - object.params[1]; // rangeUp: 初期位置から何px上まで
                e.lowerY = object.rect.y + object.params[2]; // rangeDown: 初期位置から何px下まで
                stage.elevatorsInit[i] = e;
                return true;
            }
            return false;
        }

        case EditorObjectType::BATTERY_HUMAN:
        {
            if (stage.batteryHumanCount < MAX_PLATFORMS) {
                int i = stage.batteryHumanCount++; auto& b = stage.batteryHumans[i];
                b.rect = object.rect; b.BatteryVelocity = { object.params[0],object.params[1] };
                b.delay = object.params[2];
                stage.batteryHumansInit[i] = b;
                return true;
            }
            return false;
        }

        case EditorObjectType::SPLIT_PLATFORM:
        {
            if (stage.splitPlatformCount < MAX_SPLITPLATFORM) {
                int i = stage.splitPlatformCount++; auto& s = stage.splitPlatforms[i];
                s.base = object.rect; s.baseInit = object.rect; s.triggered = false; s.offsetX = 0;
                s.maxGap = object.params[0]; s.splitSpeed = object.params[1];
                s.left = { object.rect.x,object.rect.y,object.rect.width / 2,object.rect.height };
                s.right = { object.rect.x + object.rect.width / 2,object.rect.y,object.rect.width / 2,object.rect.height };
                stage.splitplatformsInit[i] = s;
                return true;
            }
            return false;
        }

        case EditorObjectType::MOVEPLATFORMYXY:
        {
            if (stage.movePlatformCountYXY < MAX_MOVEPLATFORM) {
                int i = stage.movePlatformCountYXY++; auto& m = stage.movePlatformsYXY[i];
                // p0=moveSpeedY1, p1=moveDistanceY1, p2=delay, p3=moveSpeedY2, p4=moveDistanceY2, p5=delayY2
                m.moveSpeedY1 = object.params[0]; m.moveDistanceY1 = object.params[1]; m.moveDistanceX2 = object.params[2];
                m.moveDistanceY3 = object.params[3]; m.timer = 0; m.delay = object.params[4]; m.onplayer = false;
                m.rect = object.rect;  m.prevY1 = object.rect.y; m.prevX2 = object.rect.x; m.prevY3 = object.rect.y;
                m.triggerd = false; m.isMoving = false; m.initialX = object.rect.x; m.initialY = object.rect.y;
                stage.movePlatformsYXYInit[i] = m;
                return true;
            }
            return false;
        }

        case EditorObjectType::SWITCH_PLATFORM:
        {
            if (stage.switchPlatformCount < MAX_PLATFORMS) {
                int i = stage.switchPlatformCount++; auto& s = stage.switchPlatforms[i];
                s.rect = object.rect;
                // 対応するSWITCH_BUTTONがあればそのrectを使う、なければフォールバック
                s.SwitchRect = switchButtonRect ? *switchButtonRect : Rectangle{ object.rect.x, object.rect.y - 40, 40, 40 };
                s.speed = { object.params[0], object.params[1] }; s.MaX = object.params[2];
                s.startX = object.rect.x; s.switchedOn = false;
                stage.switchplatformsInit[i] = s;
                return true;
            }
            return false;
        }

        case EditorObjectType::EXIT_DOOR:
        {
            if (stage.exitDoorCount < Stage::MAX_EXITDOORS) {
                int i = stage.exitDoorCount++;
                stage.exitDoors[i].rect = object.rect; stage.exitDoors[i].targetStage = (int)object.params[0];
                return true;
            }
            return false;
        }

        case EditorObjectType::WARP_HOLE:
        {
            if (stage.warpCount < Stage::MAX_WARPS) {
                int i = stage.warpCount++;
                stage.warps[i].rect = object.rect;
                stage.warps[i].place = { object.params[0], object.params[1] };
                stage.warps[i].warped = false;
                return true;
            }
            return false;
        }

        case EditorObjectType::LAYER_DOOR:
        {
            if (stage.layerDoorCount < Stage::MAX_LAYERDOORS) {
                int i = stage.layerDoorCount++; auto& d = stage.layerDoors[i];
                d.frontRect = object.rect; d.backRect = object.rect;
                return true;
            }
            return false;
        }

        case EditorObjectType::RESPAWN:
        {
            stage.respawnPoint = { object.rect.x, object.rect.y };
            stage.hasRespawnPoint = true;
            return true;
        }

        case EditorObjectType::OJISAN_PUNCH_AREA:
        {
            if (stage.ojisanPunchAreaCount < Stage::MAX_OJISAN_PUNCH_AREAS) {
                int i = stage.ojisanPunchAreaCount++;
                stage.ojisanPunchAreas[i] = object.rect;
                stage.ojisanPunchTriggered[i] = false;
                // p0: 0=ステージオブジェクトの後ろ、1=前
                stage.ojisanPunchDrawFront[i] = (object.params[0] != 0.0f);
                // p1: 拳が接近を開始してから死亡するまでの時間（秒）
                stage.ojisanPunchApproachDuration[i] =
                    (object.params[1] > 0.0f) ? object.params[1] : 0.85f;
                return true;
            }
            return false;
        }

        case EditorObjectType::SPRING:
        {
            if (stage.springCount < Stage::MAX_SPRINGS) {
                int i = stage.springCount++; auto& sp = stage.springs[i];
                sp.rect = object.rect;
                sp.bounceVelocity = { object.params[0], object.params[1] };
                sp.isActive = true;
                sp.pickedUpByPlayer = false;
                stage.springsInit[i] = sp;
                return true;
            }
            return false;
        }

        case EditorObjectType::CRANE:
        {
            if (stage.craneCount < Stage::MAX_CRANES) {
                int i = stage.craneCount++; auto& cr = stage.cranes[i];
                // p0=maxArmLength, p1=detectRangeY(実装上 detectRangeX に投入),
                // p2=carrySpeedX, p3=carryDir, p4=carryDist
                cr.bodyRect = object.rect;
                cr.ceilingY = object.rect.y;
                cr.maxArmLength = object.params[0];
                cr.detectRangeX = object.params[1];
                cr.carrySpeedX = object.params[2];
                cr.carryDir = (int)object.params[3];
                cr.descendSpeed = 300.0f;
                cr.carryDist = (object.params[4] > 0.0f) ? object.params[4] : 2000.0f;
                cr.armLength = 0.0f;
                cr.carriedX = 0.0f;
                cr.state = CraneState::IDLE;
                stage.cranesInit[i] = cr;
                return true;
            }
            return false;
        }

        case EditorObjectType::DECOR_SPRITE:
        {
            if (stage.decoSpriteCount < Stage::MAX_DECO_SPRITES) {
                const int i = stage.decoSpriteCount++;
                DecoSprite& ds = stage.decoSprites[i];

                // 前回のステージデータが残らないよう初期化してから設定する
                ds = {};
                ds.rect = object.rect;
                ds.spriteId = object.spriteId;
                ds.rotation = object.rotation;
                ds.eventId = static_cast<int>(object.params[0]);
                ds.drawFront = object.params[1] != 0.0f;
                ds.flipX = object.flipX;
                ds.flipY = object.flipY;

                // StageReset() 内の ResetEventChangers() はこの初期配列から復元する。
                // ここへ保存しないと、全DECOR_SPRITEが SpriteId::None に戻って消える。
                stage.decoSpritesInit[i] = ds;
                return true;
            }
            return false;
        }

        case EditorObjectType::SAVE_POINT:
        {
                if (stage.savePointCount < Stage::MAX_SAVEPOINT) {
					int i = stage.savePointCount++;

                    savePoint& sp = stage.savePoints[i];
                    sp.rect = object.rect; sp.issaved = false; sp.savePos = { object.rect.x,object.rect.y }; 
                    stage.savePointsInit[i] = sp;
                    return true;
            }
            return false;
        }

        case EditorObjectType::SWITCH_BUTTON:
        case EditorObjectType::MOVE_HAZARD_EXT_X:
        default:
            return false;
    }
}
