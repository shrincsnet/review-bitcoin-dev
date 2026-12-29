# Reproduction — Add input validation to P2MR test-framework key and script helpers

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/test_framework/p2mr.py`
- `test/functional/test_framework/p2mr_helper_checks.py`

## Cited source locations

- `test/functional/test_framework/p2mr.py:179-183` (`p2mr_tripwire_script with no key length check`) — FND-270880
- `test/functional/test_framework/p2mr.py:115-131` (`sibling helpers assert the 66-byte P-521 key size`) — FND-270880
- `src/script/p2mr.cpp:25-32` (`GetP2MRTripwireScript asserts 66-byte key`) — FND-270880
- `src/script/interpreter.cpp:395-455` (`unknown ECC key sizes skip signature verification`) — FND-270880
- `test/functional/test_framework/p2mr.py:110-131` — FND-274659
- `doc/p2mr-pqc.md:79-91` — FND-274659
- `src/script/interpreter.h:288-295` — FND-274659
- `src/script/interpreter.cpp:395-412` — FND-274659
- `src/script/interpreter.cpp:435-443` — FND-274659
- `test/functional/feature_p2mr.py:201-221` — FND-274659
- `test/functional/test_framework/crypto/p521.py:75-90` — FND-274659
- `test/functional/test_framework/crypto/shrincs.py:1656-1665` — FND-274659
- `test/functional/test_framework/p2mr.py:179-183` (`p2mr_tripwire_script`) — FND-279786
- `test/functional/test_framework/p2mr.py:120-131` (`sibling encoders asserting P-521 key length`) — FND-279786
- `test/functional/test_framework/script.py:440-459` (`CScript coercion of int and bytes`) — FND-279786
- `doc/p2mr-pqc.md:184-194` (`The Tripwire`) — FND-279786
- `test/functional/test_framework/p2mr.py:65-67` — FND-275096
- `test/functional/test_framework/p2mr.py:70-74` — FND-275096
- `test/functional/test_framework/script.py:863-900` — FND-275096
- `test/functional/test_framework/script.py:853-856` — FND-275096
- `src/script/interpreter.cpp:2263-2285` — FND-275096
- `src/script/interpreter.h:253-262` — FND-275096
- `doc/p2mr-pqc.md:52-65` — FND-275096

## Suggested fix for FND-270880

Assert the 66-byte P-521 key size at the start of the helper, as
the neighbouring helpers and the node builder already do, so a
wrong-length key fails at construction instead of silently
building a different output.

## Suggested fix for FND-274659

Assert that len(p521_pubkey) is p521.PUBKEY_SIZE and that len(shrincs_key.pubkey) is 48 in pqc_hybrid_pubkey, matching its sibling hybrid encoders.

## Suggested fix for FND-279786

Assert in p2mr_tripwire_script that the key is bytes of length 66, as
the neighbouring helpers already assert for the same argument, before
building the leaf script.

## Suggested fix for FND-275096

Add the even-version assertion to p2mr_control_block (and p2mr_sighash), or reject odd versions when a leaf record is constructed, so an odd version cannot be emitted unchanged.
