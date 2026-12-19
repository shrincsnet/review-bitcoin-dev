# Changes and sources — Fix misprinted P-521 constants in n-1, order and seed records

Several records print values that do not match their own definitions: 789816 for 790328, a wrong d_all, a composite P391 in where_it_broke, a mistyped order and p-n, a decimal p mod n with one wrong digit, and a seed row at index 740. The fix replaces each with the exact recomputed value. Conclusions and cost figures are unaffected.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment-only note giving p - n and the digit count of the order, so external records quoting these values can be checked against the source. | [FND-102147](https://shrincs.review/findings/FND-102147/) |