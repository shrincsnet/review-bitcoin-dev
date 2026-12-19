# Changes and sources — Fix PARI ellsea early-abort claim and sign error in the a=-3 j-invariant test

One note claims PARI's ellsea(E,1) also checks the twist or a non-split condition, but positive tors checks only #E, and an E-side abort can hide a prime-order twist. Another note uses j = 6912/(b^2 - 4) with the wrong sign. That misclassifies P-521 and 7 of 12 small-CM curves. The correct form is j = 6912/(4 - b^2), testing whether 4 - 6912/j is a square.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Documents that positive tors in PARI's ellsea checks only #E (negative tors checks the twist) and that early-abort verdicts apply only to the same curve. | [FND-107444](https://shrincs.review/findings/FND-107444/) |
| `doc/p2mr-pqc.md` | States the correct a = -3 j-invariant, j = 6912/(4 - b^2), and the matching reachability test 4 - 6912*j^-1 being a square, noting that b = 0 gives j = 1728. | [FND-102550](https://shrincs.review/findings/FND-102550/) |