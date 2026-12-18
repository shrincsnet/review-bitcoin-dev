# Recorded evidence — Qualify the block CPU worst-case figures in the P2MR PQC doc

Question: Should the P2MR PQC doc state that the 28x-377x block CPU bound only holds for distinct signatures, and separately give the repeated-check worst case at 50 weight units per check?

## FND-094809 — The 28x-377x block CPU bound assumes distinct signatures

- Severity: **informational** · Reviews: 4
- Full record: [FND-094809](https://shrincs.review/findings/FND-094809/)

Independent table arithmetic MATCH: 2.9837/0.0079≈377 and 2.9837/0.1060≈28.1 under distinct packing. Repeated 50-unit checks fill a 4e6-unit block with ~80000 verifies. Using the record's own times, block CPU is ~47s vs 3-49s (0.96x-16x), not 28x-377x. 50-unit debit binds. No compile.

### What is happening

The 28 to 377 times figure is per weight unit when each check carries its own witness. The node still subtracts 50 units for every non-empty signature check. A script that copies one signature and repeats the check pays 50 units per repeat, so about 80000 repeats fill a four-million-unit block. Block CPU then tracks raw verify time. Using the merged answer's own times, 80000 521-bit checks take about 47 seconds, and 80000 hash-based checks take about 3 to 49 seconds. The 28 to 377 times block bound does not survive that packing.

### Why it matters

A reader would treat 521-bit checks as 28 to 377 times more expensive per block. That holds only for distinct signatures. Under repeated checks the two schemes sit within about 16 times, and algebraic-max software hash-based checks can be slower. The 50-unit debit is the binding budget. No consensus rule changes.

## FND-096033 — BIP-342 worst-case is 50 weight units per check, not a 65-unit packable ceiling

- Severity: **informational** · Reviews: 3
- Full record: [FND-096033](https://shrincs.review/findings/FND-096033/)

Independent stdlib: 31*50=1,550 / 2.40s MATCH. 31*65=2,015 / 1.85s MATCH internally. BIP-342/P2MR tapscript debit 50 and budget=witness+50 (interpreter L472/L2233, L427/L2289). OP_2DUP reuse hits ~80,000 checks, not 65 WU/sig. No compile.

### What is happening

This is not about the hash-based signature scheme. The 1,550 figure is 31 times 50 and matches the 80,000-check, 2.40-second worst-case. Tapscript already charges 50 units per passing check and adds 50 units of budget to the serialized witness. Repeating one signature with stack duplication therefore hits the 50-unit ratio, about 80,000 checks, not 65 units per distinct 64-byte signature. The parent packing record already counted about 79,980 hybrid checks that way. The current hybrid worst-case is then about 74 seconds, not 18.9.

### Why it matters

Later work that treats 2,015 as the worst-case calibration, or 18.9 seconds as the current hybrid ceiling, is scoring distinct-signature packing rather than the 50-unit reuse bound.
