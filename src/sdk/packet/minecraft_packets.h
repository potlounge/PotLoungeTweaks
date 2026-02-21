#pragma once

#include "packet.h"

#include <memory>

namespace potlounge {
    struct minecraft_packets {
        static std::shared_ptr<packet> create_packet(packet_id id);
    };
}
