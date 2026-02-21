#include "client_instance.h"

#include "util/memory.h"

namespace potlounge {
    actor* client_instance::get_local_player() {
        static constexpr auto offset = 27;
        return memory::call_virtual<offset, actor*>(this);
    }
}