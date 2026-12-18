# Changes and sources — Fix field-multiplication reduction and Karatsuba bias comments

The comments claim a single Mersenne fold of p^2 + k*p*2^m yields p in all 2080 cases. In fact only 520 cases need one fold, and 1560 need two. They also headline the 5*(2^58-1) bias alongside a=b=p, where every limb column is non-negative and K=0. The edit corrects the comments and adds a test for these cases.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Document that Reduce performs one fold and leaves a partially reduced value, with no sign bias for any operands, so the archived Karatsuba bounds do not apply to this code. | [FND-092139](https://shrincs.review/findings/FND-092139/) |