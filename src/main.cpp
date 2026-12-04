#include <Geode/modify/EditorUI.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    struct Fields {
        int lockAxis = 0;
        CCPoint startTouch = CCPointZero;
        bool isDragging = false;
    };

    $override
    bool ccTouchBegan(CCTouch* touch, CCEvent* event) {
        if (!m_freeMoveEnabled || !Mod::get()->getSettingValue<bool>("freemove-axis-lock")) {
            return EditorUI::ccTouchBegan(touch, event);
        }

        m_fields->isDragging = true;
        m_fields->startTouch = touch->getLocation();
        m_fields->lockAxis = 0;

        return EditorUI::ccTouchBegan(touch, event);
    }

    $override
    void ccTouchMoved(CCTouch* touch, CCEvent* event) {
        if (!m_freeMoveEnabled || !m_fields->isDragging || !Mod::get()->getSettingValue<bool>("freemove-axis-lock")) {
            EditorUI::ccTouchMoved(touch, event);
            return;
        }

        bool shiftHeld = CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed();
        if (!shiftHeld) {
            m_fields->lockAxis = 0;
            EditorUI::ccTouchMoved(touch, event);
            return;
        }

        if (m_fields->lockAxis == 0) {
            CCPoint diff = touch->getLocation() - m_fields->startTouch;

            if (std::abs(diff.x) > 4.0f || std::abs(diff.y) > 4.0f) {
                if (std::abs(diff.x) >= std::abs(diff.y)) {
                    m_fields->lockAxis = 1;
                } else {
                    m_fields->lockAxis = 2;
                }
            }
        }

        EditorUI::ccTouchMoved(touch, event);
    }

    $override
    void ccTouchEnded(CCTouch* touch, CCEvent* event) {
        m_fields->isDragging = false;
        m_fields->lockAxis = 0;
        EditorUI::ccTouchEnded(touch, event);
    }

    $override
    void ccTouchCancelled(CCTouch* touch, CCEvent* event) {
        m_fields->isDragging = false;
        m_fields->lockAxis = 0;
        EditorUI::ccTouchCancelled(touch, event);
    }

    $override
    void moveObject(GameObject* obj, CCPoint delta) {
        if (m_freeMoveEnabled && Mod::get()->getSettingValue<bool>("freemove-axis-lock")) {
            if (m_fields->lockAxis == 1) {
                delta.y = 0.0f;
            } else if (m_fields->lockAxis == 2) {
                delta.x = 0.0f;
            }
        }

        EditorUI::moveObject(obj, delta);
    }
};
