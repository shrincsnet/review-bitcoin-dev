# Recorded evidence — Correct x87 rounding and POSIX rand() claims in the P-521 provenance notes

Question: Should the notes restrict the x87 FRNDINT equivalence to RC=01/11 and report exactly zero S_1135 hits for POSIX rand(), instead of the current claims?

## FND-101389 — x87 FRNDINT under RC=00 and RC=10 diverges from floor on drand48() * 256.0

- Severity: **informational** · Reviews: 3
- Full record: [FND-101389](https://shrincs.review/findings/FND-101389/)

A merged rounding note claims x87 FRNDINT on drand48()*256.0 matches (X>>40)&0xFF under all four RC modes because X/2^40 is exact. Input exactness does not make FRNDINT act like floor: RC=00 mismatches 11,340/22,720 bytes (46 overflows) and RC=10 mismatches all 22,720 (96 overflows).

### What is happening

This discrepancy concerns that x87 rounding note, not SHRINCS or Bitcoin consensus. Input exactness does not make FRNDINT compute floor(): FRNDINT rounds its non-integer input using the active rounding-control bits, and none of the 22,720 states is an integer. Only RC=01 (toward -inf) and RC=11 (toward zero, since X >= 0) match X >> 40 everywhere. Under default RC=00 (nearest-even), FRNDINT diverges on 11,340 of 22,720 steps, overflows to 256 on 46 steps, and changes 12/20 bytes of S_522 and 7/20 of S_1135. Under RC=10 (toward +inf), it diverges on all 22,720 steps with 96 overflows.

### Why it matters

P-521 parameters in src/crypto/p521.cpp lines 94-112 and Schnorr verification in doc/p2mr-pqc.md lines 167-178 are unaffected. However, an implementer using bare x87 FRNDINT under default RC=00 or RC=10 without switching to RC=01 or RC=11 will produce corrupted seed bytes and uint8_t wraparound from 256.

## FND-101973 — POSIX rand() has zero S_1135 hits; 2^-118 is not the exact probability

- Severity: **informational** · Reviews: 2
- Full record: [FND-101973](https://shrincs.review/findings/FND-101973/)

A merged null result claims 1-(1-2^-160)^(2^31*2001) ~= 2^-118.03 is the exact probability of hitting S_1135 in j=0..2000 across 2^31 POSIX rand() seeds. Exhaustive checks prove 0 hits across all seeds and positions, and single-cycle periodicity caps random-target odds at <= 2^-129 (2^-136/2^-152).

### What is happening

This discrepancy concerns that record, not SHRINCS or Bitcoin consensus. Both POSIX minimal rand() and S_1135 are deterministic, so the exact hit count is identically zero across all seeds and positions, not 2^-118.03. Under raw low-byte output (X_t & 0xFF), parity alternates while S_1135 begins with four even bytes (d0 9e 88 00), yielding 0 hits across all 256 streams. Under POSIX.1-2001 rand() & 0xFF ((X_t >> 16) & 0xFF), 0 of 2^24 states match d09e88. Under top-byte output ((X_t >> 23) & 0xFF), 0 of 2^31 states match beyond 4 bytes. Even for a random target, single-cycle periodicity caps all-seeds, all-indices odds at <= 2^-129 (<= 2^-136 and 2^-152 for low bytes).

### Why it matters

Pinned P-521 constants in src/crypto/p521.cpp lines 94-112 and Schnorr verification in doc/p2mr-pqc.md lines 167-178 are unaffected. A reader citing the record mistakes a loose i.i.d. overcount (2^-118.03) for the exact probability (0) and falsely treats shifted LCG windows as 2001 times more distinct states.
