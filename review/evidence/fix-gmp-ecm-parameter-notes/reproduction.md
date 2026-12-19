# Reproduction — Fix GMP-ECM parametrization and replay commands in the factoring notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-105371
- `doc/p2mr-pqc.md:167-178` (`P-521 provenance text`) — FND-106503
- `src/crypto/p521.cpp:94-112` (`CURVE_N`) — FND-106503

## Suggested fix for FND-105371

Correct the parameterization mapping to GMP-ECM's actual batch Montgomery formulas (whose guaranteed torsion divisibility is 4, not 12 or 16), or explicitly name the separate Suyama Z/12Z and twisted-Edwards Z/2Z x Z/8Z constructions instead of -param 1 and -param 3.

## Suggested fix for FND-106503

Invoke each distinct curve explicitly with its integer parametrization and seed (for example -sigma 1:seed_i per curve) and pass both B1 and B2 explicitly in every replay command.
