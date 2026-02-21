#pragma once

#include "tweaks.h"
#include "memory/result.h"
#include "memory/signature.h"
#include "sdk/client_instance.h"
#include "util/memory.h"

namespace potlounge {
    struct update_hook {
        using original_t = void(__fastcall*)(client_instance*, __int64, __int64, __int64);

        static void install() {
            const auto target = signature_result<client_instance_update>::value;
            const auto callback = reinterpret_cast<LPVOID>(&update_hook::callback);
            const auto original = reinterpret_cast<LPVOID*>(&m_original);

            memory::hook_generic(target, callback, original);
        }

        static void callback(client_instance* instance, const __int64 a2, const __int64 a3, const __int64 a4) {
            tweaks::get().get_game_data().set_client_instance(instance);
            m_original(instance, a2, a3, a4);
        }

        static inline original_t m_original = nullptr;
    };
}
