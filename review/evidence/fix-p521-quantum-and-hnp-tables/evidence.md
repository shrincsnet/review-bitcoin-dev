# Recorded evidence — Fix P-521 qubit-count and lattice (HNP) tables in the PQC doc

Question: Should the P-521 qubit and LLL/beta tables in doc/p2mr-pqc.md be recomputed on the d = m + 2 Kannan lattice and the qubit accounting reconciled?

## FND-087563 — Wrong lattice convention makes claimed LLL/beta=2 P-521 HNP answer fail at m=62..65

- Severity: **informational** · Reviews: 3
- Full record: [FND-087563](https://shrincs.review/findings/FND-087563/)

GRV-057581 substitutes an unscaled d=m+1 formula for TASK-082185's d=m+2 Kannan uSVP lattice and claims LLL solves m=62..65. In d=m+2, LLL fails across m=62..65 under GSA projection (-1.65 to -1.36 bits) and at m=62 under ADPS16; beta=45 crosses at m=63.

### What is happening

The substituted `d = m + 1` formula leaves the secret term `n^2/3` unscaled, making `delta0_req` drop as `m` grows and even giving a larger (`easier`) factor at `l = 0` (`1.1105`) than at `l = 9` (`1.0746`). On the task's actual `d = m + 2` Kannan uSVP lattice, LLL fails across all `m = 62..65` under the GSA projection margin (`-1.6455` to `-1.3608` bits) and fails at `m = 62` under ADPS16 (`-0.0671` bits). Under GSA projection, expected-norm `beta = 45` fails at `m = 62` (`-0.0438` bits, crossing near `beta = 47.3`) and passes at `m = 63` (`+0.0686` bits), while worst-case remains negative through `m = 65`.

### Why it matters

No defect in pinned `shrincsnet/bitcoin-dev` code is claimed (its test signer hashes 1024 bits for nonces). The discrepancy matters because the record gives the wrong BKZ blocksize curve and threshold for the specified `d = m + 2` uSVP lattice.

## FND-092859 — P-521 qubit tables leave one qubit unaccounted between 1894 and 1895

- Severity: **informational** · Reviews: 3
- Full record: [FND-092859](https://shrincs.review/findings/FND-092859/)

ePrint 2026/280 Tables 6-8: kept registers 1211 plus Legendre ancillas 682 plus one output qubit give 1894, not Table 8's 1895; the paper states no second extra register, so the 28 gap is 26+1+1 unexplained.

### What is happening

This is not about SHRINCS itself. The kept input and output registers, the Legendre ancillas and the one stated output qubit sum to 1894, not 1895. The same accounting reproduces Table 8 exactly for the other three curves. No second extra register is stated, so one qubit in the P-521 total is unaccounted for.

### Why it matters

Only as bookkeeping: records splitting 1895 as 1867 plus 28 cannot present that split as a register accounting. The estimate itself is unaffected at this precision.
