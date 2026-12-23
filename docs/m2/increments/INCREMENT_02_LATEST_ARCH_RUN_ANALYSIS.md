# Increment 2 — Latest Arch Run Failure Analysis

## Evidence source

Repository: `heloxa/game-engine-developement`  
Base branch: `main`  
Base commit: `5a756dfd73b3e95c56f7e485ebbaa614235782d7`  
Latest run in that commit: `artifacts/m2/archlinux/20261223T032605Z-14899/`

## Run summary

Arch Linux x86-64; GCC 16.2.1; Clang 23.1.7; CMake 4.5.2; Ninja 1.13.2; SDL3 3.4.22; Vulkan loader/headers 1.4.370; Intel UHD Graphics TGL GT2 `8086:9a78`; Intel Mesa Vulkan driver 26.3.1; Wayland.

The report has 67 operations: 62 PASS, 1 FAIL, 4 SKIPPED, 0 BLOCKED and 0 PENDING; overall exit code 1.

## Failure F1 — interactive M1 triangle regression timeout

| Field | Evidence |
|---|---|
| Identifier | `m1-direct-triangle` |
| Run | `20261223T032605Z-14899` |
| Command | `timeout 600s <run>/build/gcc-debug/mengine_triangle --gpu integrated` |
| Exit code | 124 |
| Log | `artifacts/m2/archlinux/20261223T032605Z-14899/m1-direct-triangle-interactive.log` |
| Output | Intel UHD Graphics TGL GT2 selected; graphics and presentation queue family 0; initial swapchain created; generations 2–9 recreated successfully; EngineHost shutdown log emitted; outer timeout still expired. |
| Root cause | The verifier launched the normal interactive triangle and waited for a manual close. The process did not exit before the 600-second timeout. The log does not show an initialization/device/swapchain failure. It does not establish the exact post-shutdown process wait point. |
| Classification | Runtime orchestration / interactive test harness |
| Correction | Add opt-in `--auto-close-ms 100..600000` to queue a normal SDL quit event after a bounded run. Keep default application behavior interactive. The verifier uses 5000 ms plus a 30-second outer timeout. |
| Regression | New Arch run with `MENGINE_RUN_M1_TRIANGLE=1`; require queued SDL quit, EngineHost shutdown and normal child exit 0. |
| Status | SOURCE CORRECTION PUBLISHED; ARCH RE-VERIFICATION PENDING |

## Four skipped window-manager tests

Each compiler/configuration's CTest XML contains 14 test cases: 13 passed and `mengine.graphics-window-manager` skipped with CTest return code 77.

| Configuration | Evidence | Observed state |
|---|---|---|
| GCC Debug | `gcc-debug-ctest.xml`, `gcc-debug-ctest.log` | Resize and drawable change passed; swapchain generation 1→2; minimize CAPABILITY_LIMITED; restore PENDING; validation 0 warnings/errors. |
| GCC Release | `gcc-release-ctest.xml`, `gcc-release-ctest.log` | Same Wayland minimize limitation; resize/recreation passed. |
| Clang Debug | `clang-debug-ctest.xml`, `clang-debug-ctest.log` | Same Wayland minimize limitation; resize/recreation passed. |
| Clang Release | `clang-release-ctest.xml`, `clang-release-ctest.log` | Same Wayland minimize limitation; resize/recreation passed. |

The compositor did not expose a minimized flag or zero drawable during the bounded wait. Restore was not exercised because minimize was not observed. These are compositor-dependent limits, not Vulkan swapchain failures.

## Other operations that passed

- Four graphics configurations (GCC Debug/Release, Clang Debug/Release).
- Static/shared SDK targets, four clean-prefix installs and eight independent consumers.
- Headless GPU report: Intel physical-device discovery, integrated preference, logical-device creation, JSON schema validation; correctly no presentation claim.
- SDL-backed report: SDL Vulkan surface, presentation support/surface query, real swapchain create/query/destroy. Reported extent 320×240, four images, BGRA8_SRGB, SRGB_NONLINEAR, FIFO.
- Headless and surface GPU reports each logged zero validation warnings/errors.
- All four CTest invocations returned 0, while each JUnit report retained the one skipped test.

## Source changes in feature branch

1. `examples/triangle/main.cpp`: opt-in bounded auto-close using a stop-token-aware `std::jthread` timer and `SDL_PushEvent(SDL_EVENT_QUIT)`. Normal interactive mode is unchanged.
2. `CMakeLists.txt`: SDL3 linked privately to the triangle example for this example-only event dependency.
3. `scripts/archlinux_m2_increment02_verify.sh`: requested M1 regression runs for 5 seconds with a 30-second safety timeout; PASS requires exit 0.
4. README, feature status and M2 implementation status updated.

This correction has not yet been graphics-compiled or executed on Arch. Increment 2 remains NOT COMPLETE. Increment 3 has not started.
