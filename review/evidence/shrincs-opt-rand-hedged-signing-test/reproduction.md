# Reproduction — Add a stateless SHRINCS test that signs with 16-byte opt_rand

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `test/functional/feature_p2mr.py`
- `test/functional/test_framework/p2mr.py`

## Cited source locations

- `test/functional/test_framework/p2mr.py:87-95` — FND-339772
- `test/functional/test_framework/p2mr.py:134-159` — FND-339772
- `test/functional/test_framework/crypto/shrincs.py:539-557` — FND-339772
- `test/functional/test_framework/crypto/shrincs.py:1528-1568` — FND-339772
- `test/functional/test_framework/crypto/shrincs.py:1725-1753` — FND-339772
- `test/functional/feature_p2mr.py:279-283` — FND-339772
- `test/functional/feature_p2mr.py:306-374` — FND-339772
- `src/test/shrincs_tests.cpp:19-38` — FND-339772
- `src/test/data/shrincs_vectors.json:55-72` — FND-339772
- `contrib/p2mr/demo.py:103-109` — FND-339772
- `bip-XXXX.md:1080-1098` — FND-339772
- `bip-XXXX.md:2836-2865` — FND-339772
- `bip-XXXX.md:3148-3155` — FND-339772

## Suggested fix for FND-339772

Add a stateless test that signs with a 16-byte opt_rand, verifies the result, and asserts the signature differs from the deterministic one and from a second distinct 16-byte opt_rand; an exact fixed vector could pin R.
