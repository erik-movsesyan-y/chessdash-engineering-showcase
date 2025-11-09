#pragma once

#include <mangl/audio.h>
#include <mangl/app.h>
#include <mangl/scene.h>
#include <mangl/effects.h>

#include <apeal/buffer.hpp>
#include "chessdash_types.h"

namespace chessdash {

class App: public AppBase<App> {
    using Base = AppBase<App>;
protected:
    void onInit() override;
    void onStart() override;
    void onResume() override;
};

} // namespace chessdash

