# Changes and sources — Fix curve-count and seed-search estimates in the P-521 j-invariant notes

The estimate of prime-order and twin-prime twist curves omits elliptic-curve local factors and double-counts twist pairs. The targeted-j claim of 2^520 SHA-1 work ignores that a 160-bit seed caps the search at 2^160. The singular-seed probability is quoted as 2^-519 in the summary but is 2^-520 in the body, and the follow-up wrongly groups zero with the singular coefficients.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Records the corrected curve-count densities, the 2^160 seed-space bound and the 2^-520 singular probability next to the P-521 description. | [FND-105333](https://shrincs.review/findings/FND-105333/) · [FND-105316](https://shrincs.review/findings/FND-105316/) · [FND-105322](https://shrincs.review/findings/FND-105322/) |