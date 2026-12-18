# Recorded evidence — Correct P-521 Shor qubit-ratio and Toffoli-count statements

Question: Do the document's Shor resource claims (qubit ratio, constant-addend Toffoli counts, rotation-saving cap) match the circuit costs they cite?

## FND-098280 — P-521 versus secp256k1 Shor qubit ratio record says 2.00x-2.035x for all designs; RNS gives 1.588x

- Severity: **informational** · Reviews: 2
- Full record: [FND-098280](https://shrincs.review/findings/FND-098280/)

Misalignment cross-check of the null result on the P-521 versus secp256k1 minimal Shor qubit ratio: confirmed. The record puts every minimal-space construction, including the RNS circuit, between 2.00x and 2.035x, but that circuit uses 1,895 qubits at P-521 and 1,193 at 256 bits, a ratio of 1.588x.

### What is happening

That circuit is published for the same problem and uses fewer qubits than any tabulated design. The paper's abstract gives 1,193 logical qubits at 256 bits; project literature notes give 1,895 at 521 bits. The ratio is 1,895 / 1,193 = 1.588, below 2. Fixed overhead explains it: about 4.66 qubits per bit at 256 bits against 3.64 at 521 bits. The five table ratios are correct, but the claim covering every construction, and the sentence about this design, do not hold.

### Why it matters

Yes. As written, the record says moving from a 256-bit curve to the 521-bit curve roughly doubles the logical qubits under every known space-saving design. Under the smallest published design the increase is about 59 percent. Earlier records note 1.588, but this record's general claim conflicts with it.

## FND-098298 — Classical-constant EAC Toffoli counts (2,082 / 4,164) fail for c=0, c=1, and trailing zeros

- Severity: **informational** · Reviews: 3
- Full record: [FND-098298](https://shrincs.review/findings/FND-098298/)

A null-result record claims classical c never changes Cuccaro EAC Toffoli counts (2,082 garbage / 4,164 clean). Specializing to c refutes c-independence: c=0 takes 0 Toffolis; on x<p, c=1 needs no EAC fold and costs 1,040 MAJ/UMA (1,038 mod-2^n) or 3,116 clean; c=2^520 costs 1,040.

### What is happening

This discrepancy does not affect SHRINCS or classical verification code. Specializing Cuccaro ripple gates to a known classical constant refutes c-independence directly inside that model: c equal to 0 is identity wiring costing 0 Toffolis; for canonical inputs below p and c equal to 1, x + 1 never overflows bit 521, eliminating the 1,040-Toffoli wrap-around pass and collapsing bit 0 to X/CNOT so MAJ/UMA takes 1,040 Toffolis (or 1,038 clean-ancilla mod 2^521; 3,116 clean canonical); and any c != 0 with k trailing zeros skips Toffolis on the lowest k+1 bits in pass 1 (dropping total count to 1,040 at c equal to 2^520).

### Why it matters

Readers are told constant specialization saves zero Toffolis for all c, overstating c=0, c=1, and powers of two by up to 2x or more.

## FND-098411 — Sub-1% finalization cap contradicts its cited 24.9% rotation saving

- Severity: **informational** · Reviews: 3
- Full record: [FND-098411](https://shrincs.review/findings/FND-098411/)

GRV-065302 says Mersenne savings stay in finalization, under 1% of the 16n^2 loop. Its own cited prices, 5,200 vs >=1,086,806 Toffolis, give a saving of >=1,081,606 = 24.9043% of 4,343,056 (12.3803% at 2n). Only the separate 1,042-Toffoli p-r NOT term is 0.0240%; the 25% Fredkin share stands.

### What is happening

The record's own numbers contradict its cap. Its 5,200-Toffoli rotation price against its 1,086,806-Toffoli generic floor implies a saving of at least 1,081,606. Against its 4,343,056-Toffoli loop total at n = 521, that is 24.9043 percent, not below 1 percent. At the 2n convention the saving is 537,682 Toffolis, or 12.3803 percent. Only the separate p-r NOT step (1,042 Toffolis) is 0.0240 percent.

### Why it matters

The qualitative claims survive: 1,085,764 Fredkin Toffolis are exactly 25 percent of the 4,343,056-Toffoli loop, and the loop body is independent of the prime's form. But the stated cap and below-1-percent saving are wrong, understating the post-loop difference by two orders of magnitude.
