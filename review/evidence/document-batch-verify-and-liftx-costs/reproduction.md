# Reproduction — State per-item preconditions for P-521 batch verification and fix LiftX cost

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `doc/p2mr-pqc.md`
- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:433-493` (`TaggedChallenge, VerifySchnorr`) — FND-104680
- `doc/p2mr-pqc.md:167-178` (`Schnorr signatures over P-521`) — FND-104680
- `src/test/data/p521_schnorr_vectors.json:331-337` (`row 47 (s + n, truncated to 66 bytes)`) — FND-104680
- `src/crypto/p521.cpp:270-316` (`IsOdd, Negate, SqrN, Sqrt (519S + 1S verification squaring)`) — FND-105311
- `src/crypto/p521.cpp:420-431` (`LiftX (1S + 1M rhs + Sqrt = 521S + 1M)`) — FND-105311

## Suggested fix for FND-104680

State exact byte lengths, r < p, LiftX(P), LiftX(r), and s < n as explicit per-item preconditions before batching, and correct the weight-box bound over [1, 2^w) to <= 1/(2^w - 1).

## Suggested fix for FND-105311

Update the full `LiftX` operation count from `1M + 520S` to `1M + 521S` (`522` multiplicative field operations), citing the `Sqr(root)` check on line 314 of `src/crypto/p521.cpp`.
