# Changes and sources — Correct the cyclic-shift incrementer qubit count in the P-521 resource estimate

The 1,565-qubit point leaves out the incrementer ancillas the cited construction needs. Using that incrementer gives 2,085 qubits, which is the next table point. Otherwise the text must state a zero-ancilla incrementer and how the leftover carry is cleared between the 521 adds.

| File | Reason | Findings |
| --- | --- | --- |
| `src/crypto/p521.cpp` | Document at the end-around carry fold that the incrementer's n-1 ancillas must be priced (2,085 qubits) unless a zero-ancilla ripple incrementer with carry clearing is specified (1,565 qubits). | [FND-097829](https://shrincs.review/findings/FND-097829/) |