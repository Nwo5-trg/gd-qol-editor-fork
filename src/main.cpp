#include <Geode/modify/EditorUI.hpp>
#include <Geode/Geode.hpp>
#include "settings.hpp"

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    struct Fields {
        int lockAxis = 0;
        CCPoint startTouch = CCPointZero;
        bool isDragging = false;
    };

    $override
    bool ccTouchBegan(CCTouch* touch, CCEvent* event) {
        auto fields = m_fields.self();

        if (!m_freeMoveEnabled || !settings::freemove_lock) {
            return EditorUI::ccTouchBegan(touch, event);
        }

        fields->isDragging = true;
        fields->startTouch = touch->getLocation();
        fields->lockAxis = 0;

        return EditorUI::ccTouchBegan(touch, event);
    }

    $override
    void ccTouchMoved(CCTouch* touch, CCEvent* event) {
        auto fields = m_fields.self();

        if (!m_freeMoveEnabled || !fields->isDragging || !settings::freemove_lock) {
            EditorUI::ccTouchMoved(touch, event);
            return;
        }

        bool shiftHeld = CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed();
        if (!shiftHeld) {
            fields->lockAxis = 0;
            EditorUI::ccTouchMoved(touch, event);
            return;
        }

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

        EditorUI::ccTouchMoved(touch, event);
    }

    $override
    void ccTouchEnded(CCTouch* touch, CCEvent* event) {
        auto fields = m_fields.self();

        fields->isDragging = false;
        fields->lockAxis = 0;
        EditorUI::ccTouchEnded(touch, event);
    }

    $override
    void ccTouchCancelled(CCTouch* touch, CCEvent* event) {
        auto fields = m_fields.self();

        fields->isDragging = false;
        fields->lockAxis = 0;
        EditorUI::ccTouchCancelled(touch, event);
    }

    $override
    void moveObject(GameObject* obj, CCPoint delta) {
        auto fields = m_fields.self();

        if (m_freeMoveEnabled && settings::freemove_lock) {
            if (fields->lockAxis == 1) {
                delta.y = 0.0f;
            } else if (fields->lockAxis == 2) {
                delta.x = 0.0f;
            }
        }

        EditorUI::moveObject(obj, delta);
    }
};
