// ---------------------------------------------------------------------------
// Frame tick: hooks UnityEngine.Time.get_deltaTime — the game calls it every
// frame on UnityMain. ModuleRegistry::tickAll() runs from there, so onTick()
// executes on the game thread with a proper TID (il2cpp calls are safe).
// ---------------------------------------------------------------------------
#include "core/hooks/hook.hpp"
#include "core/hooks/hook_registry.hpp"
#include "core/module_registry.hpp"
#include "game/offsets.hpp"
#include "Includes/utils.h"
#include "libs/dobbyshit.h"
#include "Includes/log.h"

#include <atomic>
#include <ctime>

namespace {

float (*g_orig_getDeltaTime)() = nullptr;
void* g_target = nullptr;

std::atomic<uint64_t> g_lastTickNs{0};

float hook_getDeltaTime() {
    float r = g_orig_getDeltaTime();
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    const uint64_t now = (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
    uint64_t last = g_lastTickNs.load(std::memory_order_relaxed);
    if (last == 0 || now - last > 8000000ull) { // не чаще ~120 раз/с
        g_lastTickNs.store(now, std::memory_order_relaxed);
        ModuleRegistry::get().tickAll();
    }
    return r;
}

class FrameTickHook : public Hook {
public:
    std::string_view name() const noexcept override { return "Frame tick"; }
    int priority() const noexcept override { return 2; }

    bool isReady() const noexcept override {
        return getAbsoluteAddress("libil2cpp.so", 0) != 0;
    }

protected:
    bool doInstall() override {
        g_target = (void*)getAbsoluteAddress("libil2cpp.so", offsets::Time_get_deltaTime);
        if (!g_target) return false;
        return DobbyHook(g_target, (void*)hook_getDeltaTime, (void**)&g_orig_getDeltaTime) == 0;
    }

    void doUninstall() override {
        if (g_target) DobbyDestroy(g_target);
        g_target = nullptr;
    }
};
REGISTER_HOOK(FrameTickHook)

}
