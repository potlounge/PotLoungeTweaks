#pragma once

#include <cstddef>

namespace potlounge {
    template <typename tag_t>
    struct signature_result {
        static inline std::byte* value{ nullptr };
    };
}