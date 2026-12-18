# Changes and sources — Correct quantum resource estimate figures for P-521 in the PQC doc

Several figures in the quantum-attack section are mis-derived. The Litinski fast-block formula is 2n+sqrt(8n)+1. Known-order Ekera costs about m + ceil(m/s) + pad additions (652 at s=4), not the unknown-order 783. The 600 s ratio should be 16.45x per run or 23.93x run-weighted, not 17.2x. The Ekera Thm 2 B_Delta minima are 192,327 and 4,010.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a short note with the correct Litinski formula, known-order addition count and per-run versus full-work Toffoli ratios, since the doc had no such section to correct. | [FND-097983](https://shrincs.review/findings/FND-097983/) · [FND-098106](https://shrincs.review/findings/FND-098106/) · [FND-098435](https://shrincs.review/findings/FND-098435/) |