# Reproduction — Fix wallet transaction sizing and discarded-group accounting in spend.cpp

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/wallet/spend.cpp`
- `src/wallet/test/spend_tests.cpp`

## Cited source locations

- `src/policy/policy.h:38` (`MAX_STANDARD_TX_WEIGHT`) — FND-123469
- `src/policy/policy.h:76-78` (`DEFAULT_ANCESTOR_LIMIT`) — FND-123471

## Suggested fix for FND-123469

Add `GetSizeOfCompactSize(vecSend.size() + 1) - GetSizeOfCompactSize(vecSend.size())` bytes to `change_output_size` (line `1138`) before computing `m_change_fee` (line `1182`), or allow bounded change reduction at line `1347`.

## Suggested fix for FND-123471

Guard `src/wallet/spend.cpp` line `675` with `if (!accepted && !positive_only)` so discarded groups are recorded only once from `spk_to_groups_map`.
