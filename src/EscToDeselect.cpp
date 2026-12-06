#include <Geode/modify/EditorUI.hpp>
#include <Geode/Geode.hpp>
#include <nwo5.silly-api/include.hpp>
#include "settings.hpp"

using namespace geode::prelude;
using namespace nwo5::prelude;

class $modify(EscDeselect, EditorUI) {
    $override
    void keyDown(enumKeyCodes key, double timestamp) {
        if (key == KEY_Escape && settings::esc_deselect) {
            if (!selection::empty()) {
                selection::clear(true);
                editor::update();
                return;
            }
        }

        EditorUI::keyDown(key, timestamp);
    }
};
