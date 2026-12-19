# Reproduction — Correct P-521 seed-corpus counts and seed-expansion description

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-103309
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103309
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-103509
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103509
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-103605
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-103605
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_GX, CURVE_GY, CURVE_N (NIST P-521 curve parameters)`) — FND-103179
- `src/crypto/p521.cpp:94-112` (`CURVE_P, CURVE_B, CURVE_N`) — FND-104029
- `src/crypto/p521.cpp:466-468` (`Schnorr signature s < CURVE_N check`) — FND-104029
- `src/crypto/p521.cpp:94-100` (`CURVE_B`) — FND-104056
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-104056

## Suggested fix for FND-103309

Correct the note to state that the five hundred eighty-four Euler-valid seeds yield five hundred eighty-four distinct j-invariants (corresponding to one thousand one hundred sixty-eight signed curves in five hundred eighty-four twist pairs), not at most two hundred ninety-two.

## Suggested fix for FND-103509

Distinguish the five hundred fifty-two non-residue seeds from the five hundred eighty-three composite-order quadratic-residue curves, and remove the claim that all five hundred eighty-four curves have prime order.

## Suggested fix for FND-103605

Replace the nonstandard forty-one-bit mask with the standard forty-bit mask, update the corpus counts throughout the note from five hundred sixty-nine and one thousand one hundred thirty-eight to five hundred eighty-four and one thousand one hundred sixty-eight (or five hundred eighty-three pre-hit seeds), and recompute the table entries.

## Suggested fix for FND-103179

Correct the note to report the trivial P-521 self-match at `t = 871002724` (or explicitly exclude `t = 871002724`), remove the false claim that the cited blocked-tool record enumerated the sample, and mark the remaining 7,200-curve pairwise distinctness check as unverified until first-hit curve data exist.

## Suggested fix for FND-104029

Replace the single-block hash and signature-scalar check with the standard four-block five-hundred-twenty-bit expansion and the Euler quadratic-residue test on the actual published seed.

## Suggested fix for FND-104056

State the inclusive threshold for 522 digits. Count equal pairs separately, then report the evidence that none occur among these 250 pairs. Keep the rule restricted to prime sizes separate from the rule for all sizes.
