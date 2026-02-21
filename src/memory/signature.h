#pragma once

#include <tuple>
#include <libhat/fixed_string.hpp>

namespace potlounge {
    struct minecraft_packets_create_packet {
        static constexpr auto pattern = hat::fixed_string {
            "48 8B C4 55 41 56 41 57 48 8B EC 48 83 EC ? 48 C7 45 ? ? ? ? ? 48 89 58 ? 48 89 70 ? 48 89 78 ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 45 ? 4C 8B F1 48 89 4D"
        };
    };

    struct client_instance_update {
        static constexpr auto pattern = hat::fixed_string {
            "48 8B C4 55 41 54 41 55 41 56 41 57 48 8D A8 ? ? ? ? 48 81 EC ? ? ? ? 48 C7 44 24 ? ? ? ? ? 48 89 58 ? 48 89 70 ? 48 89 78 ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 85 ? ? ? ? 44 0F B6 EA"
        };
    };

    struct item_delay_fix {
        static constexpr auto pattern = hat::fixed_string {
            "FF D7 49 8B 06 49 8B CE FF 90 ? ? ? ? 32 DB"
        };
    };

    using signature_list = std::tuple<
        minecraft_packets_create_packet,
        item_delay_fix,
        client_instance_update
    >;

    template <typename T>
    concept is_signature = requires {
        { T::pattern };
    };
}