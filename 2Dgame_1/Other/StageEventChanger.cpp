#include "StageEventChanger.h"
#include "StageGimmickSignal.h"

// 指定されたeventIdを持つDecoSpriteを探す
static DecoSprite* FindDecoSpriteByEventId(
    Stage& stage,
    int eventId
) {
    if (eventId <= 0) {
        return nullptr;
    }

    for (int i = 0; i < stage.decoSpriteCount; i++) {

        DecoSprite& deco =
            stage.decoSprites[i];

        if (deco.eventId == eventId) {
            return &deco;
        }
    }

    return nullptr;
}

// EventChangerを発動する
 void EventChanger::ApplyEventChanger(Stage& stage) {
    DecoSprite* target = FindDecoSpriteByEventId(stage,targetEventId);

    if (!originalStateSaved) {
        if (target != nullptr) {
            originalSpriteId = target->spriteId;
        }

        originalJumpMode = stage.currentJumpMode;
        originalStateSaved = true;
    }

    if (target != nullptr && changedSpriteId != SpriteId::None) {
        target->spriteId = changedSpriteId;
    }

    if (jumpMode >= 0) {
        stage.currentJumpMode = jumpMode;
    }

   triggered = true;
}

// EventChangerの変更を元へ戻す
 void EventChanger::RestoreEventChanger(Stage& stage) {
     if (!originalStateSaved) {
         return;}

     DecoSprite* target = FindDecoSpriteByEventId(stage, targetEventId);

     if (target != nullptr) {
         target->spriteId = originalSpriteId;
     }

     if (jumpMode >= 0) {
         stage.currentJumpMode = originalJumpMode;
     }
 }

void EventChanger::Update(Stage& stage, const Rectangle& playerRect) {

        // inputSignalIdが1以上なら信号型
        // 0なら従来のプレイヤー接触型
        const bool useSignal =inputSignalId > 0;

        bool active = false;
        bool wasActive = false;

        if (useSignal) { active = IsGimmickSignalActive(  stage, inputSignalId );
        wasActive = signalWasActive;
        }
        else { active =  CheckCollisionRecs( playerRect,rect );
        wasActive =playerWasInside;  }

        // OFFからONになった瞬間
        const bool activated =active && !wasActive;

        // ONからOFFになった瞬間
        const bool deactivated =!active && wasActive;

        if (activated) {
            const bool canTrigger = !oneShot ||!triggered;

            if (canTrigger) {
                ApplyEventChanger(stage);
            }
        } if (deactivated &&restoreOnExit) {
  RestoreEventChanger(stage );   }

        // 次のフレーム用に現在状態を保存する
        if (useSignal) {signalWasActive = active;
        }
        else {playerWasInside = active;
        }
    
}

void ResetEventChangers(Stage& stage) {
    // EventChangerによって変更されたDecoSpriteを
    // Export直後の初期状態へ戻す
    for (int i = 0;
        i < stage.decoSpriteCount;
        i++) {

        stage.decoSprites[i] =
            stage.decoSpritesInit[i];
    }

    for (int i = 0;
        i < stage.eventChangers.Size();
        i++) {

        EventChanger& event =
            stage.eventChangers.Get(i);

        event.triggered = false;
        event.playerWasInside = false;
        event.signalWasActive = false;

        event.originalSpriteId =
            SpriteId::None;

        event.originalJumpMode = 0;
        event.originalStateSaved = false;
    }

    stage.currentJumpMode = 0;
}