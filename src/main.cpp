#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class $modify(MyLevelEditorLayer, LevelEditorLayer) {
    struct Fields {
        CCDrawNode* drawNode = nullptr;
    };

    $override
    bool init(GJGameLevel* level, bool p1) {
        if (!LevelEditorLayer::init(level, p1)) return false;

        m_fields->drawNode = CCDrawNode::create();
        m_objectLayer->addChild(m_fields->drawNode, 9999);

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
