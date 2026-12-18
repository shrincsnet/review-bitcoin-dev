# Recorded evidence — Correct P-521 fixed-point and MuSig2 tweak statements in the P2MR PQC doc

Question: Should the P2MR PQC doc say that P-521 uses one base point G for ECDH and Schnorr, while the Tripwire fixes a second hash-derived key K, and should it describe the is_xonly tweak behaviour for P-521 rather than for Decaf448?

## FND-096431 — P2MR Tripwire fixes a second P-521 point, refuting the single-constant claim

- Severity: **informational** · Reviews: 3
- Full record: [FND-096431](https://shrincs.review/findings/FND-096431/)

GRV-063799 calls G the only fixed P-521 constant and says no Bitcoin/SHRINCS P-521 message binds another fixed curve point. The P2MR Tripwire hard-codes a second on-curve x-only key K = 0000 || SHA512("P2MR/Tripwire/P-521" || 0x00). Schnorr still uses only G, and K has no known secret scalar.

### What is happening

This finding concerns P2MR in the node, not the SHRINCS signature scheme. The consensus code hard-codes the 66-byte key as the default Tripwire key and builds both ECC leaves from it. Recomputing the tagged hash reproduces the key byte for byte: `0000` followed by SHA-512 of the fixed label. Its x-coordinate is below the field prime, differs from G's, and satisfies the curve equation with an even y. A second fixed P-521 point therefore exists and is bound by the Tripwire output; the record's universal statements are false, while ordinary Schnorr still uses only G.

### Why it matters

The record's answer to the second question is wrong and leaves a misleading blanket claim. Severity is informational: the Tripwire key is publicly hash-derived with no secret input and no known discrete-log relation to G, so it provides no retained secret scalar linking two generators and no Dual_EC-style trapdoor. No consensus rule is defective.

## FND-096629 — P-521 is_xonly question answered with Decaf448 and a nonexistent P2MR tweak

- Severity: **informational** · Reviews: 2
- Full record: [FND-096629](https://shrincs.review/findings/FND-096629/)

Independent check of a misalignment on the P-521 MuSig2 tweak record: confirmed. It answers a P-521 BIP-327 is_xonly question with Decaf448 facts and claims a P2MR key-path tweak the pinned doc denies; a d=3, t=1 check shows the flag changes the key.

### What is happening

The question asked how is_xonly alters the sign multiplier on the P-521 aggregate key. Decaf448 facts do not answer it. For P-521, BIP-327 ApplyTweak negates an odd-Y aggregate key and the tweak accumulator when is_xonly is true, and skips both when it is false. The pinned P2MR document also states there is no internal key and no tweak, so the claimed P2MR key-path tweak does not exist in the pinned node.

### Why it matters

Using the wrong flag silently derives a different key. With aggregate secret three and tweak one, the odd-Y point three-G is negated before the tweak, giving minus-two-G, whose x-only representative is two-G, while the plain branch gives four-G; their X coordinates differ. The record's no-parity answer would mislead any P-521 integration that follows it. Curve bytes are unchanged.
