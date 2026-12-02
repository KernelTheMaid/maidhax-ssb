#include "modules/ssb/timescale.hpp"
#include "core/module_registry.hpp"
#include "ssb/actk_bypass.hpp"
#include "ssb/game_offsets.hpp"
#include "Includes/log.h"

#include <imgui.h>

std::string_view TimeScale::name() const noexcept { return "Time Scale"; }
std::string_view TimeScale::category() const noexcept { return "Misc"; }
int TimeScale::page() const noexcept { return 1; }

void TimeScale::onTick() {
    const uintptr_t base = ssb::il2cppBase();
    if (!base || !isEnabled()) return;
    if (scale_ == applied_) return;
    // UnityEngine.Time.set_timeScale(float) — native setter, safe from any thread
    reinterpret_cast<void (*)(float)>(base + ssb::off::Time_set_timeScale)(scale_);
    applied_ = scale_;
    LOGI("ssb: timeScale = %.2f", scale_);
}

void TimeScale::onDisable() {
    const uintptr_t base = ssb::il2cppBase();
    if (base && applied_ != 1.0f) {
        reinterpret_cast<void (*)(float)>(base + ssb::off::Time_set_timeScale)(1.0f);
        applied_ = 1.0f;
        scale_ = 1.0f;
    }
}

void TimeScale::onRender() {
    ImGui::SliderFloat("timeScale", &scale_, 0.0f, 5.0f, "%.2f");
    if (ImGui::Button("Reset to 1.0")) scale_ = 1.0f;
}

REGISTER_MODULE(TimeScale)
