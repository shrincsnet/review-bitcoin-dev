# Reproduction — Correct comments describing cache entry layout and P2MR key example

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/script/sigcache.cpp`
- `src/script/sigcache.h`

## Cited source locations

- `src/script/interpreter.h:288-294` (`PQC leaf, type bytes and key lengths`) — FND-132264
- `src/script/interpreter.h:314-316` (`ECC leaf and key lengths`) — FND-132264
- `src/script/interpreter.cpp:360-371` (`secp256k1 signature length and key layout assertions`) — FND-132264
- `src/script/interpreter.cpp:395-412` (`GetP2MRKeyType`) — FND-132264
- `src/script/interpreter.cpp:435-442` (`EvalChecksigP2MR dispatch`) — FND-132264
- `src/script/interpreter.cpp:1890-1914` (`CheckP2MRSignature ECC fields`) — FND-132264
- `src/script/interpreter.cpp:1915-1944` (`PQC fields and hash type`) — FND-132264
- `src/script/interpreter.cpp:1946-1950` (`Transaction digest`) — FND-132264
- `src/script/interpreter.cpp:1957-1976` (`Signature slices and message construction`) — FND-132264
- `src/crypto/p521.h:27-32` (`P-521 element and signature lengths`) — FND-132264
- `doc/p2mr-pqc.md:81-85` (`PQC public keys`) — FND-132264
- `doc/p2mr-pqc.md:105-126` (`Messages for each PQC type`) — FND-132264
- `doc/p2mr-pqc.md:142-157` (`ECC signatures and hash type`) — FND-132264
- `src/test/data/p2mr_script_vectors.json:2-9` (`First SHRINCS example`) — FND-132264
- `src/test/data/p2mr_script_vectors.json:186-193` (`Hybrid example at index 23`) — FND-132264
- `src/test/data/p2mr_hybrid_secp256k1_vectors.json:16-141` (`Four positive examples and component messages`) — FND-132264
- `src/script/sigcache.cpp:67-75` (`SignatureCache::ComputeEntryP521`) — FND-178807
- `src/script/sigcache.cpp:122-130` (`CachingTransactionSignatureChecker::VerifyP521SchnorrSignature`) — FND-178807
- `src/script/interpreter.cpp:1890-1977` (`GenericTransactionSignatureChecker::CheckP2MRSignature`) — FND-178807
- `src/script/interpreter.cpp:1878-1882` (`GenericTransactionSignatureChecker::VerifyP521SchnorrSignature`) — FND-178807
- `src/script/interpreter.h:264-319` (`P2MR_PQC_KEY_HYBRID and the P2MR key type rules`) — FND-178807
- `doc/p2mr-pqc.md:109-130` (`The PQC leaf version (0xc2), signature rules`) — FND-178807
- `src/test/p2mr_tests.cpp:217-232` (`p521_signature_cache_entry`) — FND-178807
- `src/test/data/p2mr_script_vectors.json:186-201` (`hybrid, stateful; hybrid, stateless`) — FND-178807
- `src/test/data/p2mr_script_vectors.json:290-321` (`hybrid secp256k1 rows 36-39`) — FND-178807
- `src/test/data/p2mr_script_vectors.json:834-857` (`P-521+secp256k1 rows 104-106`) — FND-178807
- `src/script/sigcache.h:42-47` — FND-181309
- `src/script/sigcache.cpp:44-75` — FND-181309
- `src/script/sigcache.cpp:102-130` — FND-181309

## Suggested fix for FND-132264

Use 0x01 and the name GetP2MRKeyType in the 49-byte example. Keep the explanation of how the final hash type byte contributes to the transaction digest.

## Suggested fix for FND-178807

Say in both comments that the secp256k1 signature follows only when the key has a secp256k1 part. For example: "The message is the signature message, followed by the secp256k1 signature if the key has one (32 or 96 bytes)."

## Suggested fix for FND-181309

Extend the comment so that it states the real field order for the two variable-length cases, including the 8-byte length that keeps the message and the signature apart.
