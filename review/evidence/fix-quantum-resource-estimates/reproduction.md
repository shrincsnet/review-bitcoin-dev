# Reproduction — Correct quantum-attack resource estimates for P-521

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`P-521 curve field prime p = 2^521 - 1 and verification parameters`) — FND-087421
- `src/crypto/p521.cpp:94-112` (`P-521 curve constants over p = 2^521 - 1`) — FND-087421
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-106391
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521 (n = 521 bits, p = 2^521 - 1)`) — FND-106505
- `src/crypto/p521.cpp:94-112` (`P-521 curve parameters over 521-bit Mersenne prime p = 2^521 - 1`) — FND-106505
- `doc/p2mr-pqc.md:167-178` (`P-521 provenance text`) — FND-106306
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-106306
- `test/functional/test_framework/crypto/p521.py:15-24` (`ORDER`) — FND-106306

## Suggested fix for FND-087421

Replace the `k <= 8` table and "no unique answer" conclusion with the ePrint 2026/280 Lemma 6 dynamic range (`M > 2^2,939,648`, `~150,562` primes of 16-21 bits) and note that reconstruction uses explicit CRT rather than small-headroom Montgomery base extension.

## Suggested fix for FND-106391

Replace the invented `Q0 + 2^w` toy model with Haner et al. (2020) in-place QROM accounting, noting that Low-W P-521 (`4,258` qubits, `w_a = 22`) already fits inside both 4,719 and 4,300 logical qubits.

## Suggested fix for FND-106505

Replace `407,161 T` and `37-56x` with the full per-layer `(w - k + 1)` multiplicities across 3 bare or 9 modular layers (`213.3M T` bare, `643.7M T` modular under `3k` pricing; or `>= 103.7x` under approximate QFT) and use `4 T`/Toffoli (`4,168-6,252 T`) for Gidney EAC.

## Suggested fix for FND-106306

Replace the D/s, dimension-s, and s * (s!) formulas with m + pad + ceil(m/s), the single (n_runs + 1)-dimensional lattice, and the requested success-probability and run-count tradeoffs.
