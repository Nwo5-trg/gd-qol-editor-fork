#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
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
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        this->addEventListener(
            alpha::editor_touch::events::BeginFreeMove(),
                               [this](CCTouch*& touch) {
                                   if (settings::freemove_lock) {
                                       auto fields = m_fields.self();
                                       fields->isDragging = true;
                                       fields->startTouch = touch->getLocation();
                                       fields->lockAxis = 0;
                                   }
                               }
        );

        this->addEventListener(
            alpha::editor_touch::events::FinishFreeMove(),
                               [this](CCTouch*&, bool&) {
                                   auto fields = m_fields.self();
                                   fields->isDragging = false;
                                   fields->lockAxis = 0;
                               }
        );

        return true;
    }

    $override
    void keyDown(enumKeyCodes key, double timestamp) {
        if (key == KEY_Escape && settings::esc_deselect) {
            bool hasSelection = m_selectedObject || (m_selectedObjects && m_selectedObjects->count() > 0);
            if (hasSelection) {
                deselectAll();
                return;
            }
        }

        EditorUI::keyDown(key, timestamp);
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

class $modify(MyEditorPauseLayer, EditorPauseLayer) {
    $override
    bool init(LevelEditorLayer* layer) {
        if (EditorPauseLayer::init(layer) ) {
            auto editorUI = layer->getChildByType<EditorUI>(0);

            if (editorUI && settings::selected_objects) {
                auto selectedObjects = editorUI->getSelectedObjects();
                auto count = selectedObjects ? selectedObjects->count() : 0;

                auto text = fmt::format("Selected Objects: {}", count);
                auto label = CCLabelBMFont::create(text.c_str(), "goldFont.fnt");
                label->setScale(0.5f);

                if (label) {
                    label->setID("selected-objects-count");

                    if (auto menu = this->getChildByID("info-menu")) {
                        menu->addChild(label);
                        menu->updateLayout();
                    }
                }
            }

            return true;
        } else {
            return false;
        }
    }
};

