#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class GourdyBetaPopup : public Popup<> {
protected:
    bool setup() override {
        this->setTitle("GOURDY GUI BETA");

        auto info = CCLabelBMFont::create(
            "ORANGE TEST MENU\n\nPLAYER: coming soon\nUNLOCKS: coming soon\nRGB GARAGE: coming soon\nFRAME COUNTER: demo",
            "bigFont.fnt"
        );
        info->setScale(0.38f);
        info->setColor({255, 170, 85});
        info->setPosition(m_size / 2);
        m_mainLayer->addChild(info);

        auto status = CCLabelBMFont::create("BETA MENU WORKING!", "goldFont.fnt");
        status->setScale(0.45f);
        status->setColor({255, 120, 25});
        status->setPosition({m_size.width / 2, 35});
        m_mainLayer->addChild(status);

        return true;
    }

public:
    static GourdyBetaPopup* create() {
        auto ret = new GourdyBetaPopup();
        if (ret && ret->init(260, 190, "GJ_square01.png")) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(GourdyBetaMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_button_01.png");
        if (!sprite) return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(GourdyBetaMenu::openBeta)
        );

        auto label = CCLabelBMFont::create("G", "bigFont.fnt");
        label->setColor({255, 145, 35});
        label->setScale(0.65f);
        label->setPosition(button->getContentSize() / 2);
        button->addChild(label);
        button->setPosition({35, 35});

        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({0, 0});
        this->addChild(menu);

        return true;
    }

    void openBeta(CCObject*) {
        GourdyBetaPopup::create()->show();
    }
};
