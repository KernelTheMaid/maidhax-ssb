// ---------------------------------------------------------------------------
// ACTk bypass (com.SimpleSandbox2). libil2cpp.so exports are renamed,
// so all detector entry points are hooked by RVA (game/offsets.hpp).
// Installed as early as the hook system allows (hacksThread + isReady),
// before CodeStage detectors manage to call StartDetection.
// ---------------------------------------------------------------------------
#include "core/hooks/hook.hpp"
#include "core/hooks/hook_registry.hpp"
#include "game/offsets.hpp"
#include "Includes/utils.h"
#include "libs/dobbyshit.h"
#include "Includes/log.h"

#include <vector>

namespace {

void* stub_ptr(void*, void*, void*, void*, void*) { return nullptr; }
void  stub_void(void*, void*, void*, void*, void*) {}
bool  stub_false1(void*) { return false; }
bool  stub_false0() { return false; }

struct Entry {
    DWORD rva;
    void* stub;
};

const Entry kEntries[] = {
    // ObscuredCheatingDetector
    {offsets::OCD_AddToSceneOrGetExisting, (void*)stub_ptr},
    {offsets::OCD_StartDetection,          (void*)stub_ptr},
    {offsets::OCD_StartDetectionCb,        (void*)stub_ptr},
    {offsets::OCD_StartDetectionInternal,  (void*)stub_ptr},
    {offsets::OCD_StartDetectionAuto,      (void*)stub_void},
    {offsets::OCD_GetExistsAndIsRunning,   (void*)stub_false0},
    // InjectionDetector
    {offsets::INJ_AddToSceneOrGetExisting, (void*)stub_void},
    {offsets::INJ_StartDetection,          (void*)stub_void},
    {offsets::INJ_StartDetectionCb,        (void*)stub_void},
    {offsets::INJ_StartDetectionAuto,      (void*)stub_void},
    // SpeedHackDetector
    {offsets::SPD_AddToSceneOrGetExisting, (void*)stub_ptr},
    {offsets::SPD_StartDetection,          (void*)stub_ptr},
    {offsets::SPD_StartDetectionCb,        (void*)stub_ptr},
    {offsets::SPD_StartDetectionCb2,       (void*)stub_ptr},
    {offsets::SPD_StartDetectionCb3,       (void*)stub_ptr},
    {offsets::SPD_StartDetectionCb4,       (void*)stub_ptr},
    {offsets::SPD_StartDetectionInternal,  (void*)stub_ptr},
    {offsets::SPD_StartDetectionAuto,      (void*)stub_void},
    // TimeCheatingDetector
    {offsets::TCD_AddToSceneOrGetExisting, (void*)stub_ptr},
    {offsets::TCD_StartDetection,          (void*)stub_ptr},
    {offsets::TCD_StartDetectionInterval,  (void*)stub_ptr},
    {offsets::TCD_StartDetectionInternal,  (void*)stub_ptr},
    {offsets::TCD_StartDetectionAuto,      (void*)stub_void},
    {offsets::TCD_StartDetectionWrapper1,  (void*)stub_ptr},
    {offsets::TCD_StartDetectionWrapper2,  (void*)stub_ptr},
    {offsets::TCD_StartDetectionWrapper3,  (void*)stub_ptr},
    // WallHackDetector
    {offsets::WHD_AddToSceneOrGetExisting, (void*)stub_ptr},
    {offsets::WHD_StartDetection,          (void*)stub_ptr},
    {offsets::WHD_StartDetectionCb,        (void*)stub_ptr},
    {offsets::WHD_StartDetectionCb2,       (void*)stub_ptr},
    {offsets::WHD_StartDetectionCb3,       (void*)stub_ptr},
    {offsets::WHD_StartDetectionInternal,  (void*)stub_ptr},
    {offsets::WHD_StartDetectionAuto,      (void*)stub_void},
    {offsets::WHD_Detect,                  (void*)stub_false1},
};

class ActkBypassHook : public Hook {
public:
    std::string_view name() const noexcept override { return "ACTk bypass"; }
    int priority() const noexcept override { return 1; }

    bool isReady() const noexcept override {
        return getAbsoluteAddress("libil2cpp.so", 0) != 0;
    }

protected:
    bool doInstall() override {
        bool all = true;
        for (const auto& e : kEntries) {
            void* target = (void*)getAbsoluteAddress("libil2cpp.so", e.rva);
            if (!target) { all = false; continue; }
            void* orig = nullptr;
            if (DobbyHook(target, e.stub, &orig) != 0) {
                LOGE("actk: DobbyHook 0x%lx failed", (unsigned long)e.rva);
                all = false;
                continue;
            }
            g_targets.push_back(target);
        }
        if (all)
            LOGI("actk: %zu/%zu detector hooks installed", g_targets.size(), sizeof(kEntries) / sizeof(kEntries[0]));
        return all;
    }

    void doUninstall() override {
        for (void* t : g_targets) DobbyDestroy(t);
        g_targets.clear();
    }

private:
    std::vector<void*> g_targets;
};
REGISTER_HOOK(ActkBypassHook)

}
