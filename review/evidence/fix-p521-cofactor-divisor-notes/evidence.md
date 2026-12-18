# Recorded evidence — Correct the P-521 n-1 and n+1 divisor and Cheon-cost notes

Question: Should the P-521 order notes record the full known divisors of n+1 and n-1 and the Cheon costs derived from them, instead of the smaller divisors currently quoted?

## FND-093907 — The n+1 Cheon value 2^256.09 omits a known 25-bit divisor

- Severity: **informational** · Reviews: 2
- Full record: [FND-093907](https://shrincs.review/findings/FND-093907/)

Independent python3 -I: (n+1)%450=0 and (n+1)%22193543=0; 22193543 is prime. d=9987094350. Cheon log2(sqrt(n/d)+sqrt(d)) is 256.09 for d=450 and 243.89 for the known d. GRV-062360 stopped at 1e5 and called 256.09 exact. Blob bb13073c MATCH.

### What is happening

This finding is about a merged 521-bit curve-order record, not the hash-based signature scheme. Order plus one is also divisible by the 25-bit prime 22193543, which sits above the one-hundred-thousand cutoff. The known divisor is 450 times that prime, 9987094350. The same square-root formula then gives two to the 243.89, twelve bits below 256.09. The leftover cofactor is 488 bits, not 513.

### Why it matters

Named order bytes are unchanged. A reader would treat 256.09 as the exact published-curve Cheon figure. The two-to-the-220 barrier still needs a divisor of about 81 bits, which this 34-bit divisor does not meet.

## FND-094392 — P-521 n+1 has exact divisors up to 2^33.22 in [2^32, 2^64], refuting the claimed 2^256.1 Cheon bound

- Severity: **informational** · Reviews: 3
- Full record: [FND-094392](https://shrincs.review/findings/FND-094392/)

Confirmed misalignment on GRV-062508: P-521 n+1 = 450 * 22,193,543 * q_75 * q_145 * q_270 has two exact divisors in [2^32, 2^64] (4,993,547,175 and 9,987,094,350 = 2^33.22), giving Cheon cost 2^243.89 at D=2^64 and 2^244.68 at D=2^32 (d=3,329,031,450), not 2^256.1 from d=450.

### What is happening

This is an analytical discrepancy in a recorded note, not a defect in P-521 or the node. P-521's n + 1 is also divisible by the 25-bit prime 22,193,543, producing two exact divisors strictly inside [2^32, 2^64] (4,993,547,175 at 2^32.22 and 9,987,094,350 at 2^33.22) and a largest divisor below 2^32 of 3,329,031,450 (2^31.63). Those divisors lower the realized P-521 n + 1 Cheon cost to 2^244.68 under a 2^32 budget and 2^243.89 under a 2^64 budget — 11.41 to 12.20 bits below 2^256.1.

### Why it matters

Readers comparing P-521 and Decaf448 under equal auxiliary-input budgets are told P-521's n + 1 cannot realize any divisor above 450, overstating its realized Cheon cost by more than 11 bits. Security remains far above 128 bits and deployed P-521 Schnorr exposes no auxiliary-input oracle.

## FND-094988 — Quoted Cheon <2^200 windows fail at both closed endpoints

- Severity: **informational** · Reviews: 3
- Full record: [FND-094988](https://shrincs.review/findings/FND-094988/)

Independent Decimal and integer search, no Cheon run: sqrt-form fails at d=2^121 and d=2^400 for P-521 and at d=2^46 and d=2^400 for Decaf448. First holds are 2^121+1 and 2^46+1. d_max MATCH GRV-061171. Floors 131.25/112.50 MATCH. Blob bb13073c MATCH.

### What is happening

This finding is about a merged 521-bit versus 446-bit cost-window record, not the hash-based signature scheme. At every quoted closed endpoint the cost strictly exceeds the two-hundred-bit bound, so those closed intervals are not the set where the inequality holds. The first square-root integers that work are one above each quoted lower power of two. The last integers that work sit a positive distance below two-to-the-four-hundred. Four-decimal logarithms of the true bounds round to the quoted labels, and the two optimal floors match.

### Why it matters

A reader who treats the closed power-of-two intervals as exact holding sets includes divisors where the bound fails. Named curve bytes are unchanged. Ordinary Diffie-Hellman still does not hand out the auxiliary input. The 279-bit versus 354-bit width comparison as a difference of exponents is unchanged at four decimals.

## FND-095024 — Exact P-521 vs Decaf448 Pollard-rho gap residual is 5.485469e-68 bits, not 1.070655e-67

- Severity: **informational** · Reviews: 3
- Full record: [FND-095024](https://shrincs.review/findings/FND-095024/)

GRV-063080 reports the exact Pollard-rho bit-security gap 0.5*log2(n/l) between P-521 and Decaf448 as 37.5 + 1.070655e-67 bits. Exact 200-digit Decimal arithmetic gives eps_n=1.382585e-79, eps_l=1.097094e-67, and residual (eps_l-eps_n)/2 = 5.485469e-68 bits (1.95x smaller).

### What is happening

All three high-precision residual figures are wrong by roughly a factor of two. High-precision arithmetic on the exact group orders gives `521 - log2(n) = 1.382585e-79` and `446 - log2(l) = 1.097094e-67`, yielding an exact Pollard-rho gap of `37.5 + 5.485469e-68` bits. The published residual `1.070655e-67` is `1.9518` times too large.

### Why it matters

The practical `37.5`-bit gap between P-521 and Decaf448 is unchanged, and neither curve nor node implementation is affected. However, presenting an erroneous value as an exact 100-digit result introduces a factual arithmetic error into the research record.

## FND-095899 — The n-1 Cheon oracle gap is 65.2 bits, not 9.8, once known cofactor factors are included

- Severity: **informational** · Reviews: 3
- Full record: [FND-095899](https://shrincs.review/findings/FND-095899/)

Independent stdlib: d=790328 column MATCH 9.8 bits / 2^250.70. Known 1458105463 and 1647781915921980690468599 also divide n-1; product gives 65.24 bits / 2^195.26. Leftover 391 bits. No-oracle Schnorr stands. No Cheon, no ECM.

### What is happening

This is not about the hash-based signature scheme. The 9.8-bit subtraction itself is correct for divisor 790328. Exact division of the published group order minus one also vanishes at 1458105463 and at 1647781915921980690468599, integers already on file against earlier tables. Their product with 790328 divides n-1 and cuts the square-root cost by 65.24 bits to 195.26, not 250.70. The leftover cofactor is 391 bits. The no-oracle conclusion for ordinary signatures is untouched.

### Why it matters

The reusable 9.8-bit / 250.70-bit column is the difference of the smooth 790328 only. Later work that treats 250.70 as the best named n-1 oracle cost is scoring an incomplete divisor.
