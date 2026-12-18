# Recorded evidence — Correct limb-span and leading-zero-bit comments for P-521 constants

Question: Should the P-521 constant comments state that bits 320..519 of the group order span limbs 5..8, and that G_x has 8 leading zero bits in the 66-byte form?

## FND-097643 — Bits 320..519 span limbs 5,6,7 and the low 56 bits of limb 8 (not limbs 5..7)

- Severity: **informational** · Reviews: 2
- Full record: [FND-097643](https://shrincs.review/findings/FND-097643/)

TASK-083969 says bits 320..519 of CURVE_N sit in limbs 5..7. With 9x58-bit limbs (p521.cpp L70-72) bits 464..519 are limb 8 bits 0..55 (limb 8 = 464..520); limbs 5..7 stop at bit 463. The 200 subtractive mutants span 5..8: 56 of them hit limb 8.

### What is happening

With nine 58-bit limbs the eight hundred bits split at 290/348/406/464: bits 320..463 are limbs 5..7
and bits 464..519 are the low 56 bits of limb 8 (limb 8 holds 464..520). So limbs 5..7 stop at 463.

### Why it matters

Only 144 of the 200 bits sit in limbs 5..7; 56 sit in limb 8. A test table written for limbs 5..7
misses the limb-8 mutants (including the k=500 and k=519 samples in the earlier block table).

## FND-096801 — G_x is 520-bit: 8 wire leading zeros (1 of 521), not 9 - the 9 is b's

- Severity: **informational** · Reviews: 2
- Full record: [FND-096801](https://shrincs.review/findings/FND-096801/)

TASK-084812 says G_x = 0x00c6858e... has 9 leading zero bits; GX bit_length is 520 -> 8 zeros in 528-bit wire form (1 in 521 bits). 9 is CURVE_B's (519 bits, byte1 0x51) and the 521-512 digest budget. GRV-000626 L103 already says 8.

### What is happening

`G_x` is a 520-bit number: `byte0 = 0x00`, `byte1 = 0xc6 = 11000110`. In the 66-byte (528-bit) wire
form it has 8 leading zero bits, and in the 521-bit field 1. The count of 9 belongs to the published
`b` coefficient (519 bits, `byte1 = 0x51`) and equals `521 - 512`, the leading-zero count of any
SHA-512 digest written as a 521-bit number. A padded digest has >= 16 wire zeros, so a "9-bit"
criterion cannot separate a hit from noise anyway.

### Why it matters

Small: no curve byte changes, but a searcher filtering candidates by ">= 9 leading zero bits" passes
every SHA-512 digest (all 7.68M sampled), and a writer restating the premise is off by one in two
encodings. The narrower count (520-bit / 8 wire zeros) is already recorded in the graveyard.
