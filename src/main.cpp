#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <cmath>
#include <string>

using namespace geode::prelude;

namespace {
    float g_timer = 0.f;

    void applyFunnyVisuals(PlayerObject* player, std::string const& mode, float speed, float dt) {
        if (!player) return;

        if (mode == "locked-0") {
            player->setRotation(0.f);
        } else if (mode == "weird-offset") {
            // Quirky angled drift/offset look similar to the clip
            float wave = std::sin(g_timer * (speed * 0.5f)) * 45.f;
            player->setRotation(wave + 25.f);
        } else if (mode == "spin-chaos") {
            player->setRotation(player->getRotation() + speed * 45.f * dt);
        } else if (mode == "wobble") {
            float jitter = std::sin(g_timer * speed * 3.f) * 22.f;
            player->setRotation(jitter);
        } else if (mode == "upside-down") {
            player->setRotation(180.f);
        }
    }
}

class $modify(StraightCGameLayer, GJBaseGameLayer) {
    void update(float dt) {
        GJBaseGameLayer::update(dt);
        g_timer += dt;

        auto mod = Mod::get();
        auto mode = mod->getSettingValue<std::string>("visual-mode");
        auto speed = static_cast<float>(mod->getSettingValue<double>("wobble-speed"));
        auto affectP2 = mod->getSettingValue<bool>("affect-p2");

        applyFunnyVisuals(m_player1, mode, speed, dt);
        if (affectP2) {
            applyFunnyVisuals(m_player2, mode, speed, dt);
        }
    }
};

class $modify(StraightCPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto btnSpr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        if (!btnSpr) {
            btnSpr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        }
        btnSpr->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            btnSpr,
            this,
            menu_selector(StraightCPauseLayer::onOpenStraightCSettings)
        );
        btn->setID("straight-c-settings-btn"_spr);

        if (auto menu = this->getChildByID("right-button-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setPosition({ 45.f, 120.f });
            fallbackMenu->addChild(btn);
            this->addChild(fallbackMenu, 10);
        }
    }

    void onOpenStraightCSettings(CCObject*) {
        geode::openSettingsPopup(Mod::get());
    }
};
