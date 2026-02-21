#pragma once

#include "memory/game_data.h"

namespace potlounge {
    class tweaks {
    public:
        ~tweaks() = default;

        static tweaks& get() {
            static tweaks instance;
            return instance;
        }

        void init();
        void shutdown();

        [[nodiscard]] game_data& get_game_data();
        [[nodiscard]] bool running() const;

        void set_running(bool running);

    private:
        tweaks() = default;

        game_data m_game_data{};
        bool m_running{ false };
    };
}
