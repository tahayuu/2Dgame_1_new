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
    return ConvertRectObject(block,EditorObjectType::BREAKABLE_BLOCK) ;
}


PlacedObject GimmickAdapter::ToPlacedObject(const BreakableBlock& block) {
    return ConvertRectObject(block,EditorObjectType::BOTTOM_BREAK_BLOCK);
}


PlacedObject GimmickAdapter::ToPlacedObject(const GravityBlock& block) {
    return ConvertRectObject(block, EditorObjectType::GRAVITY_BLOCK);
}