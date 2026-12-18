# Reproduction — Fix field-multiplication reduction and Karatsuba bias comments

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:154-232` (`Normalize, Reduce, Mul`) — FND-092139

## Suggested fix for FND-092139

Qualify the 2,080-case fold as needing two folds (520 in one, 1,560 in two) and separate a = b = p (K = 0) from independent-operand K = 5*(2^58 - 1).
