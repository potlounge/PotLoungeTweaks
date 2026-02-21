#pragma once

#include <cstdint>
#include <glm/vec2.hpp>

namespace potlounge {
    struct actor {
        uint64_t get_runtime_id();
        glm::vec2 get_rotation();
    };
}
