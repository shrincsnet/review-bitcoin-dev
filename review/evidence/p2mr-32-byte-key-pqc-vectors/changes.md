# Changes and sources — Add 32-byte key test vectors to the P2MR post-quantum leaf tests

No existing 0xc2 script vector, hybrid vector, unit test or functional-tree leaf uses a 32-byte key. An implementation that treats these keys as BIP 340 keys, as tapscript does, would therefore pass every test while deviating from the specification. Add vectors that pin the specified behavior for 32-byte keys.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/feature_p2mr.py` | Adds 32-byte-key leaves and cases to the post-quantum leaf tests, so a wrong dispatch of such keys to BIP 340 Schnorr is caught. | [FND-337245](https://shrincs.review/findings/FND-337245/) |