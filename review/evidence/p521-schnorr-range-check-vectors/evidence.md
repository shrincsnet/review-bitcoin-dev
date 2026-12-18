# Recorded evidence — Add P-521 Schnorr vectors that isolate the s < n and r < p range checks

Question: Should the P-521 Schnorr vector set include negative cases that fail only when s >= n or r >= p, so that a relaxed range check can no longer pass all 64 vectors?

## FND-086247 — P-521 Schnorr vectors do not isolate s < n or r < p: relaxed verifiers match 64/64

- Severity: **informational** · Reviews: 2
- Full record: [FND-086247](https://shrincs.review/findings/FND-086247/)

GRV-056868 claims the 's = n' vector pins strict s < n and that 'r = p' closes FND-030873's r < p gap. Clean-room verification over all 64 pinned vectors shows relaxed verifiers (s <= n, r mod p, and 521-bit-masked r) all match 64/64 expected flags because those rows fail downstream checks anyway.

### What is happening

Neither row isolates its respective range check. Running an independent P-521 Schnorr verifier over all 64 rows confirms that relaxing s < n to s <= n still matches all 64 expected boolean results: because the "s = n" row simply overwrites s on a valid vector without retargeting r, admitting s = n evaluates R = n*G - e*P = -e*P, whose x-coordinate fails to match r anyway. Likewise, verifiers that reduce r modulo p or mask r to 521 bits also match all 64 expected results because both the "r = p" and "r = 2^528 - 1" rows fail on odd R.y anyway. Production VerifySchnorr itself still enforces strict r < p and s < n.

### Why it matters

A regression changing s < n to s <= n or weakening r < p to modular reduction would pass the entire 64-row P-521 vector suite undetected, contrary to the record's claim that those rows catch such off-by-one errors.
