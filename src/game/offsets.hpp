#pragma once
// ---------------------------------------------------------------------------
// RVAs (offsets from libil2cpp.so base) for com.SimpleSandbox2,
// extracted with frida-il2cpp-bridge from the current protected build.
// Exports are renamed to tokens, so everything resolves by offset.
// ---------------------------------------------------------------------------
#include <Includes/utils.h>

namespace offsets {

// ObscuredCheatingDetector
constexpr DWORD OCD_AddToSceneOrGetExisting = 0x1e950a0;
constexpr DWORD OCD_StartDetection          = 0x1e950e0;
constexpr DWORD OCD_StartDetectionCb        = 0x1e95394;
constexpr DWORD OCD_StartDetectionInternal  = 0x1e95214;
constexpr DWORD OCD_StartDetectionAuto      = 0x1e95704;
constexpr DWORD OCD_StopDetection           = 0x1e953e8;
constexpr DWORD OCD_GetExistsAndIsRunning   = 0x1e955d4;

// InjectionDetector
constexpr DWORD INJ_AddToSceneOrGetExisting = 0x1e94cb0;
constexpr DWORD INJ_StartDetection          = 0x1e94d20;
constexpr DWORD INJ_StartDetectionCb        = 0x1e94d88;
constexpr DWORD INJ_StopDetection           = 0x1e94df0;
constexpr DWORD INJ_StartDetectionAuto      = 0x1e94ec0;

// SpeedHackDetector
constexpr DWORD SPD_AddToSceneOrGetExisting = 0x1e9574c;
constexpr DWORD SPD_StartDetection          = 0x1e9578c;
constexpr DWORD SPD_StartDetectionCb        = 0x1e95aa0;
constexpr DWORD SPD_StartDetectionCb2       = 0x1e95af8;
constexpr DWORD SPD_StartDetectionCb3       = 0x1e95b60;
constexpr DWORD SPD_StartDetectionCb4       = 0x1e95bd8;
constexpr DWORD SPD_StartDetectionInternal  = 0x1e95988;
constexpr DWORD SPD_StartDetectionAuto      = 0x1e9606c;
constexpr DWORD SPD_StopDetection           = 0x1e95c54;

// TimeCheatingDetector
constexpr DWORD TCD_AddToSceneOrGetExisting = 0x1e96544;
constexpr DWORD TCD_StartDetection          = 0x1e96584;
constexpr DWORD TCD_StartDetectionInterval  = 0x1e96890;
constexpr DWORD TCD_StartDetectionInternal  = 0x1e9675c;
constexpr DWORD TCD_StartDetectionAuto      = 0x1e97ca0;
constexpr DWORD TCD_StopDetection           = 0x1e968f4;
constexpr DWORD TCD_StartDetectionWrapper1  = 0x1e981fc;
constexpr DWORD TCD_StartDetectionWrapper2  = 0x1e98200;
constexpr DWORD TCD_StartDetectionWrapper3  = 0x1e98204;

// WallHackDetector
constexpr DWORD WHD_AddToSceneOrGetExisting = 0x1e9b910;
constexpr DWORD WHD_StartDetection          = 0x1e9b950;
constexpr DWORD WHD_StartDetectionCb        = 0x1e9bcf4;
constexpr DWORD WHD_StartDetectionCb2       = 0x1e9bd50;
constexpr DWORD WHD_StartDetectionCb3       = 0x1e9bdd0;
constexpr DWORD WHD_StartDetectionInternal  = 0x1e9bb24;
constexpr DWORD WHD_StartDetectionAuto      = 0x1e9c580;
constexpr DWORD WHD_StopDetection           = 0x1e9be5c;
constexpr DWORD WHD_Detect                  = 0x1e9c3a4;

// UnityEngine.Time
constexpr DWORD Time_get_deltaTime            = 0x4449eec;
constexpr DWORD Time_set_timeScale            = 0x444a03c;

} // namespace offsets
