#include "memory.h"

namespace potlounge {
    void memory::nop_bytes(void* address, const size_t size) {
        DWORD old_protect;
        VirtualProtect(address, size, PAGE_EXECUTE_READWRITE, &old_protect);
        memset(address, 0x90, size);
        VirtualProtect(address, size, old_protect, &old_protect);
    }

    LPVOID memory::hook_generic(LPVOID target, LPVOID callback, LPVOID* original) {
        if (const auto status = MH_CreateHook(target, callback, original); status != MH_OK) {
            return nullptr;
        }

        MH_EnableHook(target);
        return target;
    }
}
