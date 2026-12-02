// ---------------------------------------------------------------------------
// ACTk bypass for com.SimpleSandbox2.
// Exports of libil2cpp.so are renamed (tokens), so everything is done
// by RVA from the module base (see ssb/game_offsets.hpp).
// Replaces all detector entry points with stubs while the game is loading,
// before CodeStage detectors manage to call StartDetection.
// ---------------------------------------------------------------------------
#include "ssb/actk_bypass.hpp"
#include "ssb/game_offsets.hpp"
#include "libs/dobbyshit.h"
#include "Includes/log.h"

#include <pthread.h>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <unistd.h>

namespace ssb {

static std::atomic<uintptr_t> g_base{0};

uintptr_t il2cppBase() { return g_base.load(std::memory_order_acquire); }

static void* stub_ptr(void*, void*, void*, void*, void*) { return nullptr; }
static void  stub_void(void*, void*, void*, void*, void*) {}
static bool  stub_false1(void*) { return false; }
static bool  stub_false0() { return false; }

static uintptr_t findLibBase(const char* name) {
    FILE* fp = fopen("/proc/self/maps", "r");
    if (!fp) return 0;
    char line[512];
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, name)) {
            uintptr_t start = strtoull(line, nullptr, 16);
            fclose(fp);
            return start;
        }
    }
    fclose(fp);
    return 0;
}

static bool hook(uintptr_t rva, void* stub) {
    void* dummy = nullptr;
    uintptr_t addr = il2cppBase() + rva;
    int rc = DobbyHook((void*)addr, stub, &dummy);
    if (rc != 0) LOGE("ssb: DobbyHook 0x%lx failed rc=%d", (unsigned long)rva, rc);
    return rc == 0;
}

static void installBypass() {
    LOGI("ssb: libil2cpp.so base 0x%lx, installing ACTk bypass", (unsigned long)il2cppBase());

    struct Entry { uintptr_t rva; void* stub; };
    const Entry ptrHooks[] = {
        {off::OCD_AddToSceneOrGetExisting, (void*)stub_ptr},
        {off::OCD_StartDetection,          (void*)stub_ptr},
        {off::OCD_StartDetectionCb,        (void*)stub_ptr},
        {off::OCD_StartDetectionInternal,  (void*)stub_ptr},
        {off::SPD_AddToSceneOrGetExisting, (void*)stub_ptr},
        {off::SPD_StartDetection,          (void*)stub_ptr},
        {off::SPD_StartDetectionCb,        (void*)stub_ptr},
        {off::SPD_StartDetectionCb2,       (void*)stub_ptr},
        {off::SPD_StartDetectionCb3,       (void*)stub_ptr},
        {off::SPD_StartDetectionCb4,       (void*)stub_ptr},
        {off::SPD_StartDetectionInternal,  (void*)stub_ptr},
        {off::TCD_AddToSceneOrGetExisting, (void*)stub_ptr},
        {off::TCD_StartDetection,          (void*)stub_ptr},
        {off::TCD_StartDetectionInterval,  (void*)stub_ptr},
        {off::TCD_StartDetectionInternal,  (void*)stub_ptr},
        {off::TCD_StartDetectionWrapper1,  (void*)stub_ptr},
        {off::TCD_StartDetectionWrapper2,  (void*)stub_ptr},
        {off::TCD_StartDetectionWrapper3,  (void*)stub_ptr},
        {off::WHD_AddToSceneOrGetExisting, (void*)stub_ptr},
        {off::WHD_StartDetection,          (void*)stub_ptr},
        {off::WHD_StartDetectionCb,        (void*)stub_ptr},
        {off::WHD_StartDetectionCb2,       (void*)stub_ptr},
        {off::WHD_StartDetectionCb3,       (void*)stub_ptr},
        {off::WHD_StartDetectionInternal,  (void*)stub_ptr},
    };
    const uintptr_t voidHooks[] = {
        off::OCD_StartDetectionAuto,
        off::INJ_AddToSceneOrGetExisting,
        off::INJ_StartDetection,
        off::INJ_StartDetectionCb,
        off::INJ_StartDetectionAuto,
        off::SPD_StartDetectionAuto,
        off::TCD_StartDetectionAuto,
        off::WHD_StartDetectionAuto,
    };

    int ok = 0, total = 0;
    for (const auto& e : ptrHooks) { ++total; ok += hook(e.rva, e.stub) ? 1 : 0; }
    for (uintptr_t rva : voidHooks) { ++total; ok += hook(rva, (void*)stub_void) ? 1 : 0; }
    ++total; ok += hook(off::OCD_GetExistsAndIsRunning, (void*)stub_false0) ? 1 : 0;
    ++total; ok += hook(off::WHD_Detect, (void*)stub_false1) ? 1 : 0;

    LOGI("ssb: ACTk bypass installed %d/%d hooks", ok, total);
}

static void* earlyThread(void*) {
    for (int i = 0; i < 1200; ++i) { // up to 60 s
        uintptr_t b = findLibBase("/libil2cpp.so");
        if (b) {
            g_base.store(b, std::memory_order_release);
            installBypass();
            return nullptr;
        }
        usleep(50000);
    }
    LOGE("ssb: libil2cpp.so not found in 60s, ACTk bypass skipped");
    return nullptr;
}

void startEarlyBypass() {
    static pthread_t tid;
    if (pthread_create(&tid, nullptr, earlyThread, nullptr) != 0)
        LOGE("ssb: failed to start early bypass thread");
}

} // namespace ssb
