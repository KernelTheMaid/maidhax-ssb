#pragma once
// ---------------------------------------------------------------------------
// RVAs (offsets from libil2cpp.so base) for com.SimpleSandbox2,
// extracted with frida-il2cpp-bridge from the current protected build
// (see maidhax-ssb docs / dump). All ACTk detectors + test feature.
// ---------------------------------------------------------------------------
#include <cstdint>

namespace ssb::off {

// ObscuredCheatingDetector
constexpr uintptr_t OCD_AddToSceneOrGetExisting = 0x1e950a0;
constexpr uintptr_t OCD_StartDetection          = 0x1e950e0;
constexpr uintptr_t OCD_StartDetectionCb        = 0x1e95394;
constexpr uintptr_t OCD_StartDetectionInternal  = 0x1e95214;
constexpr uintptr_t OCD_StartDetectionAuto      = 0x1e95704;
constexpr uintptr_t OCD_StopDetection           = 0x1e953e8;
constexpr uintptr_t OCD_GetExistsAndIsRunning   = 0x1e955d4;

// InjectionDetector
constexpr uintptr_t INJ_AddToSceneOrGetExisting = 0x1e94cb0;
constexpr uintptr_t INJ_StartDetection          = 0x1e94d20;
constexpr uintptr_t INJ_StartDetectionCb        = 0x1e94d88;
constexpr uintptr_t INJ_StopDetection           = 0x1e94df0;
constexpr uintptr_t INJ_StartDetectionAuto      = 0x1e94ec0;

// SpeedHackDetector
constexpr uintptr_t SPD_AddToSceneOrGetExisting = 0x1e9574c;
constexpr uintptr_t SPD_StartDetection          = 0x1e9578c;
constexpr uintptr_t SPD_StartDetectionCb        = 0x1e95aa0;
constexpr uintptr_t SPD_StartDetectionCb2       = 0x1e95af8;
constexpr uintptr_t SPD_StartDetectionCb3       = 0x1e95b60;
constexpr uintptr_t SPD_StartDetectionCb4       = 0x1e95bd8;
constexpr uintptr_t SPD_StartDetectionInternal  = 0x1e95988;
constexpr uintptr_t SPD_StartDetectionAuto      = 0x1e9606c;
constexpr uintptr_t SPD_StopDetection           = 0x1e95c54;

// TimeCheatingDetector
constexpr uintptr_t TCD_AddToSceneOrGetExisting = 0x1e96544;
constexpr uintptr_t TCD_StartDetection          = 0x1e96584;
constexpr uintptr_t TCD_StartDetectionInterval  = 0x1e96890;
constexpr uintptr_t TCD_StartDetectionInternal  = 0x1e9675c;
constexpr uintptr_t TCD_StartDetectionAuto      = 0x1e97ca0;
constexpr uintptr_t TCD_StopDetection           = 0x1e968f4;
constexpr uintptr_t TCD_StartDetectionWrapper1  = 0x1e981fc;
constexpr uintptr_t TCD_StartDetectionWrapper2  = 0x1e98200;
constexpr uintptr_t TCD_StartDetectionWrapper3  = 0x1e98204;

// WallHackDetector
constexpr uintptr_t WHD_AddToSceneOrGetExisting = 0x1e9b910;
constexpr uintptr_t WHD_StartDetection          = 0x1e9b950;
constexpr uintptr_t WHD_StartDetectionCb        = 0x1e9bcf4;
constexpr uintptr_t WHD_StartDetectionCb2       = 0x1e9bd50;
constexpr uintptr_t WHD_StartDetectionCb3       = 0x1e9bdd0;
constexpr uintptr_t WHD_StartDetectionInternal  = 0x1e9bb24;
constexpr uintptr_t WHD_StartDetectionAuto      = 0x1e9c580;
constexpr uintptr_t WHD_StopDetection           = 0x1e9be5c;
constexpr uintptr_t WHD_Detect                  = 0x1e9c3a4;

// UnityEngine.Time (test feature)
constexpr uintptr_t Time_set_timeScale          = 0x444a03c;

} // namespace ssb::off
