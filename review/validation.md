# Verification & Combined Compatibility — `shrincsnet/bitcoin-dev`

Pinned commit: `d8b78453361927175ce9c3c4465bd9294659f26a`

## Per-Proposal Sandbox Checks

| Branch | Files changed | Lines (+/-) | Command | Result |
| --- | --- | --- | --- | --- |
| `proposal/sendall-skip-negative-effective-value` | 1 | +7/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-cheon-divisor-analysis` | 1 | +33/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-curve-generation-estimates` | 1 | +17/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-field-arithmetic-notes` | 2 | +16/-1 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |
| `proposal/fix-p521-pollard-rho-figures` | 1 | +29/-0 | `docs-only (no executable code changed)` | PASS |
| `proposal/fix-p521-scalar-reduction-bias` | 2 | +10/-3 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |
| `proposal/check-txncommit-in-createfromdump` | 1 | +4/-1 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |
| `proposal/validate-xpub-length-in-descriptor-load` | 1 | +16/-0 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |
| `proposal/fix-p521-claims-in-p2mr-doc` | 1 | +6/-2 | `docs-only (no executable code changed)` | PASS |
| `proposal/p2mr-script-vector-hardening` | 1 | +35/-14 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |
| `proposal/p521-validity-and-boundary-tests` | 2 | +24/-5 | `cmake -B build -G Ninja -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache -DBUILD_GUI=OFF -DENABLE_WALLET=OFF -DENABLE_IPC=OFF -DWITH_ZMQ=OFF -DBUILD_BENCH=OFF -DBUILD_TX=OFF -DBUILD_UTIL=OFF -DBUILD_DAEMON=OFF && cmake --build build --target test_bitcoin -j$(nproc) && ./build/bin/test_bitcoin --run_test=shrincs_tests,p2mr_tests,p521_tests` | PASS |

## 3-Way Combined Merge Check

- Status: **CONFLICTS DETECTED**
- Detail: 3 of 11 proposal branches had overlapping hunks: proposal/fix-p521-field-arithmetic-notes, proposal/fix-p521-pollard-rho-figures, proposal/fix-p521-scalar-reduction-bias.
- Combined changed files (6): `doc/p2mr-pqc.md`, `src/crypto/p521.cpp`, `src/test/p2mr_tests.cpp`, `src/test/p521_tests.cpp`, `src/wallet/dump.cpp`, `src/wallet/walletdb.cpp`
