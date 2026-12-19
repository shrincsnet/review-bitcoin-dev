# Recorded evidence — Fix misprinted P-521 constants in n-1, order and seed records

Question: Should the misprinted numeric constants in the P-521 notes (n-1 factors, the order, p-n, p mod n and a seed-table row) be corrected to their exact values?

## FND-100345 — A merged P-521 n - 1 certificate states a composite P391 in where_it_broke

- Severity: **informational** · Reviews: 3
- Full record: [FND-100345](https://shrincs.review/findings/FND-100345/)

GRV-055595 prints the 391-bit factor completing n - 1 = 790328 * q1 * q2 * P391 twice with one byte transposed. The value in where_it_broke is 17 * 31 * C_382, divides neither n - 1 nor C_502; the body value is the probable prime that satisfies the identity.

### What is happening

The record prints `P391` twice, with different digits: `where_it_broke` has the byte pair `fb` where the body has
`bf`, the other ninety-six hex digits agreeing. Only one can be the factor. Exact arithmetic on the pinned order shows
the body value is the divisor and the other is not: it is divisible by 17 and by 31, so composite, it divides neither
`n - 1` nor the 502-bit cofactor, and in the record's own identity it gives a number that is not `n - 1`.

### Why it matters

`where_it_broke` is the field a record publishes as its result, and later leases are shown it as that record's
evidence. A reader who takes the certificate from it cannot reproduce the factorization, cannot verify the primality
it asserts, and cannot tell which printing is right without redoing the factorization the record exists to publish.
The arithmetic drawn from `P391` is sound: both Cheon figures are reproduced exactly here, and no pinned constant,
verifier path or consensus rule is involved.

## FND-102001 — A merged P-521 record gives the smooth part of n - 1 as 2^3*7*11*1283 = 789816; the product is 790328

- Severity: **informational** · Reviews: 2
- Full record: [FND-102001](https://shrincs.review/findings/FND-102001/)

A merged null-result record states five times that P-521's small-prime part of n - 1 is 2^3*7*11*1283 = 789816. The product is 790328, which divides n - 1; 789816 = 2^3*3*32909 does not (remainder 139360), yet it is the baseline the record asks a census to compare against.

### What is happening

This concerns arithmetic in a published review record, not SHRINCS or the node code. The factor list is right but the product is not: `2^3 * 7 * 11 * 1283 = 790328`. Exact arithmetic on the published curve order
confirms `790328` divides the order minus one and is its whole smooth part below 200,000. The printed `789816` equals
`2^3 * 3 * 32909`; it contains the prime 3, which does not divide the order minus one, and it leaves remainder
`139360`.

### Why it matters

The record offers `789816` as its reusable reference value and asks others to measure against it. Anyone who reuses it as an
exact value, for a divisibility check, a test or the census it proposes, starts from a number that is not a factor of
the order minus one. The record's conclusion does not depend on the product, and no curve constant or verifier is
involved.

## FND-102138 — A merged P-521 record prints d_all, the largest divisor of n - 1 off P_391, as a non-divisor

- Severity: **informational** · Reviews: 3
- Full record: [FND-102138](https://shrincs.review/findings/FND-102138/)

A merged null-result record gives d_all = 790,328 * 1,458,105,463 * 1,647,781,915,921,980,690,468,599 as 1,898,874,078,340,775,541,259,759,289,144,613,182,776. The product is 1,898,873,518,475,180,724,503,002,533,770,555,108,536 = (n - 1) / P_391; the printed value does not divide n - 1 (gcd 616).

### What is happening

This concerns arithmetic in one published review record, not SHRINCS or the node code. The factor list is right,
the decimal product is not. The product of the three numbers is
`1,898,873,518,475,180,724,503,002,533,770,555,108,536`, which is exactly `n - 1` divided by the 391-bit prime and is
therefore a divisor of `n - 1`. The printed value leaves a nonzero remainder modulo `n - 1`, shares only
`616` with it, and is divisible by neither `1,283` nor `1,458,105,463`, two of the factors it should contain. Its binary logarithm is `130.480340`, the same to six places as the true
product, so the record's own bit-length cross-check cannot catch the slip.

### Why it matters

The record states this integer in its published answer text as the largest divisor of `n - 1` available to an
auxiliary-input attacker, and as the input to the `2^195.26` cost it derives. A reader who reuses it finds that it does not divide
`n - 1`, so no divisibility check or cost recomputation built on it reproduces. The conclusions are unaffected: the
bit figure, the `2^195.26` cost and the divisor gap follow from the true product, and the pinned P-521 Schnorr
verifier exposes no auxiliary powers.

## FND-102097 — A merged P-521 embedding-degree record prints p mod n in decimal with one wrong digit

- Severity: **informational** · Reviews: 3
- Full record: [FND-102097](https://shrincs.review/findings/FND-102097/)

A merged null result on the P-521 embedding degree prints p mod n twice. The hex value is exact; the decimal beside it differs in digit 46 (7 for 2), exceeds the true value by 5 * 10^32, and is not p mod n, so residues recomputed from it do not match the record's own.

### What is happening

The two printings are different integers. The hexadecimal one is exact. The decimal one has a 7 where the 46th of
its 78 digits should be a 2, so it is larger than the true residue by exactly 5 times 10 to the 32nd. It is not the
field prime modulo the order, and it does not equal the hexadecimal value above it.

### Why it matters

Consequence for a reader or implementer: anyone who takes the residue from the decimal line, as a reader is most likely to do, reproduces none of the record's own example powers and cannot reproduce the divisor census it rests on. Anyone who checks the record's example
powers from it gets different residues, and the record gives no hint which printing to trust. Nothing else in the
record is affected: every other number in it reproduces exactly, and the conclusion on the embedding degree stands.

## FND-102147 — A merged P-521 multi-target rho record misprints the pinned order and p - n in its constant check

- Severity: **informational** · Reviews: 3
- Full record: [FND-102147](https://shrincs.review/findings/FND-102147/)

A merged P-521 multi-target rho null result checks the pinned order by printing it and p - n. The order is printed with 133 hex digits (66 f where the order has 65), a 525-bit number; p - n has 41 for 14 at digits 49-50. Its cost figures, computed from n, are unaffected.

### What is happening

Both printed values are wrong. The order is printed with 133 hexadecimal digits, one more f than the 132-digit
constant in the source, so it is a 525-bit number, not the 521-bit order. The printed p - n reads 41 where the exact
value has 14, at its 49th and 50th digits, so the field prime minus it is not the order either. The record prints
p - n correctly in another field.

### Why it matters

Consequence for a reader or implementer: these two values are the record's evidence that it used the right order, so anyone who takes the order or p - n from this record, rather than from the pinned constant, works with a 525-bit number that is not the group order or with a p - n that is too large by 51881467707308113920. The record gives no hint which printing to trust. Its cost
figures were computed from the true order and all reproduce, so the conclusion stands.

## FND-101520 — Published seed table for indices 720 to 759 lists a value at index 740 that the stream never produces

- Severity: **informational** · Reviews: 2
- Full record: [FND-101520](https://shrincs.review/findings/FND-101520/)

GRV-060509 L245 gives S_740 = e7e50deb...abb3a3231d9b5531b734140; the stream gives ...abb9a3231d9b5531b734140 at bytes 14800..14819. The other 39 rows are exact, and the record's own sha256 of the 40 seeds matches the stream, not its printed table.

### What is happening

Thirty-nine of the forty rows reproduce exactly. The row for index 740 does not: its twenty-first hex digit is 3 where the stream produces 9. The record's anchors are the first and last states of the span, so neither covers a middle row. The listed value is not the seed at any index from 0 through 1135. The hash the record publishes is the hash of the forty seeds the stream produces, not of the forty rows as printed, so the table contradicts the record's own check.

### Why it matters

The table is published for reuse, and later records work on the same slice. A reader taking the row at face value derives a constant from a value the generator never produces, and one recomputing the published hash finds a mismatch. That hash shows which side is in error, and two other records publish the true value, so the defect stays inside this record.
