#pragma once

#include <tuple>

#include "hooks/update_hook.h"
#include "hooks/receive_hook.h"

namespace potlounge::hooks {
    using hook_list = std::tuple<
        receive_hook, update_hook
    >;

    void init();
    void shutdown();
}
