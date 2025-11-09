#pragma once

#include <chessdash_types.h>

namespace chessdash {

// Main Screens
struct ScreenButtonInfo {
    String title;
    SlotVoid action;

    Rect frame{};
};

using ScreenButtonInfoList = std::vector<ScreenButtonInfo>;

struct ScreenButtonParams {
    Texture texture;
    String text;
    Texture icon;
    Rect rect;
    M::Orientation orientation;
    bool hidden;
    bool checked;
    SlotVoid onPush;
    SlotBool onCheck;
};

using ScreenButtonParamsA = const ScreenButtonParams&;

struct ScreenLabelParams {
    String text;
    Point pos;
};

using ScreenLabelParamsA = const ScreenLabelParams&;


}  // namespace chessdash

