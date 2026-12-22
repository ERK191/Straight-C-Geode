#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <cmath>
#include <string>

using namespace geode::prelude;

namespace {
    double g_rotationTimer = 0.0;

    float computeTargetRotation(std::string const& mode, double offsetAngle, double speed, double t) {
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
        return 0.0f;
    }

    void applyVisualRotation(PlayerObject* player, float angle) {
        if (!player) {
            return;
        }
        player->setRotation(angle);
    }
}

class $modify(MyBaseGameLayer, GJBaseGameLayer) {
    void update(float dt) {
        GJBaseGameLayer::update(dt);

        auto* mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            return;
        }

        bool affectPractice = mod->getSettingValue<bool>("affect-practice");
        if (this->m_isPracticeMode && !affectPractice) {
            return;
        }

        g_rotationTimer += static_cast<double>(dt);

        auto mode = mod->getSettingValue<std::string>("visual-mode");
        double offsetAngle = mod->getSettingValue<double>("offset-angle");
        double speed = mod->getSettingValue<double>("wobble-speed");
        bool affectP2 = mod->getSettingValue<bool>("affect-p2");

        float targetAngle = computeTargetRotation(mode, offsetAngle, speed, g_rotationTimer);

        applyVisualRotation(this->m_player1, targetAngle);
        if (affectP2) {
            applyVisualRotation(this->m_player2, targetAngle);
        }
    }
};
