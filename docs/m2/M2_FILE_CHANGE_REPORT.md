# M2 File Change Report — Increment 2 Arch Regression Follow-up

## Remote base and publication

- Repository: `heloxa/game-engine-developement`
- Base branch: `main`
- Base commit inspected: `5a756dfd73b3e95c56f7e485ebbaa614235782d7`
- Published feature branch: `agent/m2-increment-02-fixes`
- Verified feature branch head: `a1f1357340674ef7d9f00a590203416357a4e62b`
- Branch is 15 commits ahead, 0 behind main and is not merged.

## Source changes

| Path | Change | Purpose |
|---|---|---|
| `examples/triangle/main.cpp` | Modified | Add opt-in `--auto-close-ms 100..600000`; use stop-token-aware `std::jthread` to queue `SDL_EVENT_QUIT`. Normal interactive behavior remains default. |
| `CMakeLists.txt` | Modified | Link `SDL3::SDL3` privately to `mengine_triangle` because the example uses the SDL event queue for the test-only close request. No SDL headers/types enter public SDK headers. |
| `scripts/archlinux_m2_increment02_verify.sh` | Modified | When `MENGINE_RUN_M1_TRIANGLE=1`, run the direct M1 triangle for 5 seconds with a 30-second outer timeout. PASS requires normal process exit code 0. |

The earlier `examples/gpu_report/main.cpp` namespace correction and the Increment 2 Vulkan adapter changes are retained from the preceding project snapshot; the latest Arch run confirms the four graphics build configurations pass with that correction.

## Documentation/evidence changes

- `README.md`, `FEATURE_STATUS.md`, `docs/m2/M2_IMPLEMENTATION_STATUS.md`: describe latest remote Arch run, actual failure, Wayland skips and bounded regression command.
- `docs/m2/increments/INCREMENT_02_LATEST_ARCH_RUN_ANALYSIS.md`: detailed failure/skip analysis from the latest remote Arch run.
- `docs/m2/increments/INCREMENT_02_LATEST_ARCH_EVIDENCE_INVENTORY.md`: exact remote evidence paths and Git blob identifiers.
- `docs/m2/REMOTE_REPOSITORY_AUDIT.md`: repository base, feature branch and publication result.
- `artifacts/m2/remote-arch-reference/20261223T032605Z-14899/`: labelled pointer and transcribed summary only; raw target logs remain in the remote repository and are not represented as local raw data.
- `artifacts/m2/debian/latest-increment02-regression-review/`: fresh Debian CPU test matrix, CTest XML, installs/consumer logs, shell/preset/gate checks and graphics-configure blocker.

## Verification boundary

- Debian 13 fresh core-only matrix: GCC Debug/Release and Clang Debug/Release, 10/10 CTests each (40/40); four installs and eight independent consumers passed.
- Arch graphics builds/runtime: based only on the latest remote run `20261223T032605Z-14899` before this new bounded-close source change.
- The new triangle auto-close source has not yet been compiled or executed on Arch because this Debian environment lacks SDL3/Vulkan development headers.

## Preservation

- M1 renderer implementation under `src/graphics/vulkan` remains unchanged. The triangle example wrapper gains an opt-in test mode; the normal application behavior is unchanged.
- Increment 1 common public RHI interfaces remain unchanged.
- The original 53 Phase 0.1 planning files remain unchanged; their SHA-256 manifest verifies from `planning/`.
- `dependencies/lock.json` remains `NOT_FROZEN` and unchanged.
- No Increment 3 implementation was added.
- No default-branch modification or merge occurred.
