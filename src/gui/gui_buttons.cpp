#include <gui.h>

namespace chessdash {

class GuiScreenButtonWidget: public ButtonContentWidget {
    ScreenButtonParams params_;
    GuiWidgetType widgetType_;

    StackWidgetP stackWidget_{};
    PrimP backgroundPrim_{};
    PrimP borderPrim_{};
    PrimP texturePrim_{};
    PrimP iconPrim_{};
    LabelP textLabel_{};

    bool haveGradient_;
    ColorGradient gradient_;
    Cord textSize_;

public:
    GuiScreenButtonWidget(ScreenButtonParamsA params, GuiWidgetType widgetType) {
        params_ = params;
        widgetType_ = widgetType;

        auto& theme = Gui::theme;

        switch (widgetType) {
            using enum GuiWidgetType;
        case ScreenMainButton:
            haveGradient_ = true;
            gradient_ = theme.mainGradientColors;
            textSize_ = theme.screenButtonMainTextSize;
            break;
        case ScreenButton:
            haveGradient_ = true;
            gradient_ = theme.screenGradientColors;
            textSize_ = theme.screenButtonTextSize;
            break;
        case GameButton:
            haveGradient_ = false;
            gradient_ = theme.screenGradientColors;
            textSize_ = theme.gameButtonTextSize;
            break;

        default:
            MDebugTrap();
            break;
        }

    }

protected:
    void onCreate(SceneP scene) override {

        stackWidget_ = scene->newStackWidget();
        addChildItem(stackWidget_);

        backgroundPrim_ = scene->newBox();
        stackWidget_->addPrim(backgroundPrim_);

        borderPrim_ = scene->newRect();
        stackWidget_->addPrim(borderPrim_);

        Flags textAlign{M::AlignCenterAll};
        Cord textRight = 0;


        if (params_.texture) {
            Cord my = widgetType_ == GuiWidgetType::ScreenButton ? 6 : 12;
            Cord h = params_.rect.h - my * 2;
            auto sz = params_.texture.sizeByHeight(h);
            Cord mx = (params_.rect.w - sz.w) * 0.5;

            texturePrim_ = scene->newTexture(params_.texture);

            stackWidget_->addPrim(texturePrim_, {
                .left = mx,
                .top = my,
                .right = mx,
                .bottom = my,
            });
        }

        if (params_.icon) {
            Cord my = 16;
            Cord h = params_.rect.h - my * 2;
            Cord mx = my;

            if (GuiWidgetType::GameButton == widgetType_) {
                bool wide = params_.rect.w > 80;
                mx = wide ? 6 : 3;
                h = textSize_ + 2;
                my = (params_.rect.h - h) / 2;
                textAlign = M::AlignRightCenter;

                textRight = mx + 3;
            }

            auto sz = params_.icon.sizeByHeight(h);

            iconPrim_ = scene->newTexture(params_.icon);

            stackWidget_->addPrim(iconPrim_, {
                .left = mx,
                .top = my,
                .bottom = my,
                .width = sz.w,
            });
        }



        if (!params_.text.empty()) {
            textLabel_ = scene->newLabel({
                .text = params_.text,
                .textSize = textSize_,
                .flags = textAlign,
            });

            stackWidget_->addWidget(textLabel_, {
                .left = 0,
                .top = 0,
                .right = textRight,
                .bottom = 0,
            });
        }
    }

    void onPressedState(bool pressed) override {
        auto& theme = Gui::theme;

        if (texturePrim_) texturePrim_->setGradient(gradient_);
        if (iconPrim_) iconPrim_->setGradient(gradient_);
        if (textLabel_) {
            if (haveGradient_)
                textLabel_->setGradient(gradient_);
            else
                textLabel_->setColor(theme.labelColor);
        }

        if (!pressed) {
            backgroundPrim_->setColor(theme.screenButtonBackgroundColor);
            borderPrim_->setColor(theme.screenButtonBorderColor);
        } else {  // Pressed state
            backgroundPrim_->setColor(theme.screenButtonPressedBackgroundColor);
            borderPrim_->setColor(theme.screenButtonDisabledBorderColor);
        }
    }

    void onEnable(bool enabled) override {
        auto& theme = Gui::theme;

        if (enabled) {
            onPressedState(false);
        } else {
            backgroundPrim_->setColor(theme.screenButtonDisabledBackgroundColor);
            borderPrim_->setColor(theme.screenButtonDisabledBorderColor);
            if (texturePrim_) texturePrim_->setColor(theme.screenButtonDisabledTextColor);
            if (iconPrim_) iconPrim_->setColor(theme.screenButtonDisabledTextColor);
            if (textLabel_) textLabel_->setColor(theme.screenButtonDisabledTextColor);
        }
    }

    void onMove(RectA rect) override {
        stackWidget_->move(rect);
    }

};

class GuiToolButtonWidget: public ButtonContentWidget {
    Texture texture_{};
    StackWidgetP backgroundWidget_{};
    PrimP texturePrim_{};

public:
    explicit GuiToolButtonWidget(ScreenButtonParamsA params) {
        texture_ = params.texture;
    }


protected:
    void onCreate(SceneP scene) override {
        backgroundWidget_ = scene->newStackWidget();
        addChildItem(backgroundWidget_);

        texturePrim_ = scene->newTexture(texture_.getFrame(0));
        backgroundWidget_->addPrim(texturePrim_);
    }

    void onPressedState(bool pressed) override {
        if (pressed) {
            texturePrim_->clearColors();
        } else {
            texturePrim_->clearColor()->setColors(Gui::theme.mainGradientColors);
        }
    }

    void onEnable(bool enabled) override {
        if (enabled) {
            texturePrim_->clearColor()->setColors(Gui::theme.mainGradientColors);
        } else {
            texturePrim_->clearColors()->setColor(Gui::theme.toolButtonDisabledColor);
        }
    }

    void onMove(RectA rect) override {
        backgroundWidget_->move(rect);
    }
};


ButtonP Gui::buildScreenMainButtonImpl(ScreenButtonParamsA params, GuiWidgetType widgetType) {

    auto scene = App::getScene();

    auto button = scene->newButton({
        .widget = scene->newWidgetArg<GuiScreenButtonWidget>(params, widgetType),
        .rect = params.rect,
        .onPush = params.onPush,
    });

    if (params.orientation == M::Orientation180) {
        button->setOrientation(params.orientation);
    }

    if (params.hidden)
        button->setVisible(false);


    return button;
}


ButtonP Gui::buildScreenMainButton(ScreenButtonParamsA params) {
    return buildScreenMainButtonImpl(params, GuiWidgetType::ScreenMainButton);
}

ButtonP Gui::buildScreenButton(ScreenButtonParamsA params) {
    return buildScreenMainButtonImpl(params, GuiWidgetType::ScreenButton);
}

ButtonP Gui::buildGameButton(ScreenButtonParamsA params) {
    return buildScreenMainButtonImpl(params, GuiWidgetType::GameButton);
}


ButtonP Gui::buildScreenSelectionButton(ScreenButtonParamsA params) {
    return buildScreenMainButtonImpl(params, GuiWidgetType::ScreenButton);
}


ButtonP Gui::buildScreenToolButton(ScreenButtonParamsA params) {

    auto scene = App::getScene();

    auto button = scene->newButton({
        .widget = scene->newWidgetArg<GuiToolButtonWidget>(params),
        .rect = params.rect,
        .margins = {.a = 20},
        .onPush = params.onPush,
    });

    return button;
}

CheckboxP Gui::buildScreenToolCheckbox(ScreenButtonParamsA params) {
    auto scene = App::getScene();

    auto onWidget = scene->newStackWidget({});

    auto texturePrim = scene->newTexture(params.texture.getFrame(0));
    texturePrim->setColors(theme.mainGradientColors);

    onWidget->addPrim(texturePrim);


    auto pressedOnWidget = scene->newStackWidget({});
   
    texturePrim = scene->newTexture(params.texture.getFrame(0));

    pressedOnWidget->addPrim(texturePrim);


    auto offWidget = scene->newStackWidget({});

    texturePrim = scene->newTexture(params.texture.getFrame(2));
    texturePrim->setColors(theme.mainGradientColors);

    offWidget->addPrim(texturePrim);


    auto pressedOffWidget = scene->newStackWidget({});


    texturePrim = scene->newTexture(params.texture.getFrame(2));

    pressedOffWidget->addPrim(texturePrim);


    auto checkbox = scene->newCheckbox({
        .rect = params.rect,
        .onWidget = onWidget,
        .onPressedWidget = pressedOnWidget,
        .offWidget = offWidget,
        .offPressedWidget = pressedOffWidget,

        .checked = params.checked,

        .onCheck = params.onCheck,
    });

    return checkbox;
}


void Gui::buildBackButton() {
    auto safe = Env::getSafeArea();

    auto buttonRect = theme.navButtonSize.rect<Rect>();
    buttonRect.x = safe.x + theme.navButtonScreenMargin.w;
    buttonRect.y = titleRect.top() - buttonRect.h - theme.navButtonScreenMargin.w;

    backButton = buildScreenToolButton({
        .texture = guiTex.navBackButton,
        .rect = buttonRect,
        .onPush = App::popScreen,
    });
}


void Gui::buildCloseButton() {
    auto safe = Env::getSafeArea();

    auto buttonRect = theme.navButtonSize.rect<Rect>();

    buttonRect.x = safe.right() - buttonRect.w - theme.navButtonScreenMargin.w;
    buttonRect.y = titleRect.top() - buttonRect.h - theme.navButtonScreenMargin.w;

    closeButton = buildScreenToolButton({
        .texture = guiTex.navCloseButton,
        .rect = buttonRect,
        .onPush = App::popScreenTop,
    });

}



}  // namespace chessdash

