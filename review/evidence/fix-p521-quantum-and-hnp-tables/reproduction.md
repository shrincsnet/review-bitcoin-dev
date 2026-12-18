# Reproduction — Fix P-521 qubit-count and lattice (HNP) tables in the PQC doc

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `doc/p2mr-pqc.md:167-182` (`P-521 Schnorr specification and 1024-bit reference nonce derivation`) — FND-087563
- `test/functional/test_framework/crypto/p521.py:124-128` (`sign_schnorr 1024-bit nonce derivation`) — FND-087563
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-092859

## Suggested fix for FND-087563

Recompute the `beta` table directly on the `d = m + 2` Kannan uSVP lattice instead of the unscaled `d = m + 1` formula, reporting that LLL fails at `m = 62` (and across `m = 62..65` under projection), expected-norm `beta` crosses `45` at `m = 63` under projection, and worst-case stays negative through `m = 65`.

## Suggested fix for FND-092859

State which table is off by one: either Table 8's P-521 total is 1894, or Table 7's Legendre count is 1204 with 683 ancillas because its output register t is excluded there.
