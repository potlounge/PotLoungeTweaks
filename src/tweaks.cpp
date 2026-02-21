#include "tweaks.h"

#include "hook/hook_manager.h"
#include "memory/result.h"
#include "memory/scanner.h"
#include "memory/signature.h"
#include "util/memory.h"

namespace potlounge {
    void install_delay_fix() {
        const auto target = signature_result<item_delay_fix>::value;
        if (!target) {
            return;
        }

        memory::nop_bytes(target, 2);
    }

    void tweaks::init() {
        scanner::scan_all();
        hooks::init();
        install_delay_fix();

        set_running(true);
    }

    void tweaks::shutdown() {
        hooks::shutdown();

        set_running(false);
    }

    game_data& tweaks::get_game_data() {
        return m_game_data;
    }

    bool tweaks::running() const {
        return m_running;
    }

    void tweaks::set_running(const bool running) {
        m_running = running;
    }
}
