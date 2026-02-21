#pragma once

#include <cstdint>

namespace potlounge {
    enum class packet_id : uint32_t {
        unknown = 0,
        move_player = 0x13
    };
}
