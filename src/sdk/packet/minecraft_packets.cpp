#include "minecraft_packets.h"

#include "memory/result.h"
#include "memory/signature.h"
#include "util/memory.h"

namespace potlounge {
    std::shared_ptr<packet> minecraft_packets::create_packet(const packet_id id) {
        static const auto fn = signature_result<minecraft_packets_create_packet>::value;
        return memory::call_fastcall<std::shared_ptr<packet>>(fn, id);
    }
}
