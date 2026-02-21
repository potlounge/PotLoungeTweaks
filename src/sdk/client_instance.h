#pragma once
#include "actor/actor.h"

namespace potlounge {
    struct client_instance {
        actor* get_local_player();
    };
}
