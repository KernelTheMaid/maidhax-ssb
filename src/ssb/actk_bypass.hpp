#pragma once
#include <cstdint>

namespace ssb {

// base of libil2cpp.so, 0 until found by the early thread
uintptr_t il2cppBase();

// spawns a thread that waits for libil2cpp.so and installs
// the ACTk bypass as early as possible (before detectors start).
// called from HAX_MAIN in mod_main.cpp, both backends.
void startEarlyBypass();

} // namespace ssb
