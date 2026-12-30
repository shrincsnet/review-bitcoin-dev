# Changes and sources — Cap anti-fee-sniping height below the 500,000,000 locktime threshold

A custom signet reaching height 500,000,000 would abort default transaction creation on an assert. Cap the automatically assigned height and add boundary tests.

| File | Reason | Findings |
| --- | --- | --- |
| `src/wallet/spend.cpp` | Cap the height used for the automatic nLockTime at 499,999,999 so the later sanity assertion can no longer fire on very high tips. | [FND-337910](https://shrincs.review/findings/FND-337910/) |