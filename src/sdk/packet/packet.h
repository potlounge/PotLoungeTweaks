#pragma once

#include "packet_id.h"

namespace potlounge {
    enum class packet_priority : int {
        immediate = 0,
        high = 1,
        medium = 2,
        low = 3,
    };

    enum class reliability : int {
        reliable,
        reliable_ordered,
        unreliable,
        unreliable_sequenced
    };

    enum class compressibility : int {
        compressible = 0,
        uncompressible = 1,
    };

    struct packet {
        packet_priority m_priority = packet_priority::medium;
        reliability m_reliability = reliability::reliable;
        uint8_t m_client_sub_id = 0;
        bool m_is_handled = false;
        class i_packet_handler_dispatcher* m_dispatcher = nullptr;
        compressibility m_compressibility = compressibility::compressible;

        virtual ~packet() = default;
        virtual packet_id get_packet_id();
    };
}