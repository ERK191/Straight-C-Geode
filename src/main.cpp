#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <cmath>
#include <string>

using namespace geode::prelude;

namespace {
    double g_timer = 0.0;

    float getFunnyAngle(std::string const& mode, double offsetAngle, double speed, double t) {
        if (mode == "locked-0") {
            return 0.0f;
        }
        if (mode == "weird-offset") {
            return static_cast<float>(offsetAngle);
        }
        if (mode == "spin-chaos") {
            return static_cast<float>(std::fmod(t * speed * 45.0, 360.0));
        }
        if (mode == "wobble") {
            return static_cast<float>(std::sin(t * speed) * offsetAngle);
        }
        if (mode == "upside-down") {
            return 180.0f;
        }
        if (mode == "jitter") {
            return static_cast<float>(std::sin(t * speed * 37.0) * std::cos(t * speed * 19.0) * offsetAngle);
        }
        if (mode == "pendulum") {
            return static_cast<float>(std::sin(t * speed * 2.0) * 65.0);
        }
        if (mode == "disco-flip") {
            return (std::fmod(t * speed, 1.0) < 0.5) ? 0.0f : 180.0f;
        }
        return 0.0f;
    }

    void applyVisualRotation(PlayerObject* player, float angle) {
        if (!player) {
            return;
        }
        player->setRotation(angle);
    }
}

class $modify(StraightCPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto* menu = this->getChildByID("left-button-menu");
        if (!menu) {
            menu = CCMenu::create();
            menu->setID("straight-c-settings-menu");
            menu->setPosition({ 40.f, 40.f });
            this->addChild(menu);
        }

        auto* spr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        if (!spr) {
            return;
        }
        spr->setScale(0.75f);

        auto* btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(StraightCPauseLayer::onOpenStraightCSettings)
        );
        btn->setID("straight-c-settings-btn");
        menu->addChild(btn);
        menu->updateLayout();
    }

    void onOpenStraightCSettings(CCObject*) {
        geode::openSettingsPopup(Mod::get());
    }
};

class $modify(StraightCGameLayer, GJBaseGameLayer) {
    void update(float dt) {
        GJBaseGameLayer::update(dt);

        auto* mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            return;
        }

        if (this->m_isPracticeMode && !mod->getSettingValue<bool>("affect-practice")) {
            return;
        }

        g_timer += static_cast<double>(dt);

        auto mode = mod->getSettingValue<std::string>("visual-mode");
        double offsetAngle = mod->getSettingValue<double>("offset-angle");
        double speed = mod->getSettingValue<double>("wobble-speed");
        bool affectP2 = mod->getSettingValue<bool>("affect-p2");

        float targetAngle = getFunnyAngle(mode, offsetAngle, speed, g_timer);

        applyVisualRotation(this->m_player1, targetAngle);
        if (affectP2) {
            applyVisualRotation(this->m_player2, targetAngle);
        }
    }
};
