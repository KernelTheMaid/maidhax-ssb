// ---------------------------------------------------------------------------
// Time Scale — test feature for com.SimpleSandbox2.
// Calls UnityEngine.Time.set_timeScale by RVA (exports are renamed).
// ---------------------------------------------------------------------------
#include "modules/misc/timescale.hpp"
#include "core/module_registry.hpp"
#include "game/offsets.hpp"
#include "Includes/utils.h"
#include "Includes/log.h"

#include <imgui.h>

std::string_view TimeScale::name() const noexcept { return "Time Scale"; }
std::string_view TimeScale::category() const noexcept { return "Misc"; }
int TimeScale::page() const noexcept { return 1; }

void TimeScale::onTick() {
    auto set_timeScale = reinterpret_cast<void (*)(float)>(
        getAbsoluteAddress("libil2cpp.so", offsets::Time_set_timeScale));
    if (!set_timeScale || !isEnabled()) return;
    if (scale_ == applied_) return;
    set_timeScale(scale_);
    applied_ = scale_;
    LOGI("timescale: %.2f", scale_);
}

void TimeScale::onDisable() {
    auto set_timeScale = reinterpret_cast<void (*)(float)>(
        getAbsoluteAddress("libil2cpp.so", offsets::Time_set_timeScale));
    if (set_timeScale && applied_ != 1.0f) {
        set_timeScale(1.0f);
        applied_ = 1.0f;
        scale_ = 1.0f;
    }
}

void TimeScale::onRender() {
    ImGui::SliderFloat("timeScale", &scale_, 0.0f, 5.0f, "%.2f");
    if (ImGui::Button("Reset to 1.0")) scale_ = 1.0f;
}

REGISTER_MODULE(TimeScale)
