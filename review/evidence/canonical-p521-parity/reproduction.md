# Reproduction — Read P-521 point parity from canonical SEC1 bytes at every site

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `crates/p521/Cargo.toml:12-15` (`p521 = 0.13.3 dependency (L13)`) — FND-140873
- `crates/p521/src/lib.rs:92-101` (`lift_x: AffinePoint::decompress(&repr, Choice::from(0)) at L98, canonical-x filter at L100`) — FND-140873
- `crates/p521/src/lib.rs:202-271` (`SecretKey::sign y_is_odd at L204/L220 (debug_assert at L233); verify lift_x at L252 and y_is_odd at `) — FND-140873
- `src/crypto/p521.cpp:270-274` (`IsOdd (Normalize(a) before a.v[0] & 1)`) — FND-140873
- `src/crypto/p521.cpp:420-431` (`LiftX (negates y when IsOdd(y), i.e. selects the canonical even-y root)`) — FND-140873

## Suggested fix for FND-140873

Read parity only from canonical SEC1 bytes at all four sites: replace the three `y_is_odd()` calls, and in `lift_x` negate the decompressed point when its canonical `y` is odd.
