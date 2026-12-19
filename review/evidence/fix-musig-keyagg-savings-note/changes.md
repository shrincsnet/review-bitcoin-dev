# Changes and sources — Fix KeyAgg multiplication-savings claim for repeated second keys

BIP-327 assigns coefficient 1 to every occurrence of the second distinct key. With m copies the saving is m multiplications (m/u), not a fixed one. The note also writes 1/10 as 11%, which should be 10%.

| File | Reason | Findings |
| --- | --- | --- |
| `doc/p2mr-pqc.md` | Adds a note giving the savings in terms of the multiplicity m of the second distinct key (m/u, at most (u-1)/u, 1/u only for unique keys) and the correct 10% figure for u = 10. | [FND-104749](https://shrincs.review/findings/FND-104749/) |