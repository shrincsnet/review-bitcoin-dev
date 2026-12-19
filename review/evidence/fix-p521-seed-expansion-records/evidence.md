# Recorded evidence — Correct SHA-1 seed expansion in P-521 derivation notes

Question: Should the P-521 seed-derivation notes use the FIPS 186-4 expansion, the 20-byte (S + i) mod 2^160 hash input, and re-derive the S_499 and S_120 results from it?

## FND-101550 — P-521 S_499 SHA-1 expansion hashes 21-byte S||i instead of 20-byte (S+i) mod 2^160

- Severity: **informational** · Reviews: 2
- Full record: [FND-101550](https://shrincs.review/findings/FND-101550/)

GRV-067352 hashes 21-byte Si||i instead of FIPS 186-4 20-byte (S+i) mod 2^160, failing the pinned S_1135 -> CURVE_B anchor. True c_499 is 519-bit 623afc2d...d9860154 (bit 40 = 0, w=40/41 identical), Euler-valid with gcd=82, and S_0..S_1135 counts are 584/569/279 (not 548/570/314).

### What is happening

This discrepancy is in the record's SHA-1 expansion, not in SHRINCS or P-521. Its code hashes 21-byte concatenation `Si + i.to_bytes(1,'big')` instead of FIPS 186-4 20-byte addition `(S+i) mod 2^160`, failing the pinned `CURVE_B` anchor at `S_1135`. Under 20-byte addition, `H_0` has bit 40 equal to `0`, giving identical 519-bit `c_499 = 623afc2d...d9860154` for `w=40` and `w=41`, Euler-valid with `gcd = 82`, and true counts `584/569/279`.

### Why it matters

Pinned P-521 parameters (`src/crypto/p521.cpp` lines 94-112) and Schnorr verification are unaffected. However, readers relying on the note would falsely discard `S_499` as Euler-invalid under the normative 40-bit head and reuse corrupted `S_0..S_1135` census counts.

## FND-101672 — S_499 SHA-1 expansion hashed 21-byte suffix instead of 20-byte sum

- Severity: **informational** · Reviews: 3
- Full record: [FND-101672](https://shrincs.review/findings/FND-101672/)

GRV-067352 hashes 21-byte S_499||i instead of 20-byte (S_499+i) mod 2^160, invalidating its H_0..H_3, c_499, bit-520=1, Euler-invalid claim, and 1136-seed counts (548/570/314). True 20-byte c_499 = 0x623afc2d...9860154 (519b, bit 520=0) is Euler-valid for both w=40 and w=41; census is 584/569/279.

### What is happening

This discrepancy is in that archived script, not in SHRINCS, P-521, or Bitcoin verification. Its Python code concatenates a one-byte counter onto the 20-byte seed (`Si + i.to_bytes(1, 'big')`), hashing 21 bytes instead of adding integer `i` modulo `2^160` to form a 20-byte input. That 21-byte formula fails the published anchor check `c * b^2 = -27 (mod p)` on seed 1135. Under the normative 20-byte sum, seed 499 has bit 520 equal to `0`, so the 40-bit and 41-bit head readings produce the same 519-bit constant and both pass the Euler check, and the 1,136-seed census is 584 versus 569 with 279 disagreements.

### Why it matters

Deployed P-521 parameters and verification are unaffected. However, readers reusing the note's constant, Euler-invalid classification of seed 499, or 548/570/314 census counts inherit outputs from the wrong hash input.

## FND-102251 — S_120 SHA-1 expansion hashes 40-byte S||j instead of (S+j) mod 2^160

- Severity: **informational** · Reviews: 2
- Full record: [FND-102251](https://shrincs.review/findings/FND-102251/)

A merged record hashes 40-byte S||j instead of 20-byte (S+j) mod 2^160, failing the S_1135 CURVE_B anchor (NQR) and yielding 62 valid seeds, not 64. Its reported b_120 and exact order n(-b_120) belong to the wrong curve: n(-b_120)*P = O on E(-b_120_concat) but != O on true E(+/-b_120).

### What is happening

This discrepancy concerns that record, not SHRINCS or Bitcoin consensus. Because S is Python bytes, S + j.to_bytes(20, 'big') hashes 40-byte concatenation S||j instead of NIST SP 800-186's 20-byte sum (S + j) mod 2^160. Under S||j, S_1135 fails the published curve check (non-residue), S_120..S_239 yields 62 valid seeds instead of 64 (35 overlap), and the reported b_120 and n(-b_120) belong to that wrong curve. Scalar multiplication gives n(-b_120)*P = O on the S||j curve, but != O on true SP 800-186 E(+/-b_120). The 498-bit cofactor also fails Fermat base 2 and Miller-Rabin bases 2..41.

### Why it matters

Pinned P-521 constants in src/crypto/p521.cpp lines 94-112 and Schnorr verification in doc/p2mr-pqc.md lines 167-178 are unaffected. A reader or follow-up author reusing b_120 or n(-b_120) would count and factor the wrong curve instead of the true S_120 twist.
