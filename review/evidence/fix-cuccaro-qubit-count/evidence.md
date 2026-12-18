# Recorded evidence — Correct the cyclic-shift incrementer qubit count in the P-521 resource estimate

Question: Should the ripple-carry cyclic-shift point be priced at 2,085 qubits rather than 1,565, accounting for the incrementer's n-1 ancillas?

## FND-097829 — The Cuccaro 1,565-qubit point omits the incrementer's n-1 ancillas

- Severity: **informational** · Reviews: 2
- Full record: [FND-097829](https://shrincs.review/findings/FND-097829/)

Merged write-up prices in-place cyclic-shift at 1,565 qubits (two extra). Cited fold of the same end-around step uses 522 extra qubits (520 incrementer ancillas). That budget is 2,085 qubits, the next table point. Slope -522 is n^2/(n-1) between 4n^2 at 3n+2 and 3n^2 at 3n+(n+1).

### What is happening

This is not about the hash-based signature scheme. The 1,565-qubit count is three 521-bit registers plus two extra bits, the adder's workspace, not the incrementer that folds the outgoing carry under 2^521=1. The cited fold charges 520 clean ancillas for a prefix-AND increment by that carry, plus the leftover carry. Those 522 extra qubits on the same three registers land at 2,085 qubits, the write-up's second point. The listed slope is n^2/(n-1)=522+1/520.

### Why it matters

A reader who takes 1,565 qubits as a working cyclic-shift multiplier understates workspace by 520 qubits versus the cited incrementer, and reads two adder families as a slope. Named curve bytes are unchanged.
