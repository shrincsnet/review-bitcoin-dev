# Reproduction — Zero-initialize Jacobian/Fe limbs so infinity copies are well-defined

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:130-132` (`struct Fe`) — FND-090746
- `src/crypto/p521.cpp:360-372` (`struct Jacobian, Double`) — FND-090746
- `src/crypto/p521.cpp:475-477` (`VerifySchnorr initial Double(acc)`) — FND-090746
- `src/crypto/p521.cpp:130-132` (`struct Fe { uint64_t v[LIMBS]; } with no member initializer`) — FND-090675
- `src/crypto/p521.cpp:359-373` (`struct Jacobian (only infinity{true} initialized) and Double returning a by value`) — FND-090675
- `src/crypto/p521.cpp:475-488` (`VerifySchnorr loop: default-initialized Jacobian acc passed to Double(acc) at i = 520`) — FND-090675
- `src/crypto/p521.cpp:130-132` (`struct Fe (uninitialized uint64_t limbs)`) — FND-091042
- `src/crypto/p521.cpp:360-372` (`struct Jacobian and Double infinity return-by-value`) — FND-091042
- `src/crypto/p521.cpp:475-477` (`VerifySchnorr default Jacobian acc and acc = Double(acc)`) — FND-091042

## Suggested fix for FND-090746

Withdraw the "unwritten and never read" / "nothing fails" clearance for `Double(acc)` in the record, and fix `src/crypto/p521.cpp` by zero-initializing `Fe`/`Jacobian` (`uint64_t v[LIMBS]{};` or `Jacobian acc{};`) or returning `{}` when `a.infinity` is true.

## Suggested fix for FND-090675

Retain the record's one-infinity-class and nonzero-finite-`Z` math results, withdraw its no-defect and "no coordinate is read as a value" dismissal, and link it to the existing accepted finding.

## Suggested fix for FND-091042

Preserve the algebraic infinity-guard result, withdraw the claim that the uninitialized accumulator copies are harmless, and recognize the C++20 undefined-behavior defect (fixed by zero-initializing `Fe` or `Jacobian` limbs).
