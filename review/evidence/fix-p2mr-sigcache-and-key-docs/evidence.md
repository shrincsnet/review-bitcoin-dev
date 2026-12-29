# Recorded evidence — Correct comments describing cache entry layout and P2MR key example

Question: Should the comments in sigcache.h, sigcache.cpp and interpreter.h be corrected to match the code?

## FND-132264 — The 49-byte key example gives the type for a 115-byte hybrid key

- Severity: **informational** · Reviews: 3
- Full record: [FND-132264](https://shrincs.review/findings/FND-132264/)

The example needs type 0x01 for its 49-byte key and 32-byte message. Type 0x03 selects a 115-byte key and adds the 132-byte P-521 signature to the message that SHRINCS checks.

### What is happening

The first byte selects the key layout. A 49-byte key starts with 0x01 and holds a 48-byte SHRINCS key. A key starting with 0x03 needs another 66 bytes for a P-521 key, bringing the total to 115. The function that checks this is called GetP2MRKeyType.

### Why it matters

A reader using the printed combination gets a key size error before the signature check. A reader who keeps 0x03 and supplies the full hybrid key gets a different example. SHRINCS then checks a 164-byte message. The report describes a 32-byte message.

## FND-178807 — Comment says msg ends in a secp256k1 signature for a hybrid; for the SHRINCS+P-521 hybrid it does not

- Severity: **informational** · Reviews: 3
- Full record: [FND-178807](https://shrincs.review/findings/FND-178807/)

The ComputeEntryP521 comment is right for the two hybrids with a secp256k1 part (msg is 96 bytes) but not for key type 0x03, SHRINCS+P-521: there msg is only the 32-byte signature message. The code is consistent: cache entry and verifier get the same msg.

### What is happening

This is about the test-network node, not SHRINCS itself. The node has three hybrid keys, and only two hold a secp256k1 key. The third, type `0x03`, is SHRINCS with P-521; its constant is `P2MR_PQC_KEY_HYBRID` and doc/p2mr-pqc.md, line 112, calls it the "Hybrid key". There, the function's `msg` argument is only the 32-byte hash that the comment calls the signature message; nothing follows it. Neither comment holds for that key.

### Why it matters

Only to readers. The cache entry and the verifier receive the same `msg`, so, barring a hash collision, a cache hit never stands for a different message. A reader could be left unsure whether `msg` is 32 or 96 bytes for type `0x03`; it is 32. interpreter.h, lines 280-285, states the rule correctly.

## FND-181309 — The comment above the signature cache states a field order that two of the four entry hashes do not use

- Severity: **informational** · Reviews: 3
- Full record: [FND-181309](https://shrincs.review/findings/FND-181309/)

sigcache.h says cache entries hash the signature hash, then the public key, then the signature, and that the SHRINCS and P-521 caches work likewise. Both instead hash the public key, an 8-byte little-endian message length, the message and the signature. The code is consistent; the comment is not.

### What is happening

This is about the signature cache of the node that implements the upgrade, not about the signature scheme itself. The two newer entry functions in sigcache.cpp, lines 58 to 75, hash the public key first, then an 8-byte little-endian message length, then the message, then the signature. The message replaces the 32-byte signature hash, the public key comes before it rather than after, and the length field is absent from the comment. So the word likewise is wrong for both of them.

### Why it matters

Nothing computes a wrong entry: each function is used by exactly one verification wrapper, so lookups and stores agree. The cost is for readers. Someone checking that two different inputs cannot share an entry has to find the length field in the code, because the comment suggests fixed-size fields and a different order. The two functions do carry their own short comments about the size field.
