# Changes and sources — Fill P2MR script and hybrid vector gaps (scriptSig, invalid keys, state counters, large leaf)

Several consensus-relevant behaviors can currently be broken without any P2MR test failing. Add vector rows and assertions covering each, so other implementations can rely on the vector files.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/gen_hybrid_secp256k1_vectors.py` | Assert that the PQC rows carry distinct, sequential shrincs_state_ctr values (0, 1, 2, 3) before the vector file is written; output is unchanged. | [FND-334606](https://shrincs.review/findings/FND-334606/) |