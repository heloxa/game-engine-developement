# Increment 2 — Latest Arch Evidence Inventory

Repository: `heloxa/game-engine-developement`  
Branch inspected: `main`  
Base commit: `5a756dfd73b3e95c56f7e485ebbaa614235782d7`  
Run: `artifacts/m2/archlinux/20261223T032605Z-14899/`

The values below are GitHub Git-blob SHA-1 identifiers, not SHA-256 file digests.

| Evidence | Exact repository path | Blob SHA |
|---|---|---|
| Summary | `artifacts/m2/archlinux/20261223T032605Z-14899/REPORT.md` | `969ffc18975370bc08d1ef7b2d6fc7a2f19de9ee` |
| Machine report | `artifacts/m2/archlinux/20261223T032605Z-14899/REPORT.json` | `af52369cc3a0b6fbf0ae4762a497407156006541` |
| Operation table | `artifacts/m2/archlinux/20261223T032605Z-14899/results.tsv` | `a25bed7f4831788242a7a677580810b3c02bb79c` |
| Environment | `artifacts/m2/archlinux/20261223T032605Z-14899/environment.txt` | `3fc757fc470e87a16bbabfb5effb6ec782133c1d` |
| M1 triangle log | `artifacts/m2/archlinux/20261223T032605Z-14899/m1-direct-triangle-interactive.log` | `0e79de27bffd6bd3497150a85cf8c77ff8a2f45f` |
| Headless GPU log | `artifacts/m2/archlinux/20261223T032605Z-14899/gpu-report-headless.log` | `4b3f1121525678250152e59de82c240bf024fd63` |
| Surface GPU log | `artifacts/m2/archlinux/20261223T032605Z-14899/gpu-report-surface.log` | `8a29b93eab655e168d0a66206407928e4f25cada` |
| Headless JSON | `artifacts/m2/archlinux/20261223T032605Z-14899/gpu-capabilities-headless.json` | `0ec96f097c507f673367e624eac84a922486c81f` |
| Surface JSON | `artifacts/m2/archlinux/20261223T032605Z-14899/gpu-capabilities-surface.json` | `225f03e95b4f6f7a65647dc553c1e03d95a3200d` |
| GCC Debug CTest | `artifacts/m2/archlinux/20261223T032605Z-14899/gcc-debug-ctest.xml` | `65855a847e2583f06cd47218fb5ac4a3f66b973b` |
| GCC Release CTest | `artifacts/m2/archlinux/20261223T032605Z-14899/gcc-release-ctest.xml` | `5368eaaf846e8a1f39ae4f176f6886610873560b` |
| Clang Debug CTest | `artifacts/m2/archlinux/20261223T032605Z-14899/clang-debug-ctest.xml` | `f549d2270c5e464e798b5757fff7c366e54a6953` |
| Clang Release CTest | `artifacts/m2/archlinux/20261223T032605Z-14899/clang-release-ctest.xml` | `f80e759c2ee291e8ee671fd0ef455ba142ed4e0e` |
| GCC Debug build | `artifacts/m2/archlinux/20261223T032605Z-14899/gcc-debug-build-verbose.log` | `d6195898f1844695fd2c9754902674aa428c6926` |
| GCC Release build | `artifacts/m2/archlinux/20261223T032605Z-14899/gcc-release-build-verbose.log` | `e7af31f5385ca29b9e17557beae3db28965b280d` |
| Clang Debug build | `artifacts/m2/archlinux/20261223T032605Z-14899/clang-debug-build-verbose.log` | `b4cd16e35a34ed35c4d058c53385119c47ebb79f` |
| Clang Release build | `artifacts/m2/archlinux/20261223T032605Z-14899/clang-release-build-verbose.log` | `29aa5c7c9ab87b4cd61d26b2d07f33a48b6c596a` |
| M1 gate test | `artifacts/m2/archlinux/20261223T032605Z-14899/m1-triangle-gate-tests.log` | `201b66cc2f827b675e3bcbec2a660b7990089e21` |

The run manifest also lists configure/build logs, compiler caches, install logs, eight consumer configure/build/run logs, per-config CTest logs, ICD/layer manifests and DRM permissions. These files remain in the remote main run directory; this package does not represent them as local raw logs.

Each CTest suite recorded 13 PASS plus one skipped `mengine.graphics-window-manager` operation. Resize and swapchain recreation passed; Wayland minimize was `CAPABILITY_LIMITED` and restore `PENDING`.
