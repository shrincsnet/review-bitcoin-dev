# Reproduction — Use the standard 40-bit head and correct seed counts in P-521 null-result notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B and the curve equation y^2 = x^3 - 3x + b`) — FND-100358
- `src/crypto/p521.cpp:94-112` (`secp521r1 parameters: p = 2^521 - 1 in the comment, CURVE_B, CURVE_N`) — FND-102272
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-102272
- `test/functional/test_framework/crypto/p521.py:16-20` (`P, B, GX, GY and ORDER of the reference signer`) — FND-102272
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N (NIST P-521 parameters over p = 2^521 - 1)`) — FND-102328

## Suggested fix for FND-100358

Restate the record's counts for the standard 40-bit head (1,898 residue and 1,966 non-residue blocks), or mark the record as describing the 41-bit set, and have the later record cite a source that covers all 1,898 standard seeds, such as the exhaustive point count or the exact point test given here.

## Suggested fix for FND-102272

State the expansion with its 40-bit head and call bit 520 discarded. Recount over generator blocks, naming the block. Drop the case c equal to the prime and count the head in the bound. Rework the first follow-up question.

## Suggested fix for FND-102328

Recompute with `w = 40` (64 valid seeds): 5 `E(-b_k)` (`S_129, S_173, S_184, S_185, S_197`) and 7 `E(+b_k)` (`S_153, S_171, S_177, S_183, S_191, S_210, S_231`) under principal sqrt, or 6 and 6 under `min(b, p-b)`.
