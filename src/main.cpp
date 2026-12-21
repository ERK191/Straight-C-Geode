#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(StraightIconPlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);

        // Visual-only rotation reset; leave hitboxes, position, and physics untouched.
        this->setRotation(0.f);
    }
};
