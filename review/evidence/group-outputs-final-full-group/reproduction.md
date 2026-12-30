# Reproduction — Only skip the last output group under avoid-partial-spends when it is actually partial

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/spend.cpp`
- `src/wallet/test/spend_tests.cpp`

## Cited source locations

- `src/wallet/spend.cpp:46-46` — FND-332391
- `src/wallet/spend.cpp:602-681` — FND-332391
- `src/wallet/coinselection.h:211-217` — FND-332391
- `src/addresstype.cpp:94-99` — FND-332391

## Suggested fix for FND-332391

In src/wallet/spend.cpp line 666, skip the last group only when it is actually partial, such as when its entry count is below OUTPUT_GROUP_MAX_ENTRIES, instead of whenever groups.size() is greater than one.
