#include "tweaks.h"

#include <thread>
#include <windows.h>

DWORD WINAPI entry_thread([[maybe_unused]] LPVOID lpParameter) {
    auto& app = potlounge::tweaks::get();
    app.init();

    MessageBoxA(nullptr, "Successfully Injected!", "potlounge.club", MB_OK | MB_ICONINFORMATION);

    while (app.running()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    FreeLibraryAndExitThread(static_cast<HMODULE>(lpParameter), 0);
}

BOOL APIENTRY DllMain(const HMODULE hModule, const DWORD ul_reason_for_call, LPVOID) {
    if(ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, entry_thread, hModule, 0, nullptr);
    }

    return true;
}


