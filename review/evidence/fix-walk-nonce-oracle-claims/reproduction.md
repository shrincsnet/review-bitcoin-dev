# Reproduction — Fix incorrect random-walk, zero-nonce and x-only oracle claims in the P-521 notes

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`

## Cited source locations

- `src/crypto/p521.cpp:109-112` (`CURVE_N, the secp521r1 group order`) — FND-096497
- `src/crypto/p521.cpp:94-112` (`P-521 curve parameters`) — FND-096513
- `src/crypto/p521.cpp:419-431` (`LiftX even-Y canonicalization`) — FND-096513
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-096513
- `src/crypto/p521.cpp:109-112` (`CURVE_N`) — FND-096552
- `src/crypto/p521.cpp:433-471` (`TaggedChallenge and VerifySchnorr R = s*G - e*P`) — FND-096552
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-096552
- `src/crypto/p521.cpp:94-112` (`CURVE_B, CURVE_N`) — FND-097325
- `src/crypto/p521.cpp:420-431` (`LiftX`) — FND-097325

## Suggested fix for FND-096497

Replace the law with repeated-block scaling: 2^-(2m-1) r^-m per sign orientation for 2m-cycles, or (2r)^-m summed over the 2^(m-1) odd-parity repeated patterns. Recompute the minimum lookahead table and withdraw k = 23 at r = 2^10.

## Suggested fix for FND-096513

Say the rule removes only the plain same-branch 2-cycle, give the residual same-index rate 1/(2r^2) + 1/(8r^3), and recount with an implementation that applies the lookahead. Cite a walk definition rather than the signature subsection.

## Suggested fix for FND-096552

Keep two-to-the five hundred twelve less than the order. Report the zero-nonce chance as two-to-the-minus five hundred twelve for a 512-bit draw, and the ratio to one-over-order as about five hundred twelve. Use the point equation in the verifier for a zero response.

## Suggested fix for FND-097325

State the answer in sign classes: twelve classes and about 3.47 bits for the separate order-5 and order-7 queries described, or eighteen classes and about 4.16 bits for a single order-35 query. Reserve the exact modulo-35 figure for a full-point oracle.
