#include <Geode/modify/EditorUI.hpp>
#include <Geode/Geode.hpp>
#include <alphalaneous.editor-touch-api/EditorTouch.hpp>
#include <nwo5.silly-api/include.hpp>
#include "settings.hpp"

using namespace geode::prelude;
using namespace nwo5::prelude;
using namespace alpha::editor_touch;

class $modify(RightClickDeleteUI, EditorUI) {
    $override
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        this->addEventListener(TouchBegin(), [this](TouchAction& ret, alpha::dispatcher::Touch* touch) {
            if (!settings::right_click_delete) return false;
            if (m_editorLayer->m_playbackMode == PlaybackMode::Playing) return false;

            if (touch->getButton() == geode::MouseInputData::Button::Right) {
                ret = TouchAction::Swallow;
                this->tryDelete(touch->getLocation());
                return true;
            }
            return false;
        });

        this->addEventListener(TouchMoved(), [this](alpha::dispatcher::Touch* touch) {
            if (!settings::right_click_delete) return false;
            if (m_editorLayer->m_playbackMode == PlaybackMode::Playing) return false;

            if (touch->getButton() == geode::MouseInputData::Button::Right && m_swipeEnabled) {
                this->tryDelete(touch->getLocation());
            }
            return false;
        });

        return true;
    }

    void tryDelete(CCPoint screenPos) {
        if (!m_editorLayer || !m_editorLayer->m_objectLayer) return;

        auto worldPos = m_editorLayer->m_objectLayer->convertToNodeSpace(screenPos);
        if (auto obj = m_editorLayer->objectAtPosition(worldPos)) {
            if (obj->m_isSelected) {
                this->deselectObject(obj);
            }
            this->deleteObject(obj, false); // for anyone reading the code YES THAT IS SUPPOSED TO BE FALSE bc for some fuckass reason robtop fliped them so now false means that it is in the undo history
        }
    }
};
