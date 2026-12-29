# Changes and sources — Reject compact scripts whose decompression fails

The compact script deserializer ignores the false return from DecompressScript. A 0x04/0x05 payload with an off-curve x-coordinate therefore loads as an empty, anyone-can-spend scriptPubKey. The deserializer should throw, or substitute an unspendable script, and add a regression test.

| File | Reason | Findings |
| --- | --- | --- |
| `src/compressor.h` | Check the result of DecompressScript and throw on failure instead of silently leaving an empty, spendable script. | [FND-128036](https://shrincs.review/findings/FND-128036/) |