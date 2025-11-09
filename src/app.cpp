#include "app.h"

#include "res.h"
#include "gui.h"

#include "intro_screen.h"
#include <monetization.h>

#include <mangl/ads.h>

static mangl::Main<chessdash::App> manglMain_;

namespace chessdash {

void App::onInit()
{
#if APEAL_OS_DESKTOP
    constexpr Size Resolution_iPhone5{320, 568};
    constexpr Size Resolution_iPhoneX{375, 812};
    constexpr Size Resolution_iPhone6s{750, 1334};
    constexpr Size Resolution_iPhone15{393, 852};
    constexpr Size Resolution_iPad{1024, 1366};
    constexpr Size Resolution_tab{1752, 2800};
    constexpr Size Resolution_Biggest_tab{1848, 2960};
    constexpr Size Resolution_square{1000, 1000};

    constexpr Size Resolution_Pad{375, 512};

    Env::interfaceIdiom = InterfaceIdiom::Phone;
    constexpr Padding Padding_iPhoneX{.t = 44, .b =  34};
    constexpr Padding Padding_iPad{.t = 44, .b = 34};

    Real zoom{1.6};
   Env::setApplicationSize(Resolution_iPhoneX, Padding_iPhoneX);
    Env::setInterfaceIdiom(InterfaceIdiom::Phone);


    Cord sscale = 0.3;

#ifdef CHESSDASH_DEMO_GAMEPLAY
    Env::setInterfaceIdiom(InterfaceIdiom::Tablet);
    Env::setApplicationSize({580, 800});
#endif

#endif

    Gui::init();
    Gui::introTex.load(Res::texturePath(TexturesRes::Intro));
}

void App::onStart() {

    Size bannerLayout = Ads::defaultBannerSize();

    Env::setLayoutWidth(320);

    if (Env::isTablet()) {
        Env::setLayoutWidth(360);

        auto ratio = Env::applicationRect.h / Env::applicationRect.w;
        if (ratio < 1.45) {
            Env::setLayoutWidth(400);
        }
    }

    bannerLayout.w = Env::layoutSize.w;

    Ads::setBannerLayout(bannerLayout);


    switchScreen<IntroScreen>();
}

void App::onResume() {
    Base::onResume();

    Monetization::processEvent(MonetizationEvent::AppActivate);
}


}  // namespace chessdash
