# Changes and sources — Add utxoupdatepsbt test for confirmed P2MR input

Excluding witness v2 in IsSegWitOutput passes every current test. Add a test that confirms a P2MR output on a node without txindex and checks utxoupdatepsbt attaches it.

| File | Reason | Findings |
| --- | --- | --- |
| `test/functional/rpc_utxoupdatepsbt_p2mr.py` | New functional test that confirms a witness v2 output on a node without a transaction index and asserts utxoupdatepsbt attaches witness_utxo, so dropping witness v2 from the segwit output check is caught. | [FND-338441](https://shrincs.review/findings/FND-338441/) |