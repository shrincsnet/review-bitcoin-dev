# Recorded evidence — Harden buried-deployment handling with an assert and a name-uniqueness test

Question: Should ApplyDeploymentOptions assert ValidDeployment like its sibling helpers, and should a unit test guarantee buried-deployment names stay unique and round-trip?

## FND-275659 — CChainParams::ApplyDeploymentOptions omits the ValidDeployment assert siblings make

- Severity: **low** · Reviews: 3
- Full record: [FND-275659](https://shrincs.review/findings/FND-275659/)

At the pinned node commit, ApplyDeploymentOptions switches over the six BuriedDeployment enumerators with no default and no assert(ValidDeployment(dep)); an out-of-range key supplied through DeploymentOptions is silently ignored, while DeploymentName and the status helpers assert ValidDeployment.

### What is happening

This is about the node software, not the signature scheme itself. CChainParams::ApplyDeploymentOptions omits the ValidDeployment assertion that DeploymentName makes for the same enum type. A kernel caller that supplies an activation_heights entry keyed by a BuriedDeployment cast from an integer outside the six named enumerators matches no case and returns with the height ignored, while the same value aborts in DeploymentName. Callers in the tree pass only valid enumerators today; the public option structs and constructors accept any key.

### Why it matters

A C++ user of the public kernel chain-parameter options can believe an activation height took effect while ApplyDeploymentOptions silently drops it, and the interface reports the same precondition inconsistently across sibling helpers. No in-tree caller passes an invalid key and the C API does not expose these options, so no current consensus behaviour changes.

## FND-275296 — No registry or test prevents a future buried deployment reusing a name

- Severity: **informational** · Reviews: 3
- Full record: [FND-275296](https://shrincs.review/findings/FND-275296/)

Nothing ties DeploymentName outputs to distinct strings or to GetBuriedDeployment keys: no registry, static_assert or test checks uniqueness. The present six names are distinct, but a future deployment case returning "p2mr" compiles and passes existing tests.

### What is happening

This concerns the node software, not the signature scheme. There is no registry, compile-time assertion, or test requiring the emitted names to stay distinct or requiring each emitted name to resolve back to its deployment. The compiler warns only when a new buried deployment lacks a switch case; it does not compare returned strings. Six emitted names are distinct today, so no collision exists now.

### Why it matters

The name is the RPC object key and the command-line selector for one deployment, so distinct deployments need distinct names for those uses to be unambiguous; no cited text adds another requirement. A future deployment could return p2mr from its name case while disabled, leaving current tests passing. Once enabled, the RPC object would carry two entries under one key, and lookup would reach one deployment. Existing tests check only the present p2mr entry, never enumerate names.
