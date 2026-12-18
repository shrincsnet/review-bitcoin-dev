# Changes and sources — Cite SEC 2 section 2.6.1 (secp521r1) instead of 2.5.1 for P-521

The P-521 parameters match the standards bit for bit, but three references cite the secp384r1 section. This PR fixes the citations and notes that FIPS 186-5 delegates the curve tables to SP 800-186.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Comment now names SEC 2 v2.0 section 2.6.1 and NIST SP 800-186 section 3.2.1.5 as the sources of the P-521 parameters. | [FND-090459](https://shrincs.review/findings/FND-090459/) |
| `test/functional/test_framework/crypto/p521.py` | Comment now names SEC 2 v2.0 section 2.6.1 and NIST SP 800-186 section 3.2.1.5, matching the C++ source. | [FND-090459](https://shrincs.review/findings/FND-090459/) |