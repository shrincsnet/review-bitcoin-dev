# Reproduction — Expose the P-521 verification flag in libbitcoinkernel

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/kernel/bitcoinkernel.h`
- `src/kernel/bitcoinkernel_wrapper.h`

## Cited source locations

- `src/script/interpreter.h:145-160` (`script_verify_flag_name (extended at 7c25529b55 blob 1b191d8eb0c6f6700985d3d600d50aa9277f9059 L161-1`) — FND-246087
- `src/script/interpreter.cpp:457-500` (`EvalChecksigTapscript (extended at 7c25529b55 blob a075efc7a307fc99d58367f1e8d0c811d0085318 L519-549`) — FND-246087
- `src/validation.cpp:2305-2315` (`GetBlockScriptFlags (extended at 7c25529b55 blob 702976a146e480d97c0f446e7a7e3c8eabf267bd L2307-2309`) — FND-246087
- `src/kernel/chainparams.cpp:500-510` (`SigNetParams (extended at 7c25529b55 blob 564543eb949564f9ebd16c1922337f55e40dbba6 L506-510 setting `) — FND-246087

## Suggested fix for FND-246087

Expose `btck_ScriptVerificationFlags_P521` (`1U << 24`) in `src/kernel/bitcoinkernel.h`, include it in `btck_ScriptVerificationFlags_ALL` (and the C++ wrapper enum in `src/kernel/bitcoinkernel_wrapper.h`), and add unit tests covering P-521 tapscript verification through `btck_script_pubkey_verify`.
