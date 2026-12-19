# Recorded evidence — Use the standard 40-bit head and correct seed counts in P-521 null-result notes

Question: Should the P-521 null-result notes consistently use the 40-bit head from the standard and count generator seed blocks rather than 41-bit heads or raw timestamps?

## FND-100358 — Ordinarity null result for seeds 1136 to 4999 screens a 41-bit-head set: 1,888 curves, not the standard 1,898

- Severity: **informational** · Reviews: 3
- Full record: [FND-100358](https://shrincs.review/findings/FND-100358/)

GRV-052553 derives c with the low 521 bits of the four SHA-1 blocks and reports 1,888 QR and 1,976 non-QR seeds in S_1136..S_4999. The standard 40-bit head gives 1,898 and 1,966; 955 of the 1,898 standard curves were never tested there, yet GRV-060807 cites it for that set.

### What is happening

The standard expansion keeps 40 bits of the first hash block, so the constant has at most 520 bits. Under that rule the same 3,864 blocks give 1,898 residue and 1,966 non-residue blocks. The extra bit is set in 1,945 blocks, so the constants differ there. Only 943 of the 1,898 standard curves are in the record's set unchanged; 955 were never tested. The record's anchor check passes only because that bit is zero for the published seed.

### Why it matters

A later null result cites this record as proving nonzero trace for the standard set of 1,898 seeds, so a reader is told that set was tested when about half of it was not. The conclusion still holds, as an exact point test here and an earlier exhaustive point count both show, but anyone reusing the record's counts or per-prime tallies gets numbers for a non-standard set.

## FND-102272 — P-521 null result keeps 41 bits where the standard keeps 40 and counts raw timestamps, not seeds

- Severity: **informational** · Reviews: 2
- Full record: [FND-102272](https://shrincs.review/findings/FND-102272/)

Cross-check of a misalignment on the P-521 bit-520 null result: confirmed. The note keeps 41 bits of the first hash where the standard keeps 40, so bit 520 is discarded, and its count 5,183,957 is reproduced by hashing raw timestamps, not generator seeds (first blocks give 5,185,411).

### What is happening

This is about that note, not about SHRINCS itself. The standard keeps the rightmost 40 bits of the first digest, so c has 520 bits and bit 520 is the first bit discarded. The note's count is reproduced exactly by hashing each timestamp as a 20-byte number. Candidates are 20-byte blocks of the generator started from each timestamp; hashing their first blocks gives 5,185,411.

### Why it matters

No curve parameter or node code changes, and the note's two conclusions stand: no candidate gives c = 0, and the bit is set in about half of every population that follows the lane's construction. But the note says about half the candidates get a 521-bit coefficient, which the standard never produces, and its first follow-up question rests on that.

## FND-102328 — S_120..S_239 13-torsion census uses w=41 (57 seeds), not w=40 (64)

- Severity: **informational** · Reviews: 3
- Full record: [FND-102328](https://shrincs.review/findings/FND-102328/)

GRV-068101 uses the non-normative 41-bit head (w=41, 57 valid seeds) instead of normative w=40 (64 seeds) on S_120..S_239. At w=40, S_145, S_174, S_143 fail Euler and S_190, S_196, S_198 lose 13-torsion, while S_173 and four E(+b) hits are omitted (5 E(-b), 7 E(+b), 12/128).

### What is happening

This discrepancy is in that archived census, not in SHRINCS, P-521, or Bitcoin verification. The 57-seed set keeps 41 bits of `H_0` (`w = 41`) instead of the standard FIPS 186-2 / X9.62 40-bit head (`w = 40`). The `S_1135` anchor misses this because bit 40 of `H_0(S_1135)` is `0`. At `w = 40`, `S_120..S_239` has 64 valid seeds (128 curves): `S_145, S_174, S_143` fail Euler, `S_190, S_196, S_198` lose 13-torsion, and five valid hits (`S_173` on `E(-b_k)`; `S_153, S_177, S_210, S_231` on `E(+b_k)`) are omitted.

### Why it matters

Deployed P-521 parameters and verification are unaffected. However, follow-up sieving scripts reusing those tables inherit invalid `w = 41` curves and miss genuine `w = 40` 13-torsion curves (`S_173` and four `E(+b_k)` hits).
