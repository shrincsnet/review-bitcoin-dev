# Changes and sources — Correct P-521 probability, percentile and ceiling figures in docs

Several quoted numbers are wrong or overclaimed. The Sato-Tate percentile is 15.94 rather than 84. The prime-conditioned twist-cofactor rank is about 80.2 rather than 77.7. The Dickman median fraction should be e^-1/2. The smoothness probability and the k <= 10^6 ceiling use incorrect local factors. A probability estimate is also presented as a uniqueness proof. This PR substitutes the exact values and qualifies the model assumptions.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a Limits note that the P-521 seed is not claimed to be unique, since a probability estimate under a random model is not a proof for the real hash function. | [FND-103625](https://shrincs.review/findings/FND-103625/) |