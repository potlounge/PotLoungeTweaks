#pragma once

#include "sdk/client_instance.h"

namespace potlounge {
    struct game_data {
        void set_client_instance(client_instance* instance) {
            client_instance = instance;
        }

        [[nodiscard]] client_instance* get_client_instance() const {
            return client_instance;
        }

    private:
        client_instance* client_instance{ nullptr };
    };
}
