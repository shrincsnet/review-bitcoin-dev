# Recorded evidence — Apply the dust check when importing mempool fee deltas

Question: Should LoadMempool refuse fee deltas that would give a zero-fee ephemeral-dust parent a positive modified fee, as prioritisetransaction does?

## FND-134880 — importmempool can give an in-mempool 0-fee ephemeral-dust parent a positive modified fee

- Severity: **low** · Reviews: 3
- Full record: [FND-134880](https://shrincs.review/findings/FND-134880/)

With apply_fee_delta_priority=true, importmempool calls pool.PrioritiseTransaction (mempool_persist.cpp:99-102, 125-132) without the prioritisetransaction dust check, so an in-mempool 0-fee ephemeral-dust parent gets a positive modified fee and can be mined without its dust-spending child.

### What is happening

This finding concerns the node's ephemeral-dust mempool policy, not the SHRINCS verifier. A zero-fee transaction with one dust output is admitted only while its fee stays zero, so it is never mined alone. `importmempool` can apply a fee delta to such a transaction already in the mempool: the modified fee rises above zero and, since acceptance returns early for a transaction already present, the zero-fee check never re-runs.

### Why it matters

The modified fee feeds block assembly, which selects by fee rate and never looks at dust. A dust parent whose modified fee rate clears the block minimum can be included without the child that spends its dust, leaving dust in the UTXO set. Reaching this needs an operator to run `importmempool` with a crafted file and the option enabled, but it breaks a rule the RPC and its test enforce.
