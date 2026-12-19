# Changes and sources — Correct field-arithmetic and circuit-cost statements in the P-521 notes

Four statements about field arithmetic and circuit costs are wrong or misattributed. The Brent-Kung end-around-carry row prices two generic adders instead of the paper's modulo 2^n-1 circuit. The Decaf448 exponent weight is 445, not 225. The cube roots of unity live in F_p field arithmetic, not in scalar splitting. The RNS note names the wrong coauthors.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Clarifies that Carry is classical limb carry propagation, not the modulo 2^n-1 wrap-around adder circuit whose gate counts appear in resource estimates. | [FND-097685](https://shrincs.review/findings/FND-097685/) |
| `doc/p2mr-pqc.md` | States that the verifier uses no endomorphism, and that cube roots of unity act in base-field arithmetic (one multiplication on x) while scalar splitting uses a separate eigenvalue modulo the group order. | [FND-097985](https://shrincs.review/findings/FND-097985/) |