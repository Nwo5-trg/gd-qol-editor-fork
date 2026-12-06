#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/Geode.hpp>
#include <nwo5.silly-api/include.hpp>
#include "settings.hpp"

using namespace geode::prelude;
using namespace nwo5::prelude;

class $modify(EditorPauseLayer) {
    $override
    bool init(LevelEditorLayer* layer) {
        if (!EditorPauseLayer::init(layer)) {
            return false;
        }

        if (!editor::ui() || !settings::selected_objects) {
            return true;
        }

        auto label = Label::create(fmt::format("Selected Objects: {}", selection::count()), Font::Gold);
        label->setID("selected-objects-count"_spr);
        label->setScale(0.5f);

        if (auto menu = this->getChildByID("info-menu")) {
            menu->addChild(label);
            menu->updateLayout();
        }

        return true;
    }
};
