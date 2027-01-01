//
// Created by roksa on 2027-01-01.
//

#include "SpaceStation.h"

namespace Game::SpacePirate {
    void SpaceStation::Load(const nlohmann::json &cfg) {
        if (!cfg.contains("model")) return;
        const auto p = cfg.value("position", nlohmann::json::object());

        m_offset = {p.value("x", 0.0f), p.value("y", 0.0f), p.value("z", 0.0f)};
        m_position = m_offset;
        m_parent = cfg.value("parent", "");

        const float size = cfg.value("size", 500.0f);
        m_range = cfg.value("range", size);

        m_model = LoadModel(cfg.at("model").get<std::string>().c_str());
        m_loaded = m_model.meshCount > 0;

        const BoundingBox box = GetModelBoundingBox(m_model);
        const Vector3 d = Vector3Subtract(box.max, box.min);

        const float largest = std::max({d.x, d.y, d.z});

        m_scale = largest > 0.0f ? size / largest : 1.0f;
        m_center = Vector3Scale(Vector3Add(box.min, box.max), 0.5f * m_scale);
    }

    void SpaceStation::Update(const SolarSystemManager &solarSystem) {
        Vector3 parent{};
        if (m_parent.empty() || !solarSystem.GetCoordinates(m_parent, parent)) return;

        const Vector3 next = Vector3Add(parent, m_offset);
        m_delta = m_placed ? Vector3Subtract(next, m_position) : Vector3{};
        m_position = next;
        m_placed = true;
    }

    void SpaceStation::Draw() const {
        if (m_loaded) DrawModel(m_model, Vector3Subtract(m_position, m_center), m_scale, WHITE);
    }

    bool SpaceStation::InRange(const Vector3 &pos) const {
        return m_loaded && Vector3Distance(pos, m_position) <= m_range;
    }
}

