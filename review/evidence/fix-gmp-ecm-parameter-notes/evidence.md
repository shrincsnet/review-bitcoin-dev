# Recorded evidence — Fix GMP-ECM parametrization and replay commands in the factoring notes

Question: Should the GMP-ECM notes name the correct curve constructions and give fully specified replay commands?

## FND-105371 — GMP-ECM -param 1 and -param 3 batch curves lack the claimed Z/12Z and Z/2xZ/8Z torsion

- Severity: **informational** · Reviews: 3
- Full record: [FND-105371](https://shrincs.review/findings/FND-105371/)

A merged research note claims GMP-ECM -param 1 and -param 3 produce Z/12Z and Z/2xZ/8Z torsion curves forcing 12 or 16 to divide #E(F_q) for all good primes q >= 5. In GMP-ECM they are batch Montgomery curves with d = sigma^2/2^64 and d = sigma/2^32; sigma = 2 has #E(F_5) = 8 for both.

### What is happening

This finding is about a merged research note on ECM curve parameterizations, not about SHRINCS or the P-521 verifier. The note assumed its premise without checking GMP-ECM, and the premise is false. In GMP-ECM 7.0, -param 1 and -param 3 are batch Montgomery curves defined by d = sigma^2 / 2^64 and d = sigma / 2^32, not Z/12Z or Z/2Z x Z/8Z torsion families. For valid sigma = 2, both curves have good reduction modulo 5 with group order 8, which is divisible by neither 12 nor 16, and their rational torsion orders divide 4.

### Why it matters

No consensus rule or P-521 code path is affected. However, the note records a false divisibility guarantee for GMP-ECM -param 1 and -param 3 that overstates stage-1 smoothness efficiency when modeling ECM runs against P-521's n - 1 residual.

## FND-106503 — GMP-ECM -sigma repeats one curve under -c instead of stepping s0+i and replay omits B2

- Severity: **informational** · Reviews: 3
- Full record: [FND-106503](https://shrincs.review/findings/FND-106503/)

GRV-070871 claims GMP-ECM 7.0.6 -sigma s0 -c N steps s0+i across 11,000 curves and gives replay 'ecm -c 11000 -sigma 12345 3000000'. Live GMP-ECM 7.0.6 runs on P-521 R_471 repeat sigma=0:12345 on every -c run, and omitting B2 runs B2=5,706,890,290 (Dickson(6)) instead of 300,000,000.

### What is happening

This finding is about a merged research note rather than SHRINCS or deployed P-521 code. Running GMP-ECM 7.0.6 directly on P-521's 471-bit cofactor R_471 disproves both claims. On CPU, a supplied -sigma value is reused unchanged on every -c run, so ecm -c 11000 -sigma 12345 repeats sigma = 0:12345 for all 11,000 runs instead of testing 11,000 distinct curves (the same repetition occurs with -param 1). Furthermore, omitting B2 causes GMP-ECM 7.0.6 to auto-select B2 = 5,706,890,290 with polynomial Dickson(6) rather than B2 = 300,000,000 with Dickson(3).

### Why it matters

SHRINCS and deployed P-521 code are unaffected. However, an operator following the note's replay command would test only one curve repeatedly with a 19x larger stage-2 bound, invalidating any 11,000-curve audit claim.
