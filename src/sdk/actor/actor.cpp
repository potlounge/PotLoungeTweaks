#include "actor.h"

#include <libhat/access.hpp>

namespace potlounge {
    uint64_t actor::get_runtime_id() {
        static constexpr auto offset = 0x520;
        return hat::member_at<uint64_t>(this, offset);
    }

    glm::vec2 actor::get_rotation() {
        static constexpr auto offset = 0x120;
        return hat::member_at<glm::vec2>(this, offset);
    }
}