#pragma once
#include "core/module.hpp"

class TimeScale : public Module {
public:
    std::string_view name() const noexcept override;
    std::string_view category() const noexcept override;
    int page() const noexcept override;

    void onTick() override;
    void onRender() override;
    void onDisable() override;

private:
    float scale_ = 1.0f;
    float applied_ = -1.0f;
};
