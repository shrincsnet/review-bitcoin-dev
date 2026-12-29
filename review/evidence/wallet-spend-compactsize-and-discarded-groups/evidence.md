# Recorded evidence — Fix wallet transaction sizing and discarded-group accounting in spend.cpp

Question: Should CreateTransactionInternal account for the output-count CompactSize growth when change is added, and should GroupOutputs stop double-recording rejected groups?

## FND-123469 — CreateTransactionInternal underestimates vout CompactSize at 252 recipients plus change

- Severity: **low** · Reviews: 3
- Full record: [FND-123469](https://shrincs.review/findings/FND-123469/)

In shrincsnet/bitcoin-dev, CreateTransactionInternal sizes tx_noinputs_size with GetSizeOfCompactSize(vecSend.size()) before inserting change. At 252 recipients plus change (253 outputs, CompactSize 1 to 3 B), fee_needed exceeds current_fee by 1-2 vB and triggers STR_INTERNAL_BUG.

### What is happening

This is unmodified upstream Bitcoin Core v32.1 code, not P2MR-specific. With `252` recipients (`43` B each) plus change (`253` outputs), output-count `CompactSize` grows from `1` to `3` bytes (`src/serialize.h:291-297`). `SelectionResult::GetChange` (`src/wallet/coinselection.cpp:1043-1060`) omits those `2` bytes.

From `tx_noinputs_size = 10,847` vB:
- **1× P2WPKH `272` WU + `31` B change:** `10,946` est vs `10,948` actual (`+2` vB).
- **2× low-R P2WPKH `271` WU + `31` B change:** `11,014` est vs `11,015` actual (`+1` vB).

Line `1347` never reduces change, so at `1,000` sat/kvB or any integer sat/vB `>= 1`, line `1398` returns `STR_INTERNAL_BUG("Fee needed > fee paid")`.

### Why it matters

Low: fails closed with zero fund loss. It does **not** trigger with `m_subtract_fee_outputs` (`SFFO`, line `1357`), zero change (`vout.size() == 252`), normal 1-input P2PKH (line `97` adds `1` WU, giving `0` vB deficit), feerate `0`, or absorbing `EvaluateFeeUp` rounding.

## FND-123471 — GroupOutputs double-counts rejected positive groups under m_avoid_partial_spends

- Severity: **low** · Reviews: 4
- Full record: [FND-123471](https://shrincs.review/findings/FND-123471/)

In shrincsnet/bitcoin-dev, GroupOutputs appends rejected positive-effective-value groups to ret_discarded_groups twice under m_avoid_partial_spends, causing AutomaticCoinSelection to double-subtract total_discarded and spuriously fail with Insufficient funds or a long-chain error.

### What is happening

This is unmodified upstream Bitcoin Core v32.1 wallet code, not a P2MR-specific bug. Lines `643-648` insert positive-effective-value outputs into both `spk_to_positive_groups_map` and `spk_to_groups_map`, and lines `680-681` run `push_output_groups` on both. Line `675` pushes every rejected group into `ret_discarded_groups` without checking `!positive_only`, so rejected positive groups are counted twice.

With `1.0 BTC` confirmed, `0.6 BTC` unconfirmed change (`1,000` sat fee), target `0.5 BTC`, and `-avoidpartialspends=1`, `total_discarded` becomes `1.19998 BTC` instead of `0.59999 BTC`, dropping `total_amount` to `0.40002 BTC < 0.5 BTC`. Under default `-spendzeroconfchange=1` and `-walletrejectlongchains=1` with `ancestors=25`, that triggers a false mempool-chain error (lines `941-942`); with `include_unsafe=true` and `-spendzeroconfchange=0`, it triggers `Insufficient funds` (line `1242`).

### Why it matters

Yes, mildly (`low`): wallets using `-avoidpartialspends=1` or `avoid_reuse=true` falsely reject spendable transactions, including confirmed partial-tail groups under `-spendzeroconfchange=0` (lines `666-668`; default settings accept partial tails at line `910`). Without `m_avoid_partial_spends`, selection falls back to the ungrouped attempt (lines `1468-1493`). No funds are lost.
