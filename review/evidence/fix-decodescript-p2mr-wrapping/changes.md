# Changes and sources — Stop decodescript from emitting unspendable wrapper addresses for P2MR leaf scripts

decodescript already refuses to wrap WITNESS_V2_P2MR scriptPubKeys and Tapscript opcodes. It still labels the five canonical 0xc2/0xc4 single-key leaf scripts as NONSTANDARD and emits wrapper addresses that can never be spent. The PR makes can_wrap reject these scripts and adds RPC tests.

| File | Reason | Findings |
| --- | --- | --- |
| `src/rpc/rawtransaction.cpp` | Detect a single P2MR-sized key push plus OP_CHECKSIG/OP_CHECKSIGVERIFY and refuse to wrap it, so no unspendable p2sh/segwit/p2sh-segwit addresses are returned. | [FND-096108](https://shrincs.review/findings/FND-096108/) |
| `test/functional/rpc_decodescript.py` | Add coverage for all five canonical P2MR leaf key sizes and confirm ordinary ECDSA scripts are still wrapped. | [FND-096108](https://shrincs.review/findings/FND-096108/) |