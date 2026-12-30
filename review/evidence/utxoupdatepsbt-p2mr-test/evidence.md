# Recorded evidence — Add utxoupdatepsbt test for confirmed P2MR input

Question: Should a functional test check that utxoupdatepsbt attaches witness_utxo to a confirmed P2MR input without a txindex?

## FND-338441 — No test runs utxoupdatepsbt on a confirmed P2MR input; dropping witness v2 in IsSegWitOutput passes all tests

- Severity: **informational** · Reviews: 2
- Full record: [FND-338441](https://shrincs.review/findings/FND-338441/)

At bitcoin-dev d8b78453 utxoupdatepsbt gives a confirmed P2MR input its witness_utxo through IsSegWitOutput, the route FND-147390 relies on. No pinned test reaches that branch: excluding witness v2, or every version, passes all tests run; an asserting repro fails under each.

### What is happening

No test reaches this step at all: the one test of utxoupdatepsbt uses unconfirmed inputs, which take
another route. If the node were changed to skip version 2, or every version, confirmed P2MR inputs would
stop getting the data and every pinned test would still pass.

### Why it matters

An earlier accepted finding relies on this step being the way a P2MR input gets that data. The code is
right today; the gap is that nothing would notice it breaking.
