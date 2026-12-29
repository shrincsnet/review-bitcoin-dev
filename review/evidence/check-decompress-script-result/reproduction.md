# Reproduction — Reject compact scripts whose decompression fails

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/compressor.h`

## Cited source locations

- `src/validation.cpp:5886-5902` (`ChainstateManager::PopulateAndValidateSnapshot (coin loop)`) — FND-128036
- `src/script/interpreter.cpp:2331-2337` (`VerifyScript (empty scriptPubKey path)`) — FND-128036

## Suggested fix for FND-128036

Check the return value in the deserializer and throw std::ios_base::failure on false, or substitute an OP_RETURN script as the oversized branch does. Document the minimum input size on the decompressor.
