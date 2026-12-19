# Recorded evidence — Fix KeyAgg multiplication-savings claim for repeated second keys

Question: Should the KeyAgg savings claim account for how many times the second distinct key appears in the list?

## FND-104749 — Repeated second-distinct keys invalidate GRV-069447's one-mult and 1/u KeyAgg savings

- Severity: **informational** · Reviews: 2
- Full record: [FND-104749](https://shrincs.review/findings/FND-104749/)

GRV-069447 claims BIP-327's a=1 rule saves exactly one scalar mult (1/u of a u-key list) whenever a distinct second key exists (also writing 1/10 = 11%). Because BIP-327 KeyAggCoeff assigns a=1 to every occurrence of pk2, m copies of pk2 save m mults (m/u, up to (u-1)/u).

### What is happening

That holds only when the second distinct key appears once in the list. Under the standard key-aggregation coefficient rule, the second distinct key is matched by value across the entire key list, so every entry equal to that key receives coefficient one, not just a single slot. If the second distinct key appears with multiplicity m in a list of length u (for example, two copies in a three-key list), aggregation skips m scalar multiplications — a fraction m over u, up to (u minus one) over u — rather than one multiplication and one over u. In addition, one over ten is ten percent, not eleven percent.

### Why it matters

This is an informational discrepancy in a recorded research note. Treating savings as always one multiplication and one over u misstates how repeated keys behave under the standard aggregation rule. Pinned node code is unaffected.
