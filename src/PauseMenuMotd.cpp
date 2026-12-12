#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/Geode.hpp>
#include <nwo5.silly-api/include.hpp>
#include "settings.hpp"

using namespace geode::prelude;
using namespace nwo5::prelude;

static std::string getMOTD() {
    // just incase anyone changes this im checking if its valid
    auto path = Mod::get()->getResourcesDir() / "motds.json";
    std::ifstream file(path.string());
    const auto json = matjson::parse(file).unwrapOrDefault();

    auto messages = json["messages"].asArray();

    if (messages.isErr()) {
        return "";
    }
    
    return random::choice(messages.unwrap()).asString().unwrapOrDefault();
}





class $modify(EditorPauseLayer) {
    $override
    bool init(LevelEditorLayer* layer) {
        if (!EditorPauseLayer::init(layer)) {
            return false;
        }

        if (!editor::ui() || !settings::pause_menu_motd) {
            return true;
        }

        auto label = Label::create(fmt::format("MOTD: {}", getMOTD()), Font::Gold);
        label->setID("motd"_spr);
        label->setScale(0.5f);

        if (auto menu = this->getChildByID("info-menu")) {
            menu->addChild(label);
            menu->updateLayout();
        }

        return true;
    }
};
