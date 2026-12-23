# Increment 2 — Latest Arch Run Failure Analysis

## Evidence source

Repository: `heloxa/game-engine-developement`  
Default branch inspected: `main`  
Base commit: `5a756dfd73b3e95c56f7e485ebbaa614235782d7`  
Latest run found in that commit: `artifacts/m2/archlinux/20261223T032605Z-14899/`

The raw evidence remains in the authoritative remote repository at that path. This package contains an exact path/blob inventory and an evidence-based analysis; it does not fabricate copies of remote hardware logs.

## Latest run summary

Arch Linux x86-64; GCC/G++ 16.2.1; Clang/Clang++ 23.1.7; CMake 4.5.2; Ninja 1.13.2; SDL3 3.4.22; Vulkan loader/headers 1.4.370; Intel UHD Graphics (TGL GT2), `8086:9a78`, UUID `8680789a010000000002000000000000`; Intel Mesa Vulkan 26.3.1; Wayland.

The report contains 67 operations: **62 PASS, 1 FAIL, 4 SKIPPED, 0 BLOCKED, 0 PENDING**; overall script exit 1.

## Failure F1 — interactive M1 triangle regression timeout

| Field | Finding |
|---|---|
| Identifier | `m1-direct-triangle` |
| Run | `20261223T032605Z-14899` |
| Command | `timeout 600s <run>/build/gcc-debug/mengine_triangle --gpu integrated` |
| Exit code | 124 |
| Evidence | `artifacts/m2/archlinux/20261223T032605Z-14899/m1-direct-triangle-interactive.log` |
| Observed output | Intel UHD Graphics TGL GT2 selected; graphics/present queue family 0; initial swapchain created; swapchain generations 2–9 recreated successfully; EngineHost shutdown log emitted; outer timeout expired before child exit. |
| Root cause | The verifier used the normal interactive triangle and waited for a manual window close during unattended verification. Evidence shows startup, selection, swapchain recreation and a shutdown log; it does not show an initialization or swapchain failure, nor does it isolate why the process remained alive after the shutdown log. |
| Classification | Runtime orchestration / interactive test harness |
| Correction | Add opt-in `--auto-close-ms 100..600000`; after a bounded interval a stop-token-aware helper queues a normal SDL quit event. Preserve the normal interactive default. Verifier uses 5000 ms and a 30-second outer timeout. |
| Regression | On Arch, set `MENGINE_RUN_M1_TRIANGLE=1`; require log evidence of queued SDL quit, EngineHost shutdown and normal child exit 0. Timeout remains FAIL. |
| Status | SOURCE CORRECTION PUBLISHED; ARCH RE-VERIFICATION PENDING |

## Four skipped tests — Wayland window-manager capability

Each compiler/configuration CTest XML contains 14 tests: 13 passed and one `mengine.graphics-window-manager` skipped with return code 77.

| Configuration | Evidence | Observed status |
|---|---|---|
| GCC Debug | `gcc-debug-ctest.xml`, `gcc-debug-ctest.log` | Resize/drawable change passed; swapchain generation 1→2; minimize `CAPABILITY_LIMITED`; restore `PENDING`; validation warnings/errors 0. |
| GCC Release | `gcc-release-ctest.xml`, `gcc-release-ctest.log` | Same compositor limitation; resize/recreation passed. |
| Clang Debug | `clang-debug-ctest.xml`, `clang-debug-ctest.log` | Same compositor limitation; resize/recreation passed. |
| Clang Release | `clang-release-ctest.xml`, `clang-release-ctest.log` | Same compositor limitation; resize/recreation passed. |

Wayland did not expose a minimized flag or zero drawable within the test timeout. Restore was not attempted because minimize was not observed. These skips are compositor-dependent and not Vulkan renderer failures.

## Verified successful operations

- GCC Debug/Release and Clang Debug/Release graphics configurations built.
- Static/shared SDK variants built; four clean-prefix installs and eight independent downstream consumers passed.
- Headless GPU report discovered and selected the Intel physical device, created a Vulkan 1.1 logical device, and passed JSON schema validation without claiming presentation support.
- SDL-backed GPU report created the SDL Vulkan surface, queried presentation support/surface capabilities, and performed a real swapchain create/query/destroy smoke. It reported 320×240, four images, `BGRA8_SRGB`, `SRGB_NONLINEAR`, FIFO.
- Both GPU-report modes recorded zero validation warnings/errors.
- Each CTest invocation returned 0 with 13 passed and one explicitly skipped window-manager test.

## Corrections published on feature branch

Branch: `agent/m2-increment-02-fixes`  
Verified branch head: `cae6dcbb9b4c65089eebfc41e1f249707c833ec1` (13 commits ahead, 0 behind `main` at verification time; see `REMOTE_REPOSITORY_AUDIT.md`).

- `examples/triangle/main.cpp`: opt-in `--auto-close-ms`; default interactive behavior unchanged.
- `CMakeLists.txt`: SDL3 linked privately to the triangle executable for its test-only event queue use.
- `scripts/archlinux_m2_increment02_verify.sh`: requested M1 regression runs for five seconds with a 30-second outer timeout; PASS requires normal exit 0.
- Documentation and evidence inventory updated to the latest Arch run.

The bounded-close changes have not yet been graphics-compiled or run on the Arch target. **Increment 2 remains NOT COMPLETE.** Increment 3 has not started.
