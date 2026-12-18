# Reproduction — Initialize P-521 Jacobian coordinates to avoid copying indeterminate limbs

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:130-132` (`struct Fe`) — FND-091371
- `src/crypto/p521.cpp:360-372` (`struct Jacobian, Double`) — FND-091371
- `src/crypto/p521.cpp:475-477` (`VerifySchnorr accumulator loop`) — FND-091371

## Suggested fix for FND-091371

Value-initialize Fe or Jacobian coordinate fields (e.g., Fe x{}; Fe y{}; Fe z{};) or guard Double(acc) against acc.infinity, and narrow the archived conclusion to algebraic group-law correctness while noting the C++20 UB.
