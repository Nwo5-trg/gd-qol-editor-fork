#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
    struct Fields {
        ListenerHandle clickListener;
        ListenerHandle moveListener;
        CCPoint prevMousePos;
        bool isPanning = false;

        CCDrawNode* drawNode = nullptr;
    };

    $override
    bool init(GJGameLevel* level, bool p1) {
        if (!LevelEditorLayer::init(level, p1)) return false;

        m_fields->drawNode = CCDrawNode::create();
        m_objectLayer->addChild(m_fields->drawNode, 9999);

        m_fields->clickListener = MouseInputEvent().listen([this](MouseInputData& data) {
            if (!Mod::get()->getSettingValue<bool>("middle-click-pan")) return;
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

            if (m_playbackMode == PlaybackMode::Playing || !Mod::get()->getSettingValue<bool>("middle-click-pan")) {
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

    $override
    void updateEditor(float dt) {
        LevelEditorLayer::updateEditor(dt);

        if (!m_fields->drawNode) return;
        m_fields->drawNode->clear();

        if (!Mod::get()->getSettingValue<bool>("group-linking")) return;
        if (!m_objects) return;

        for (auto trgNode : CCArrayExt<GameObject*>(m_objects)) {
            auto effectObj = typeinfo_cast<EffectGameObject*>(trgNode);
            if (!effectObj || effectObj->m_targetGroupID <= 0) continue;

            int targetGroup = effectObj->m_targetGroupID;
            CCPoint triggerPos = effectObj->getPosition();

            for (auto obj : CCArrayExt<GameObject*>(m_objects)) {
                if (obj && obj != effectObj && obj->belongsToGroup(targetGroup)) {
                    m_fields->drawNode->drawSegment(
                        triggerPos,
                        obj->getPosition(),
                        0.6f,
                        ccc4f(0.1f, 1.0f, 0.4f, 0.65f)
                    );
                }
            }
        }
    }
};
