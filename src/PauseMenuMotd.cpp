#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/Geode.hpp>
#include <nwo5.silly-api/include.hpp>
#include <string>
#include "settings.hpp"
#include <fstream>
#include <vector>

using namespace geode::prelude;
using namespace nwo5::prelude;

std::string getMOTD() {
    static const std::vector<std::string> lines = [] {
        std::vector<std::string> result;
        auto path = Mod::get()->getResourcesDir() / "motds.txt";
        std::ifstream file(path.string());

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (!line.empty()) {
                result.push_back(line);
            }
        }

        return result;
    }();

    return lines[static_cast<size_t>(rand()) % lines.size()];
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

        std::string motd = getMOTD();
        auto label = Label::create(fmt::format("MOTD: {}", motd), Font::Gold);
        label->setID("motd"_spr);
        label->setScale(0.5f);

        if (auto menu = this->getChildByID("info-menu")) {
            menu->addChild(label);
            menu->updateLayout();
        }

        return true;
    }
};
