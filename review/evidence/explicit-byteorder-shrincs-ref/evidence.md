# Recorded evidence — Make the SHRINCS reference module and hybrid vector generator run on the documented Python versions

Question: Should the SHRINCS reference code pass an explicit byte order to every int.to_bytes call so the hybrid vector generator works on the Python versions it claims to support?

## FND-091599 — Hybrid vector generator requires Python 3.11; fails on claimed Python 3.7-3.10

- Severity: **informational** · Reviews: 3
- Full record: [FND-091599](https://shrincs.review/findings/FND-091599/)

GRV-055764 claims gen_hybrid_secp256k1_vectors.py is deterministic on Python 3.7+ / 3.8+. Its ShrincsKey call imports shrincs.py, which requires Python 3.11+ (L9) and has 22 int.to_bytes() calls omitting byteorder (added in 3.11), raising TypeError on Python 3.7-3.10.

### What is happening

The script does not run on Python 3.7 through 3.10 at all. During key generation it calls `ShrincsKey`, which imports the reference implementation whose file header explicitly requires Python 3.11 or later. That module contains twenty-two `int.to_bytes(length)` calls that omit the `byteorder` argument—starting with six calls inside `Address.pack` during key generation. Because Python only made `byteorder` optional (defaulting to big-endian) in version 3.11, running the generator on Python 3.7–3.10 immediately raises `TypeError` before producing any vectors.

### Why it matters

Only for accuracy of the catalog record and cross-version reproducibility instructions. Determinism on Python 3.11 and later is unaffected, and no deployed node consensus code is impacted, but promising working execution on Python 3.7–3.10 misleads anyone regenerating vectors on older supported Python environments.
