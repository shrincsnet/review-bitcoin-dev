# Recorded evidence — Correct P-521 twist factorization records and the residual-security claim

Question: Should the P-521 twist notes be corrected so the cofactor product, the 461-bit prime, and the residual-security statement match the pinned twist order?

## FND-099289 — The twist write-up asks ECM for a 490-bit cofactor already factored

- Severity: **informational** · Reviews: 2
- Full record: [FND-099289](https://shrincs.review/findings/FND-099289/)

Write-up of the 521-bit twist order leaves a 490-bit composite needing ECM. Independent: that leftover is 635884237 times a 461-bit prime from a merged complete factorisation; product recovers n_twist. No ECM. No GNFS.

### What is happening

This is not about the hash-based signature scheme. The 490-bit leftover after removing five, seven, and the 27-bit prime is already the product of a 30-bit prime and a 461-bit prime in a merged complete factorisation of the same twist order. Independent integer arithmetic multiplies those five published factors and recovers the twist order exactly. The 490-bit composite is therefore already split, and the remaining large prime is known.

### Why it matters

A reader who takes the write-up as the twist certificate will treat the large cofactor as still open for factoring and will price the combined bound from the incomplete 27-bit smooth part. Named curve bytes are unchanged. Factoring was not rerun.

## FND-101995 — A merged P-521 twist record multiplies 5*7*69697531*635884237 to a value that does not divide the twist order

- Severity: **informational** · Reviews: 2
- Full record: [FND-101995](https://shrincs.review/findings/FND-101995/)

A merged null-result record gives P-521's twist cofactor 5 * 7 * 69,697,531 * 635,884,237 as 1,551,182,780,695,629,035. The product is 1,551,184,646,225,159,645; the printed value is not divisible by 7, shares only 5 with the twist order, and a second record already copies it.

### What is happening

This concerns arithmetic in two published review records, not SHRINCS or the node code. The factor list is right but
the decimal product is not. The product is `1,551,184,646,225,159,645`, which divides the twist order and leaves a
461-bit probable prime. The printed value is smaller by `1,865,529,530,610`, is not divisible by 7, does not divide the
twist order, and shares only the factor 5 with it. Its bit length still rounds to 60.43, so the record's own
cross-check cannot catch the slip.

### Why it matters

The record offers the cofactor as its reusable result, and a second record has already copied the wrong decimal as
P-521's full twist cofactor. Any test vector, divisibility check or later record built from it fails. The node code
is unaffected: it rejects x-coordinates that are not on the curve and never uses a twist cofactor, and the 230.11-bit
level stands.

## FND-102339 — A merged P-521 twist-parity record misprints the 461-bit twist prime q_max

- Severity: **informational** · Reviews: 3
- Full record: [FND-102339](https://shrincs.review/findings/FND-102339/)

A merged null result on twist smoothness prints P-521's twist cofactor q as a 136-digit number. The exact cofactor of n_twist / (5*7*69697531*635884237) has 139 digits and 461 bits; the printed value is 451 bits, composite, and divides neither n_twist nor its 516-bit cofactor.

### What is happening

The printed prime is not the cofactor. Joined, it has 136 decimal digits where the exact value has 139, agreeing
only on the leading 45 and trailing 67 digits. It is a 451-bit composite and divides neither the twist order nor
its 516-bit cofactor.

### Why it matters

Consequence for a reader: the printed digits are the record's only copy of q_max, so anyone taking the prime from it
instead of recomputing from the pinned constant cannot reproduce the factorization the same sentence asserts, nor the
230.29-bit twist work level the record's own metadata cites, which holds for the exact cofactor and not for this one.

## FND-093508 — A 450-bit composite twist residual does not guarantee 225-bit discrete-log work

- Severity: **informational** · Reviews: 3
- Full record: [FND-093508](https://shrincs.review/findings/FND-093508/)

A note infers at least 225 bits of discrete-log security from a 450-bit residual. If the residual is q^2 for a 225-bit prime q, it still has 450 bits after small-factor removal, but prime-subgroup work is about 2^112.5. Factorization, not bit length, sets the bound.

### What is happening

This finding is about the note's mathematical inference, not SHRINCS itself. The inference assumes the residual's largest prime factor has 450 bits. A composite residual can instead be `q^2` for a 225-bit prime `q`. After deleting all factors at or below 10^7, that residual still has exactly 450 bits, but generic prime-subgroup work is about `2^112.5`, not `2^225`.

### Why it matters

The 450-bit threshold does not establish a 225-bit security floor, so the benign-security interpretation is unsupported. The residual must be factored and its largest prime factor identified. The note's direct P-521 factorization and labelled statistical model are separate results. Its model also does not answer the actual 121-timestamp question, which was not enumerated.
