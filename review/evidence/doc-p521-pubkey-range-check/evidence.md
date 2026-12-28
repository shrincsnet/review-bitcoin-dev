# Recorded evidence — Document x(P) < p requirement for P-521 public keys

Question: Should doc/p2mr-pqc.md state that verification must fail when the public key's x-coordinate is >= p, as the C++ and Python implementations already do?

## FND-154138 — doc/p2mr-pqc.md omits public key x < p range check while stating r >= p and s >= n

- Severity: **low** · Reviews: 3
- Full record: [FND-154138](https://shrincs.review/findings/FND-154138/)

In shrincsnet/bitcoin-dev doc/p2mr-pqc.md L169-178, P-521 Schnorr verification explicitly requires failing on r >= p and s >= n, but omits x(P) >= p (nonzero top 7 bits or x == 2^521 - 1) for the 66-byte public key, which p521.cpp FeFromBytes and p521.py lift_x enforce.

### What is happening

This finding is about the SHRINCSNET node specification `doc/p2mr-pqc.md`, not the SHRINCS scheme itself. While lines 174–175 explicitly forbid `r >= p` and `s >= n`, they never state that the 66-byte public key integer must satisfy `x(P) < p` (zero top seven bits in byte 0 and not equal to `2^521 - 1`). Meanwhile, `src/crypto/p521.cpp` (`FeFromBytes`, lines 315–327), `test/functional/test_framework/crypto/p521.py` (`lift_x`, line 69), and vectors 58–59 of `src/test/data/p521_schnorr_vectors.json` all enforce `x(P) < p`.

### Why it matters

Yes, at low severity. Because `x = 0` is a valid P-521 curve coordinate and masking the top seven bits of `x + 2^521` recovers `x`, an independent implementation reading `doc/p2mr-pqc.md` literally with a masking or mod-`p` public-key decoder accepts non-canonical public keys that `bitcoin-dev` rejects.
