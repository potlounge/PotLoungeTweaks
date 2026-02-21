#include "hook_manager.h"

#include <MinHook.h>

namespace potlounge::hooks {
    void init() {
        MH_Initialize();

        std::apply([](auto... hooks) {
            (std::decay_t<decltype(hooks)>::install(), ...);
        }, hook_list{});
    }

    void shutdown() {
        MH_DisableHook(MH_ALL_HOOKS);
        MH_Uninitialize();
    }
}
