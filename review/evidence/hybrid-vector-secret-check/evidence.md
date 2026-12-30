# Recorded evidence — Verify exported secret-key derivations in hybrid secp256k1 vector test

Question: Should the hybrid vector test re-derive the documented secret-key and seed relations instead of reading only public keys?

## FND-336737 — p2mr hybrid vector test never reads the exported secret keys, so documented derivations are unenforced

- Severity: **informational** · Reviews: 2
- Full record: [FND-336737](https://shrincs.review/findings/FND-336737/)

The hybrid vector test reads only the five public-key members of p2mr_hybrid_secp256k1_vectors.json; the exported secret keys and seed preimage, whose derivation relations the file comment documents, are consumed by no test, so secret drift passes CI.

### What is happening

The consuming unit test reads only the five public members of the keys
object and never mentions any secret member anywhere in the file. All
signature checks verify against public keys, so the secrets are pure,
unenforced metadata; an edit that corrupts any secret field while leaving
public data alone keeps the whole suite green.

### Why it matters

Yes, at low severity. The fixture is the published reference for hybrid key
material that external implementers reproduce derivation from, exactly the
consumption the unenforced comment describes. Node-side consensus behavior
is unaffected because it never sees the secrets.
