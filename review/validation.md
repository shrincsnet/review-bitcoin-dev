# Verification & Combined Compatibility — `shrincsnet/bitcoin-dev`

Pinned commit: `d8b78453361927175ce9c3c4465bd9294659f26a`

## Per-Proposal Sandbox Checks

| Branch | Files changed | Lines (+/-) | Command | Result |
| --- | --- | --- | --- | --- |
| `proposal/fix-p521-security-estimates` | 1 | +16/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-seed-order-records` | 1 | +20/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-torsion-census-counts` | 1 | +29/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-twist-factor-records` | 1 | +20/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-sea-and-j-invariant-method-notes` | 1 | +5/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-twist-hit-rate-estimates` | 1 | +2/-0 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |
| `proposal/fix-twist-null-result-scope` | 1 | +1/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-group-structure-claims` | 1 | +3/-1 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |
| `proposal/fix-p521-probability-estimates` | 1 | +5/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-seed-corpus-counts` | 1 | +26/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/correct-cheon-bound-claims` | 1 | +27/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/document-batch-verify-and-liftx-costs` | 2 | +34/-2 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |

## 3-Way Combined Merge Check

- Status: **CONFLICTS DETECTED**
- Detail: 6 of 12 proposal branches had overlapping hunks: proposal/fix-p521-torsion-census-counts, proposal/fix-p521-twist-factor-records, proposal/fix-sea-and-j-invariant-method-notes, proposal/fix-p521-group-structure-claims, proposal/correct-cheon-bound-claims, proposal/document-batch-verify-and-liftx-costs.
- Combined changed files (2): `doc/p2mr-pqc.md`, `src/crypto/p521.cpp`
