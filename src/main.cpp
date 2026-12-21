#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(MyPlayerObject, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        // Visual-only rotation reset example:
        // Keep physics/hitbox state untouched while resetting visual rotation if needed
        this->setRotation(0.f);
    }
};
