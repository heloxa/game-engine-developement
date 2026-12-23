# MEngine M2 Development Archive Contents

This source archive contains the complete M1/M2 source snapshot, approved Phase 0.1 planning package, M2 planning/ADR documents, Increment 1 and Increment 2 implementation, tests, consumers, shader sources, build scripts and verification evidence.

## Current delivery state

- M1: `ACCEPTED — INTEL LINUX VULKAN VERTICAL SLICE`.
- M2 Increment 1: `COMPLETE — CPU TESTED`.
- M2 Increment 2: latest Arch graphics build/device/surface/swapchain verification passed in run `20261223T032605Z-14899`, except the opt-in interactive M1 triangle process timed out (124). An opt-in bounded close correction is published on feature branch `agent/m2-increment-02-fixes`; a fresh Arch run is required.
- M2 Increment 3: not started.

## Evidence boundary

Debian results are stored under `artifacts/m2/debian/latest-increment02-regression-review/`. The latest raw Arch run remains in the remote repository at `artifacts/m2/archlinux/20261223T032605Z-14899/`; this ZIP contains its exact path/blob inventory and a clearly labelled summary pointer, not a fabricated local copy of remote raw logs. Earlier user-supplied Arch evidence from December 22 is retained in the included local evidence folders.

## Source package hygiene

`.git` internals, CMake build caches, compiler object files, static/shared build outputs and staging prefixes are excluded. Text logs, CTest XML, reports, manifests, shaders and source files are retained.
