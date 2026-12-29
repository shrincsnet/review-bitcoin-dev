# Changes and sources — Add tests for Tripwire mempool eviction and the ECC-leaf predicate

Add functional cases for eviction on re-trip. They cover a spend accepted while the Tripwire was undone, a reorg onto a heavier tripped branch with pending ECC spends and a descendant, and a mixed 0xc4/0xc2 tx or one with two 0xc4 inputs. Add negative assertions to the may_spend_ecc_leaf unit test so that standard P2WPKH and Taproot spends are not treated as ECC leaves.

| File | Reason | Findings |
| --- | --- | --- |
| `src/test/p2mr_tests.cpp` | Add negative assertions for 33-byte pubkeys, 0xc0/0xc1 control blocks and leaf version 0xc7, so a not-PQC check in place of an is-ECC check fails. | [FND-132894](https://shrincs.review/findings/FND-132894/) |
| `src/test/p2mr_tests.cpp` | Add a predicate test for transactions mixing 0xc4 and 0xc2 inputs in both orders and with two 0xc4 inputs. | [FND-173719](https://shrincs.review/findings/FND-173719/) |