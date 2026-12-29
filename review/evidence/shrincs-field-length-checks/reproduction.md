# Reproduction — Enforce 16-byte pk_seed and sl_root in SLH-DSA sign and verify

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/shrincs.cpp`

## Cited source locations

- `impl/shrincs.py:1592-1641` — FND-276294
- `impl/shrincs.py:1643-1683` — FND-276294
- `impl/shrincs.py:1884-1925` — FND-276294
- `SHRINCS.md:73-88` — FND-276294
- `SHRINCS.md:508-518` — FND-276294
- `SHRINCS.md:2822-2875` — FND-276294
- `SHRINCS.md:2879-2924` — FND-276294
- `SHRINCS.md:2933-2948` — FND-276294
- `SHRINCS.md:3261-3298` — FND-276294
- `src/crypto/shrincs.h:23-24` — FND-276294
- `src/crypto/shrincs.cpp:108-116` — FND-276294
- `src/crypto/shrincs.cpp:335-348` — FND-276294
- `src/crypto/shrincs.cpp:22-22` — FND-276294

## Suggested fix for FND-276294

Check both field lengths equal 16 at entry to the signing and verification functions, before hashing, FORS, or hypertree calls, and show the checks in the specification.
