# Changes and sources — Correct P-521 group-order, embedding-degree and twist-leakage facts in comments

The comments misstate several verifiable facts. n-1 has a 391-bit prime factor, so Pocklington certifies n. The embedding degree has 2-adic valuation 1, not 3. The twist order carries 60.43 bits of small-factor leakage, not 5.13. LiftX returns only E_+b points, including for shared x such as x=4. Separate x-only twist queries leak 56.770933 bits, and the n+1 minimum over all 288 divisors is about 2^174.59. This PR fixes the comments and records the verified values.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment-only clarification that LiftX returns only main-curve points, so the twist group stays unreachable even for shared x-coordinates. | [FND-093169](https://shrincs.review/findings/FND-093169/) |