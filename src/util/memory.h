#pragma once

#include <MinHook.h>

namespace potlounge::memory {
    template <typename t_return, typename... t_args>
    t_return call_fastcall(void* func, t_args... args) {
        using func_t = t_return(__fastcall*)(t_args...);
        auto fn = reinterpret_cast<func_t>(func);
        return fn(args...);
    }

    template <int index, typename t_return, typename... t_args>
    t_return call_virtual(void* this_, t_args... args) {
        using func_t = t_return(__thiscall*)(void*, t_args...);
        auto vtable = *static_cast<func_t**>(this_);
        return vtable[index](this_, args...);
    }

    void nop_bytes(void* address, size_t size);
    LPVOID hook_generic(LPVOID target, LPVOID callback, LPVOID* original);
}
