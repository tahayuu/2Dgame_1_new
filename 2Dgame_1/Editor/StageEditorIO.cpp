#include "StageEditorInternal.h"
#include "DialogManager.h" 
#include "EnemyManager.h"
#include"StageSnapPuzzle.h"
#include "StageGimmickSignal.h"
#include "GimmickFactory.h"
#include "GimmickAdapter.h"
#include <fstream>
#include <sstream>

// ================================================================
// StageEditorIO.cpp の役割
// ---------------------------------------------------------------
// ・エディタ編集用データ(PlacedObject / PlacedEnemy)と、
//   実行用データ(Stage / EnemyManager)を相互変換する。
// ・CSV/JSON 保存読込もこのファイルが担当する。
// ・重要設計: type(挙動)と spriteId(見た目)は別経路で保持する。
//   そのため、Export/Import/CSVの3箇所で対応を揃える必要がある。
// ================================================================

// ================================================================
// 目的: エディタ上の配置データを、ゲーム実行用の Stage 構造へ変換する。
// 入力: ed.objects / ed.placedEnemies。
// 出力: stage と enemyManager がプレイ可能な初期状態に再構築される。
// 注意:
// ・params[p0..p5] の意味は type ごとに異なる（StageEditor.cpp の TYPE_PARAMS と対応）。
// ・見た目(spriteId/rotation/flip)は stage.spriteInstances へ別途書き出す。
// ================================================================
void EditorExportToStage(const StageEditor& ed, Stage& stage, EnemyManager& enemyManager) {
    // cameraConfig はエディタの配置データ(ed.objects)には含まれない情報のため、
    // StageInit_* が事前に設定した値（例: ステージ3のtwoLayeredなど）が
    // 直後のStageClearで消えてしまわないよう、ここで退避・復元する
    CameraConfig savedCameraConfig = stage.cameraConfig;
    StageClear(stage);
    stage.cameraConfig = savedCameraConfig;

    // 見た目専用データ(SpriteId)の書き出し先をリセット
// （StageClear がゼロ初期化していない可能性があるため念のため明示的に初期化）
    stage.spriteInstanceCount = 0;
    stage.eventChangers.Clear(); // StageClear also clears this group
    stage.currentJumpMode = 0;
    // SWITCH_BUTTON を配置順に収集 → SWITCH_PLATFORM と 1:1 で ペアリング
    std::vector<Rectangle> switchBtnRects;
    int switchPlatformTotal = 0;
    for (const auto& o : ed.objects) {
        if (o.type == EditorObjectType::SWITCH_BUTTON) switchBtnRects.push_back(o.rect);
        if (o.type == EditorObjectType::SWITCH_PLATFORM) switchPlatformTotal++;
    }
    int switchBtnIdx = 0;
    int switchBtnSeen = 0;

    for (const auto& o : ed.objects) {

        // ------------------------------------------------------------
        // 変換の基本ルール
        // ・o.type で「どの Stage 配列へ入れるか」を決める。
        // ・o.params[n] を、対応ギミックの意味ある項目へ展開する。
        //   例) MOVE_PLATFORM_X: p0=速度, p1=距離, p2=遅延
        // ・この switch が Export の正本なので、Import/CSV と常に整合させる。
        // ------------------------------------------------------------
        if (o.type == EditorObjectType::SWITCH_PLATFORM) {
            const Rectangle* button = switchBtnIdx < static_cast<int>(switchBtnRects.size())
                ? &switchBtnRects[switchBtnIdx] : nullptr;
            if (GimmickFactory::AddToStage(o, stage, button) && button) ++switchBtnIdx;
        } else if (o.type == EditorObjectType::SWITCH_BUTTON) {
            if (switchBtnSeen >= switchPlatformTotal) {
                PlacedObject button = o;
                button.type = EditorObjectType::CURSOR_BOTTOM;
                button.params[0] = -1.0f;
                button.params[1] = 1.0f;
                button.params[2] = 0.0f;
                GimmickFactory::AddToStage(button, stage);
            }
            ++switchBtnSeen;
        } else {
            GimmickFactory::AddToStage(o, stage);
        }

        // ================================================================
// 配置オブジェクトがスプライトの場合、Stage の spriteInstances 配列に追加する
//         ただし、DECOR_SPRITE は除外する（DECOR_SPRITE は別の配列に格納されるため）

        // ================================================================
        if (o.type != EditorObjectType::DECOR_SPRITE &&
            o.type != EditorObjectType::DRAG_PIECE &&
            o.type != EditorObjectType::SNAP_SLOT &&
            o.type != EditorObjectType::DISTANCE_TRIGGER_PIECE &&
            o.spriteId != SpriteId::None &&
            stage.spriteInstanceCount < Stage::MAX_SPRITE_INSTANCES) {
            auto& si = stage.spriteInstances[stage.spriteInstanceCount++];
            si.rect = o.rect;
            si.spriteId = o.spriteId;
            si.rotation = o.rotation;
            si.flipX = o.flipX;
            si.flipY = o.flipY;
        }
    }
    InitializeSnapPuzzles(stage);// SnapPuzzle の初期化
    InitializeDistanceTriggerPieces(stage);
    ClearGimmickSignals(stage);

    StageThemeLoadAll(stage.theme,
        "assets/images/stage/stage_1/ground1.png",
        "assets/images/stage/stage_1/ground2.png",
        "assets/images/stage/stage_1/ground3.png",
        "assets/images/stage/stage_1/ground4.png",
        50.0f);

    StageThemeLoadObjectTextures(
        stage.theme,
        "assets/images/stage/stage_1/itemblock_1.png",
        "assets/images/stage/stage_1/normalblock_1.png",
        "assets/images/items/Arrow.png",
        "assets/images/stage/stage_1/Bullet.png",
        "assets/images/stage/stage_1/ActionButtn_off.png",
        "assets/images/stage/stage_1/ActionButtn_on.png",
        "assets/images/stage/stage_3/Buttom_break.png",
        "assets/images/stage/stage_4/Magnet.png",
        "assets/images/stage/stage_4/Magnet_Effect.png",
        "assets/images/stage/stage_3/tempBlock.png",
        "assets/images/stage/stage_4/circle.png"
    );
    enemyManager.Init();

    for (const auto& pe : ed.placedEnemies) {// placedEnemies を Stage に反映
        enemyManager.Spawn(pe.type, pe.pos);
        auto& e = *enemyManager.enemies.back();// 新しい敵を追加配列の後ろに追加

        const auto& info = EdGetEnemyTypeInfo(pe.type);// 敵のタイプ情報を取得

        if (info.count > 0)e.SetSpeed(pe.params[0]);

        // パトロール範囲を配置位置から計算
        float patrolDist = (info.count > 1) ? pe.params[1] : 200.0f;
        e.SetPatrolRangeX(pe.pos.x - patrolDist, pe.pos.x + patrolDist);
        e.SetPatrolRangeY(pe.pos.y - patrolDist, pe.pos.y + patrolDist);

        // params[2] = hp（WALKERはindex2）
        if (info.count > 2) e.SetHp(pe.params[2]);

    }
    enemyManager.saveEnemiesInit();
}

// ================================================================
// 目的: 実行用 Stage データを、再編集できる PlacedObject 形式へ戻す。
// 入力: Stage(実行時構造)。
// 出力: ed.objects / ed.placedEnemies を再構築。
// 注意:
// ・Exportと逆変換の関係なので、片方を変えたら必ず両方更新する。
// ・見た目(spriteId/rotation/flip)は末尾の spriteInstances 復元処理で上書きする。
// ================================================================
void EditorImportFromStage(StageEditor& ed, const Stage& s) {
    ed.objects.clear();
    ed.undoStack.clear();
    ed.propSelectedIdx = -1;
    ed.propEditingParam = -1;

#define IMPORT_RAW_P(TYPE, arr, cnt) \
        for(int i=0;i<cnt;i++){PlacedObject o={EditorObjectType::TYPE,arr[i]}; \
        InitDefaultParams(o);ed.objects.push_back(o);}
#define IMPORT_RECT_P(TYPE, arr, cnt) \
        for(int i=0;i<cnt;i++){PlacedObject o={EditorObjectType::TYPE,arr[i].rect}; \
        InitDefaultParams(o);ed.objects.push_back(o);}

    IMPORT_RAW_P(PLATFORM, s.platforms, s.platformCount)
        IMPORT_RAW_P(BACK_PLATFORM, s.backPlatforms, s.backPlatformCount)
        // HAZARD はパラメータ付きなので個別処理
        for (int i = 0; i < s.hazardCount; i++) {
            PlacedObject o = { EditorObjectType::HAZARD, s.hazards[i] };
            InitDefaultParams(o);
            o.params[0] = static_cast<float>(s.hazardDisableSnapGroupIds[i]);
            o.params[1] = static_cast<float>(s.hazardDisableSignalIds[i]);
            ed.objects.push_back(o);
        }

    for (std::size_t i = 0; i < s.touchBreakBlocks.Size(); ++i) {
        const auto& block = s.touchBreakBlocks.GetInitial(i);
        PlacedObject object = GimmickAdapter::ToPlacedObject(block);
        ed.objects.push_back(object);
    }
    for (std::size_t i = 0; i < s.bottomBreakBlocks.Size(); ++i) {
        const auto& block = s.bottomBreakBlocks.GetInitial(i);
        PlacedObject object = GimmickAdapter::ToPlacedObject(block);
        ed.objects.push_back(object);
    }

    for (std::size_t i = 0; i < s.breakableBlocks.Size(); ++i) {
        const auto& block = s.breakableBlocks.GetInitial(i);
        PlacedObject object = GimmickAdapter::ToPlacedObject(block);
        ed.objects.push_back(object);
    }

        for (std::size_t i = 0; i < s.gravityBlocks.Size(); ++i) {
            const auto& block = s.gravityBlocks.GetInitial(i);
            PlacedObject object = GimmickAdapter::ToPlacedObject(block);
            ed.objects.push_back(object);
        }


        for (std::size_t i = 0; i < s.itemBlocks.Size(); ++i) {
            ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.itemBlocks.GetInitial(i)));
        }

        for (std::size_t i = 0; i < s.moveDownPlatforms.Size(); ++i) {
            ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.moveDownPlatforms.GetInitial(i)));
        }
        IMPORT_RECT_P(MOVE_UP_PLATFORM, s.moveUpPlatforms, s.moveUpPlatformCount)
        for (std::size_t i = 0; i < s.clearBlocks.Size(); ++i) {
            ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.clearBlocks.GetInitial(i)));
        }
        for (std::size_t i = 0; i < s.clearBlocksX.Size(); ++i) {
            ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.clearBlocksX.GetInitial(i)));
        }
        for (std::size_t i = 0; i < s.deathBlocks.Size(); ++i) {
            ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.deathBlocks.GetInitial(i)));
        }

        // おじさんパンチは描画順パラメータ付きなので個別に復元する。
        for (int i = 0; i < s.ojisanPunchAreaCount; i++) {
            PlacedObject o = { EditorObjectType::OJISAN_PUNCH_AREA, s.ojisanPunchAreas[i] };
            InitDefaultParams(o);
            o.params[0] = s.ojisanPunchDrawFront[i] ? 1.0f : 0.0f;
            o.params[1] =
                (s.ojisanPunchApproachDuration[i] > 0.0f)
                ? s.ojisanPunchApproachDuration[i]
                : 0.85f;
            ed.objects.push_back(o);
        }


        // 以下、パラメータ付きのオブジェクトは個別に処理
        for (std::size_t i = 0; i < s.spikeBouncers.Size(); ++i) {
            ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.spikeBouncers.GetInitial(i)));
        }
    for (std::size_t i = 0; i < s.icePlatforms.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.icePlatforms.GetInitial(i)));
    }

    for (std::size_t i = 0; i < s.jumpPlatfroms.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.jumpPlatfroms.GetInitial(i)));
    }
    for (int i = 0; i < s.batteryHumanCount; i++) {
        PlacedObject o = { EditorObjectType::BATTERY_HUMAN,s.batteryHumans[i].rect };
        o.params[0] = s.batteryHumans[i].BatteryVelocity.x;
        o.params[1] = s.batteryHumans[i].BatteryVelocity.y;
        o.params[2] = s.batteryHumans[i].delay;
        ed.objects.push_back(o);
    }
    for (int i = 0; i < s.cursorPlatformCount; i++) {
        PlacedObject o = { EditorObjectType::CURSOR_PLATFORM,s.cursorPlatforms[i].rect };
        o.params[0] = s.cursorPlatforms[i].followSpeed; o.params[1] = s.cursorPlatforms[i].maxDistance;
        ed.objects.push_back(o);
    }
    for (std::size_t i = 0; i < s.magnets.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.magnets.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.knockBackWalls.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.knockBackWalls.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.cursorBottoms.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.cursorBottoms.GetInitial(i)));
    }

    for (int i = 0; i < s.splitPlatformCount; i++) {
        PlacedObject o = { EditorObjectType::SPLIT_PLATFORM,s.splitPlatforms[i].base };
        o.params[0] = s.splitPlatforms[i].maxGap; o.params[1] = s.splitPlatforms[i].splitSpeed;
        ed.objects.push_back(o);
    }
    for (std::size_t i = 0; i < s.circlePlatforms.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.circlePlatforms.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.movePlatformsX.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.movePlatformsX.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.moveHazards.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.moveHazards.GetInitial(i)));
    }
    for (int i = 0; i < s.movePlatformCountYXY; i++) {
        auto& m = s.movePlatformsYXY[i];
        PlacedObject o = { EditorObjectType::MOVEPLATFORMYXY, m.rect };
        o.params[0] = m.moveSpeedY1;
        o.params[1] = m.moveDistanceY1;
        o.params[2] = m.moveDistanceX2;
        o.params[3] = m.moveDistanceY3;
        o.params[4] = m.delay;
        ed.objects.push_back(o);
    }
    // ★ MOVE_HAZARD_EXT_Y: dir を params[2] に保存
    for (std::size_t i = 0; i < s.moveHazardsExtY.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.moveHazardsExtY.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.moveDownHazardsExtY.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.moveDownHazardsExtY.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.moveHazardsRight.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.moveHazardsRight.GetInitial(i)));
    }
    // moveHazardsExtX は廃止済み（moveHazardsRight に統合）。旧データは書き出さない。
    for (std::size_t i = 0; i < s.trackingHazards.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.trackingHazards.GetInitial(i)));
    }
    // ★ ROTATING_BALL: armLen を params[2] から適用
    for (std::size_t i = 0; i < s.rotatingBalls.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.rotatingBalls.GetInitial(i)));
    }
    // ★ MOVE_ROTATING_BALL: armLength を params[4] に保存
    for (std::size_t i = 0; i < s.moveRotatingBalls.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.moveRotatingBalls.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.rollingBalls.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.rollingBalls.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.fallingPlatforms.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.fallingPlatforms.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.upRisingPlatforms.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.upRisingPlatforms.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.upDouwnPlatforms.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.upDouwnPlatforms.GetInitial(i)));
    }
    // SWITCH_PLATFORM: 移動床 + 対応するボタンをセットでインポート
    for (int i = 0; i < s.switchPlatformCount; i++) {
        PlacedObject o = { EditorObjectType::SWITCH_PLATFORM, s.switchPlatforms[i].rect };
        o.params[0] = s.switchPlatforms[i].speed.x;
        o.params[1] = s.switchPlatforms[i].speed.y;
        o.params[2] = s.switchPlatforms[i].MaX;
        ed.objects.push_back(o);

        // 対応するボタンも復元
        PlacedObject btn = { EditorObjectType::SWITCH_BUTTON, s.switchPlatforms[i].SwitchRect };
        InitDefaultParams(btn);
        ed.objects.push_back(btn);
    }
    for (std::size_t i = 0; i < s.fallingTexts.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.fallingTexts.GetInitial(i)));
    }
    for (int i = 0; i < s.exitDoorCount; i++) {
        PlacedObject o = { EditorObjectType::EXIT_DOOR,s.exitDoors[i].rect };
        o.params[0] = (float)s.exitDoors[i].targetStage; ed.objects.push_back(o);
    }
    for (int i = 0; i < s.warpCount; i++) {
        PlacedObject o = { EditorObjectType::WARP_HOLE, s.warps[i].rect };
        o.params[0] = s.warps[i].place.x;
        o.params[1] = s.warps[i].place.y;
        ed.objects.push_back(o);
    }
    for (int i = 0; i < s.layerDoorCount; i++) {
        PlacedObject o = { EditorObjectType::LAYER_DOOR,s.layerDoors[i].frontRect };
        InitDefaultParams(o); ed.objects.push_back(o);
    }
    // ELEVATOR (手動インポート: speed/rangeUp/rangeDown を復元)
    for (int i = 0; i < s.elevatorCount; i++) {
        PlacedObject o = { EditorObjectType::ELEVATOR, s.elevators[i].rect };
        o.params[0] = s.elevators[i].speed;
        o.params[1] = s.elevators[i].rect.y - s.elevators[i].upperY;  // rangeUp
        o.params[2] = s.elevators[i].lowerY - s.elevators[i].rect.y;  // rangeDown
        ed.objects.push_back(o);
    }

    for (int i = 0; i < s.springCount; i++) {
        PlacedObject o = { EditorObjectType::SPRING, s.springs[i].rect };
        o.params[0] = s.springs[i].bounceVelocity.x;
        o.params[1] = s.springs[i].bounceVelocity.y;
        ed.objects.push_back(o);
    }

    // リスポーン地点
    if (s.hasRespawnPoint) {
        PlacedObject o = { EditorObjectType::RESPAWN,
            { s.respawnPoint.x, s.respawnPoint.y, 60.0f, 70.0f } };
        InitDefaultParams(o);
        ed.objects.push_back(o);
    }
    // TEMP_FLOOR と TEMP_FLOアーSWITCH を復元
    for (std::size_t i = 0; i < s.tempFloors.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.tempFloors.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.tempFloorSwitches.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.tempFloorSwitches.GetInitial(i)));
    }
    for (std::size_t i = 0; i < s.decorArrows.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.decorArrows.GetInitial(i)));
    }
    for (int i = 0; i < s.decoSpriteCount; i++) {
        PlacedObject o;
        o.type = EditorObjectType::DECOR_SPRITE;
        o.rect = s.decoSprites[i].rect;
        InitDefaultParams(o);
        o.params[1] = s.decoSprites[i].drawFront ? 1.0f : 0.0f;// drawFront を params[1] に保存
        o.params[0] = static_cast<float>(s.decoSprites[i].eventId); // eventId を params[0] に保存
        o.spriteId = s.decoSprites[i].spriteId;
        o.rotation = s.decoSprites[i].rotation;
        o.flipX = s.decoSprites[i].flipX;
        o.flipY = s.decoSprites[i].flipY;

        ed.objects.push_back(o);
    }

    for (std::size_t i = 0; i < s.eventChangers.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.eventChangers.GetInitial(i)));
    }

    for (std::size_t i = 0; i < s.dragPieces.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.dragPieces.GetInitial(i)));
    }


    for (std::size_t i = 0; i < s.snapSlots.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.snapSlots.GetInitial(i)));
    }

    for (std::size_t i = 0; i < s.distanceTriggerPieces.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.distanceTriggerPieces.GetInitial(i)));
    }

    for (std::size_t i = 0; i < s.commentBlocks.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.commentBlocks.GetInitial(i)));
    }

    for (std::size_t i = 0; i < s.craneLaunchPads.Size(); ++i) {
        ed.objects.push_back(GimmickAdapter::ToPlacedObject(s.craneLaunchPads.GetInitial(i)));
    }

    // ================================================================
 // 見た目(Sprite)情報の復元
 // ----------------------------------------------------------------
 // stage.spriteInstances には「rect + spriteId + rotation + flip」が
 // 入っているので、同じ rect を持つ ed.objects を探して spriteId 等を
 // 書き戻す（rect の一致でマッチングする簡易的な方法）。
 // 見つからない場合はそのまま SpriteId::None（見た目なし）になる。
 // ================================================================
    for (int i = 0; i < s.spriteInstanceCount; i++) {
        const auto& si = s.spriteInstances[i];
        for (auto& o : ed.objects) {
            if (o.spriteId == SpriteId::None &&
                o.rect.x == si.rect.x && o.rect.y == si.rect.y &&
                o.rect.width == si.rect.width && o.rect.height == si.rect.height) {
                o.spriteId = si.spriteId;
                o.rotation = si.rotation;
                o.flipX = si.flipX;
                o.flipY = si.flipY;
                break;
            }
        }
    }
#undef IMPORT_RAW_P
#undef IMPORT_RECT_P
}

// ================================================================
// 目的: エディタ配置を JSON で外部保存する。
// 入力: ed とファイル名。
// 出力: 保存成功なら true。
// 注意: 現状は JSON 読み込み関数がないため、確認/バックアップ用途が中心。
bool EditorSaveJSON(const StageEditor& ed, const char* filename) {
    std::ofstream ofs(filename);
    if (!ofs.is_open()) return false;
    ofs << "{\n  \"objects\": [\n";
    for (size_t i = 0; i < ed.objects.size(); i++) {
        const auto& o = ed.objects[i];
        ofs << "    { \"type\": \"" << GetNameEN((int)o.type)
            << "\", \"typeId\": " << (int)o.type
            << ", \"x\": " << o.rect.x << ", \"y\": " << o.rect.y
            << ", \"w\": " << o.rect.width << ", \"h\": " << o.rect.height
            // ★ 見た目(Sprite)情報も保存しておく（現状これを読むLoad関数は未実装だが、
            //    将来 EditorLoadJSON を作るときのために先に対応しておく）
            << ", \"spriteId\": \"" << SpriteDatabase::GetSpriteName(o.spriteId) << "\""
            << ", \"rotation\": " << o.rotation
            << ", \"flipX\": " << (o.flipX ? "true" : "false")
            << ", \"flipY\": " << (o.flipY ? "true" : "false")
            << " }";
        if (i + 1 < ed.objects.size()) ofs << ",";
        ofs << "\n";
    }
    ofs << "  ]\n}\n";
    return true;
}
// 目的: エディタの標準保存形式(CSV)を書き出す。
// 入力: ed とファイル名。
// 出力: 保存成功なら true。
// 注意: オブジェクト本体(type/rect/params/text)と見た目(sprite)を同時保存する。
bool EditorSaveCSV(const StageEditor& ed, const char* filename) {
    // 指定されたファイル名で書き込み用ファイルを開く
    std::ofstream ofs(filename);

    // ファイルを開けなかった場合は保存失敗
    if (!ofs.is_open()) return false;

    // 通常オブジェクト用の見出し行を書き込む
    ofs << "type,typeId,x,y,w,h,p0,p1,p2,p3,p4,p5,text,spriteId,rotation,flipX,flipY\n";

    // 配置済みの通常オブジェクトを1つずつ保存する
    for (const auto& o : ed.objects) {
        // オブジェクト名、種類番号、位置、大きさを書き込む
        ofs << GetNameEN((int)o.type) << "," << (int)o.type << ","
            << o.rect.x << "," << o.rect.y << ","
            << o.rect.width << "," << o.rect.height;

        // オブジェクトのパラメータをすべて保存する
        for (int i = 0; i < MAX_OBJ_PARAMS; i++) {
            ofs << "," << o.params[i];
        }

        // オブジェクトのテキストを保存する
        // ダブルクォーテーションで囲んでCSVに書き込む
        ofs << ",\"" << o.text << "\"";

        // 見た目(Sprite)情報を保存する
        // spriteId は名前文字列で保存する（enumの並び順が将来変わっても壊れにくいように）
        ofs << "," << SpriteDatabase::GetSpriteName(o.spriteId)
            << "," << o.rotation
            << "," << (o.flipX ? 1 : 0)
            << "," << (o.flipY ? 1 : 0)
            << "\n";
    }

    // ここから敵データであることを示す目印
    ofs << "[ENEMIES]\n";

    // 敵データ用の見出し行
    ofs << "enemyTypeId,posX,posY,p0,p1,p2,p3,p4,p5\n";

    // 配置済みの敵を1体ずつ保存する
    for (const auto& e : ed.placedEnemies) {
        // 敵の種類番号と配置位置を保存する
        ofs << (int)e.type << "," << e.pos.x << "," << e.pos.y;

        // 敵のパラメータをすべて保存する
        for (int i = 0; i < MAX_OBJ_PARAMS; i++) {
            ofs << "," << e.params[i];
        }

        // 敵1体分を書き終えたので改行する
        ofs << "\n";
    }

    // ここまで来たら保存成功
    return true;
}


// 目的: CSVからエディタ編集状態を復元する。
// 入力: 読み込むCSVファイル。
// 出力: ed.objects / ed.placedEnemies を更新し、成功時 true。
// 注意: 古いCSV（sprite列なし）も読めるよう、欠損列はデフォルト補完する。
bool EditorLoadCSV(StageEditor& ed, const char* filename) {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) return false;
    ed.objects.clear();
    ed.placedEnemies.clear();// 敵データもクリア
    ed.propSelectedIdx = -1;
    ed.propEditingParam = -1;
    ed.propEditingText = false;
    ed.selectedEnemyIdx = -1;
    std::string line;
    std::getline(ifs, line); // ヘッダースキップ

    bool inEnemySection = false; // 敵データセクションに入ったかどうかのフラグ
    while (std::getline(ifs, line)) {
        if (line.empty()) continue;
        //[ENEMIES]セクションに到達したら敵データの読み込みに切り替える
        if (line == "[ENEMIES]") {
            inEnemySection = true;
            std::getline(ifs, line);// 敵データのヘッダースキップ
            continue;
        }
        if (inEnemySection) {
            std::istringstream ss(line);
            int typeId; float posX, posY;// 敵の種類番号と配置位置を読み取る
            char cm;// カンマ区切りの読み取り用
            ss >> typeId >> cm >> posX >> cm >> posY;

            PlacedEnemy e;
            e.type = (EnemyType)typeId;
            e.pos = { posX,posY };
            InitDefaultEnemyParams(e);
            for (int i = 0; i < MAX_OBJ_PARAMS; i++) {
                float pv;
                if (ss >> cm >> pv)
                    /*カンマと数値をちゃんと読み取れたら true
                      読み取りれなかったら false*/
                    e.params[i] = pv;
            }
            ed.placedEnemies.push_back(e);
            continue;
        }


        std::istringstream ss(line);
        std::string tn;
        int tid; float x, y, w, h; char cm;
        std::getline(ss, tn, ',');
        ss >> tid >> cm >> x >> cm >> y >> cm >> w >> cm >> h;
        PlacedObject obj;

        int resolvedTypeId = -1;
        for (int i = 0; i < (int)EditorObjectType::COUNT; i++) {
            if (tn == GetNameEN(i)) {
                resolvedTypeId = i;
                break;
            }
        }

        if (resolvedTypeId >= 0) {
            obj.type = (EditorObjectType)resolvedTypeId;
        }
        else if (tid >= 0 && tid < (int)EditorObjectType::COUNT) {
            obj.type = (EditorObjectType)tid;
        }
        else {
            obj.type = EditorObjectType::PLATFORM;
        }

        obj.rect = { x, y, w, h };
        InitDefaultParams(obj);
        for (int i = 0; i < MAX_OBJ_PARAMS; i++) {
            float pv;
            if (ss >> cm >> pv) obj.params[i] = pv;
        }
        // テキスト列の読み取り（ダブルクォーテーションで囲まれている）
        if (ss.peek() == ',' || ss.peek() == ' ') ss.get();
        std::string textField;
        std::getline(ss, textField);

        // ================================================================
        // ★ 見た目(Sprite)情報の読み取り
        // ----------------------------------------------------------------
        // textField の中に「"コメント",spriteName,rotation,flipX,flipY」が
        // まとめて入ってきてしまうため、まず textField 自体をカンマで
        // 再分割して、末尾4項目を Sprite情報として取り出す。
        // 古い形式のファイル（Sprite情報が無い）の場合は分割数が足りないので、
        // その場合は何もせず spriteId=None のデフォルトのままにする。
        // ================================================================

        {
            // ダブルクォートで囲まれた text 部分と、その後ろの4項目を分離する
            std::string textPart = textField;
            std::string spriteName, rotStr, flipXStr, flipYStr;
            bool hasSpriteInfo = false;

            // ダブルクォーテーションの終わりの位置を探す
            size_t quoteEnd = std::string::npos;
            if (!textPart.empty() && textPart.front() == '"') {
                quoteEnd = textPart.find_last_of('"');
            }

            if (quoteEnd != std::string::npos && quoteEnd + 1 < textPart.size()) {
                // ダブルクォーテーションの後ろに残っている部分（先頭のカンマを除去）
                std::string rest = textPart.substr(quoteEnd + 1);
                if (!rest.empty() && rest.front() == ',') rest.erase(0, 1);

                std::istringstream restSs(rest);
                if (std::getline(restSs, spriteName, ',') &&
                    std::getline(restSs, rotStr, ',') &&
                    std::getline(restSs, flipXStr, ',') &&
                    std::getline(restSs, flipYStr, ',')) {
                    hasSpriteInfo = true;
                }

                // text本体だけを残す（前後のダブルクォートを除去）
                textPart = textPart.substr(0, quoteEnd + 1);
            }

            if (textPart.size() >= 2 && textPart.front() == '"' && textPart.back() == '"')
                textPart = textPart.substr(1, textPart.size() - 2);
            obj.text = textPart;

            if (hasSpriteInfo) {
                // 名前文字列から SpriteId を復元（見つからなければ None）
                obj.spriteId = SpriteDatabase::FindSpriteIdByName(spriteName.c_str());
                obj.rotation = (float)atof(rotStr.c_str());
                obj.flipX = (atoi(flipXStr.c_str()) != 0);
                obj.flipY = (atoi(flipYStr.c_str()) != 0);
            }
            else {
                // ★ 古いファイル（Sprite情報なし）の場合はデフォルト値のまま
                obj.spriteId = SpriteId::None;
                obj.rotation = 0.0f;
                obj.flipX = false;
                obj.flipY = false;
            }
        }

        ed.objects.push_back(obj);
    }
    return true;
}
