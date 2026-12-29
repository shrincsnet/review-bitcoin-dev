# Reproduction — Add leaf-version, counter-exhaustion and hybrid-size boundary cases to the P2MR functional test

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`

## Cited source locations

- `test/functional/feature_p2mr.py:211-266` (`make_tree constructs the 40-leaf tree`) — FND-288057
- `test/functional/feature_p2mr.py:467-469` (`The only two undefined-version cases`) — FND-288057
- `src/script/interpreter.cpp:2242-2296` (`Annex handling, masked leaf commitment and unknown-version success`) — FND-288057
- `test/functional/feature_p2mr.py:201-207` (`make_keys: shrincs1 and shrincs3 unbalanced depth=60, shrincs2 balanced=True depth=5`) — FND-292767
- `test/functional/feature_p2mr.py:268-395` (`make_cases: the 19 stateful shrincs2 signings (shrincs(s2), hybrid(), s2.sign, hybrid_parts) and 2 e`) — FND-292767
- `test/functional/feature_p2mr.py:500-530` (`test_cases spends each case once; invalid cases reuse the transaction, so each stack function signs `) — FND-292767
- `test/functional/test_framework/p2mr.py:77-94` (`ShrincsKey: counter starts at 0, non-stateless sign passes and increments it, stateless=True passes `) — FND-292767
- `test/functional/test_framework/crypto/shrincs.py:1706-1723` (`shrincs_sf_leaf_select: balanced tree admits state_ctr below 2**tree_depth, otherwise returns None; `) — FND-292767
- `test/functional/test_framework/crypto/shrincs.py:1786-1792` (`shrincs_sign: no selected leaf means the stateless signing path`) — FND-292767
- `test/functional/feature_p2mr.py:201-345` (`hybrid key construction and hybrid spend cases`) — FND-294464
- `doc/p2mr-pqc.md:110-135` (`documented signature size ranges`) — FND-294464
- `src/script/interpreter.cpp:1884-1942` (`IsShrincsSignatureSize and hybrid size subtraction`) — FND-294464

## Suggested fix for FND-288057

Add leaves for all three versions and matching matrix cases with the same Merkle-commitment and policy expectations used for `0xc0` and `0xc6`. In particular, include a `0x51` control case and a separate annex case so that a reader can see that the annex tag belongs to the last witness element, not to the control byte.

## Suggested fix for FND-292767

Add a case that signs at counter 31 and then at counter 32 and checks that the first signature is stateful and the second is the larger stateless form, or assert the final counter so crossing the boundary cannot happen unnoticed.

## Suggested fix for FND-294464

Add one hybrid key whose SHRINCS part can sign at the minimum size, for example a balanced depth-1 or unbalanced key at its first leaf, and spend it with the resulting 681-byte signature. A matching 680-byte rejection case would pin both sides of the boundary.
