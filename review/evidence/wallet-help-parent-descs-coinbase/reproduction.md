# Reproduction — Document parent_descs for received outputs including watched coinbases

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/rpc/transactions.cpp`

## Cited source locations

- `src/test/data/p2mr_script_vectors.json:5-5` — FND-334841
- `src/addresstype.cpp:94-99` — FND-334841
- `src/script/descriptor.cpp:1164-1197` — FND-334841
- `src/addresstype.cpp:93-98` — FND-334841
- `src/script/descriptor.cpp:1101-1134` — FND-334841
- `test/functional/feature_p2mr.py:490-493` — FND-334841

## Suggested fix for FND-334841

Describe the field for received outputs, including coinbases. Test both categories with fixed `addr()` and `raw()` imports and compare each array with the normalized descriptor.
