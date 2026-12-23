# Remote Arch evidence pointer — not local raw logs

The authoritative raw Arch run remains in the GitHub repository at:

`https://github.com/heloxa/game-engine-developement/tree/main/artifacts/m2/archlinux/20261223T032605Z-14899`

The source main commit inspected was `5a756dfd73b3e95c56f7e485ebbaa614235782d7`. The remote run contains `REPORT.md`, `REPORT.json`, `results.tsv`, compiler/configure/build logs, per-config CTest XML, install and downstream consumer logs, headless and surface GPU reports, and the M1 triangle timeout log. The exact paths and GitHub blob object IDs are indexed in `docs/m2/increments/INCREMENT_02_LATEST_ARCH_EVIDENCE_INVENTORY.md`.

Summary from the remote report: 67 operations, 62 PASS, 1 FAIL, 4 SKIPPED, 0 BLOCKED, 0 PENDING. The four graphics build configurations, installs/consumers, headless/surface GPU reports and actual swapchain create/query/destroy passed. The sole failure is the 600-second interactive M1 triangle timeout (exit 124). Four window-manager CTests were skipped because Wayland did not expose minimize; resize and swapchain recreation passed. The new bounded regression fix is not yet reflected in a new target run.

This pointer is a provenance note, not a substitute for the remote raw run evidence; those raw logs are not bundled into this source archive.
