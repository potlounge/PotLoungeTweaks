#pragma once

#include <memory>

#include "tweaks.h"
#include "sdk/packet/minecraft_packets.h"
#include "sdk/packet/packet.h"
#include "sdk/packet/packets/move_player.h"
#include "util/memory.h"

namespace potlounge {
    struct receive_hook {
        using original_t = void(*)(void*, void*, void*, const std::shared_ptr<packet>&);

        static void install() {
            const auto pkt = minecraft_packets::create_packet(packet_id::move_player);
            void** vtable = *reinterpret_cast<void***>(pkt->m_dispatcher);
            void* handle_fn = vtable[1];

            const auto callback = reinterpret_cast<LPVOID>(&receive_hook::callback);
            const auto original = reinterpret_cast<LPVOID*>(&receive_hook::m_original);

            memory::hook_generic(handle_fn, callback, original);
        }

        static void callback(void* this_, void* a2, void* a3, const std::shared_ptr<packet>& pkt) {
            if (!pkt || pkt->get_packet_id() != packet_id::move_player) {
                return m_original(this_, a2, a3, pkt);
            }

            const auto ci = tweaks::get().get_game_data().get_client_instance();
            const auto player = ci ? ci->get_local_player() : nullptr;
            if (!player) {
                return m_original(this_, a2, a3, pkt);
            }

            auto mp = std::static_pointer_cast<move_player_packet>(pkt);
            if (mp->m_actor_runtime_id == player->get_runtime_id() && mp->m_mode == position_mode::teleport) {
                mp->m_rotation.x = player->get_rotation().x;
                mp->m_rotation.y = player->get_rotation().y;
            }

            return m_original(this_, a2, a3, pkt);
        }

        static inline original_t m_original = nullptr;
    };
}
