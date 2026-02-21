#pragma once

#include "../packet.h"
#include "glm/glm.hpp"

namespace potlounge {
    enum class teleport_cause : int {
        unknown = 0,
        projectile = 1,
        chorus_fruit = 2,
        command = 3,
        behavior = 4,
        count = 5,
    };

    enum class position_mode : uint8_t {
        normal = 0,
        respawn = 1,
        teleport = 2,
        only_head_rotation = 3
    };

    struct move_player_packet final : packet {
        uint64_t m_actor_runtime_id;
        glm::vec3 m_position;
        glm::vec2 m_rotation;
        float m_y_head_rot;
        position_mode m_mode;
        bool m_on_ground;
        uint64_t m_riding_id;
        teleport_cause m_cause;
        int m_source_entity_type;
        uint64_t m_tick;
    };
}