# Recorded evidence — Only skip the last output group under avoid-partial-spends when it is actually partial

Question: Should GroupOutputs drop the final group only when it holds fewer than OUTPUT_GROUP_MAX_ENTRIES coins, rather than whenever there is more than one group?

## FND-332391 — GroupOutputs skips a full final 100-coin group at exact multiples under avoid-partial-spends

- Severity: **low** · Reviews: 2
- Full record: [FND-332391](https://shrincs.review/findings/FND-332391/)

src/wallet/spend.cpp line 666 skips the last OutputGroup when groups.size()>1 and include_partial_groups is false without checking partiality. When UTXOs to one script number a multiple of 100, the final full group is dropped; with spendzeroconfchange=0 only the first group is selectable.

### What is happening

This finding is about the SHRINCSNET bitcoin-dev wallet, not the SHRINCS scheme itself. The filter branch at src/wallet/spend.cpp line 666 skips the last group whenever more than one group exists and include_partial_groups is false, without checking whether that group is partial. When one script's coin count is an exact multiple of 100, the grouping loop ends with a full 100-entry group as the last group, and the branch discards it as though partial. This affects every script type, including P2MR in OutputType::UNKNOWN.

### Why it matters

A wallet with 200 confirmed UTXOs paying one script, avoid_partial_spends enabled and spendzeroconfchange disabled gets two full groups of 100, but only the first enters the selection filters. A target above the first group's value fails with insufficient funds although the remaining confirmed coins cover it. No funds are lost, and default settings add later filters that include partial groups.
