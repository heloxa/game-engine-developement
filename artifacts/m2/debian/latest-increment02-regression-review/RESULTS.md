# Debian Increment 2 review verification

Environment: Debian GNU/Linux 13 x86_64; GCC 14.2.0; Clang 17.0.0; CMake 3.31.6; Ninja 1.12.1.

## Fresh CPU-only matrix after the regression source edits

| Compiler | Configuration | Build | CTest | Static/shared install | Downstream consumers |
|---|---|---|---:|---|---|
| GCC 14.2 | Debug | PASS | 10/10 | PASS | Static and shared PASS |
| GCC 14.2 | Release | PASS (resumed after tool wrapper interruption) | 10/10 | PASS | Static and shared PASS |
| Clang 17 | Debug | PASS | 10/10 | PASS | Static and shared PASS |
| Clang 17 | Release | PASS (resumed after tool wrapper interruption) | 10/10 | PASS | Static and shared PASS |

Totals: 40/40 CPU CTests, four clean-prefix SDK installs, eight independent static/shared downstream consumer build/run checks.

The first combined fresh build command was interrupted by the execution wrapper at its time limit during GCC Release. That build was resumed; Clang Release was separately resumed after another wrapper limit. Final build logs and all four final CTest XML reports are retained. The interrupted partial logs are retained separately and are not counted as failures.

## Additional checks

- Arch verifier shell syntax: PASS.
- M1 triangle opt-in gate test: PASS (unrequested SKIPPED; requested executable missing BLOCKED; no display CAPABILITY_LIMITED; ready RUN).
- CMake preset listing/parsing: PASS.
- Isolated C++20 `std::jthread` and `condition_variable_any` stop-token primitive: GCC PASS; Clang PASS. This does not replace building the triangle example.
- Arch verifier host guard on Debian: exit 2 as required; not an Arch test.

## Graphics configuration

A real graphics-enabled configure was attempted with `MENGINE_BUILD_GRAPHICS=ON`. It stopped at `find_package(SDL3 3.2 CONFIG REQUIRED)` because `SDL3Config.cmake`/`sdl3-config.cmake` and `sdl3.pc` are absent. Vulkan development headers are absent as well. No SDL3/Vulkan translation unit and no changed triangle executable was compiled here.

No physical GPU or Vulkan runtime is available on this Debian workspace. Graphics compilation and the new bounded triangle runtime option remain pending Arch verification.
