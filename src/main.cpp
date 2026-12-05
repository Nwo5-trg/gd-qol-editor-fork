#include <Geode/modify/EditorUI.hpp>
#include <Geode/Geode.hpp>
#include <alphalaneous.editor-touch-api/Events.hpp>
#include "settings.hpp"

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    struct Fields {
        int lockAxis = 0;
        CCPoint startTouch = CCPointZero;
        bool isDragging = false;
    };

    $override
    bool init(LevelEditorLayer* editorLayer) {
        if (EditorUI::init(editorLayer)){
            this->addEventListener(alpha::editor_touch::events::BeginFreeMove(), [this](CCTouch*& touch) {
                if (settings::freemove_lock) {
                    auto fields = m_fields.self();
                    fields->isDragging = true;
                    fields->startTouch = touch->getLocation();
                    fields->lockAxis = 0;
                }
            });

            this->addEventListener(alpha::editor_touch::events::FinishFreeMove(), [this](CCTouch*&, bool&) {
                auto fields = m_fields.self();
                fields->isDragging = false;
                fields->lockAxis = 0;
            });

            return true;
        } else {
            return false;
        }
    }

    $override
    void ccTouchMoved(CCTouch* touch, CCEvent* event) {
        auto fields = m_fields.self();

        if (fields->isDragging && settings::freemove_lock) {
            bool ctrlHeld = CCDirector::sharedDirector()->getKeyboardDispatcher()->getControlKeyPressed();
            if (ctrlHeld) {
                if (fields->lockAxis == 0) {
                    CCPoint diff = touch->getLocation() - fields->startTouch;

                    if (std::abs(diff.x) > 4.0f || std::abs(diff.y) > 4.0f) {
                        if (std::abs(diff.x) >= std::abs(diff.y)) {
                            fields->lockAxis = 1;
                        } else {
                            fields->lockAxis = 2;
                        }
                    }
                }
            } else {
                fields->lockAxis = 0;
            }
        }

        EditorUI::ccTouchMoved(touch, event);
    }

    $override
    void moveObject(GameObject* obj, CCPoint delta) {
        auto fields = m_fields.self();

        if (settings::freemove_lock) {
            if (fields->lockAxis == 1) {
                delta.y = 0.0f;
            } else if (fields->lockAxis == 2) {
                delta.x = 0.0f;
            }
        }

        EditorUI::moveObject(obj, delta);
    }
};
