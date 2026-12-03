#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
    struct Fields {
        ListenerHandle clickListener;
        ListenerHandle moveListener;
        CCPoint prevMousePos;
        bool isPanning = false;
    };

    $override
    bool init(GJGameLevel* level, bool p1) {
        if (!LevelEditorLayer::init(level, p1)) return false;

        m_fields->clickListener = MouseInputEvent().listen([this](MouseInputData& data) {
            if (m_playbackMode == PlaybackMode::Playing) return;

            if (data.button == MouseInputData::Button::Middle) {
                if (data.action == MouseInputData::Action::Press) {
                    m_fields->prevMousePos = getMousePos();
                    m_fields->isPanning = true;
                } else if (data.action == MouseInputData::Action::Release) {
                    m_fields->isPanning = false;
                }
            }
        });

        m_fields->moveListener = MouseMoveEvent().listen([this](int32_t x, int32_t y) {
            if (!m_fields->isPanning) return;

            if (m_playbackMode == PlaybackMode::Playing) {
                m_fields->isPanning = false;
                return;
            }

            auto mousePos = getMousePos();
            CCPoint mouseDelta = mousePos - m_fields->prevMousePos;
            m_fields->prevMousePos = mousePos;

            m_objectLayer->setPosition(m_objectLayer->getPosition() + mouseDelta);
            m_editorUI->m_swipeStart += mouseDelta;

            m_editorUI->constrainGameLayerPosition(-100, -100);
            m_editorUI->updateSlider();
        });

        return true;
    }
};
