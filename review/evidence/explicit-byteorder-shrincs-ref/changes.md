# Changes and sources — Make the SHRINCS reference module and hybrid vector generator run on the documented Python versions

gen_hybrid_secp256k1_vectors.py imports shrincs.py, which requires Python 3.11+ and has about 22 int.to_bytes() calls with no byteorder argument. That default only exists from 3.11, so earlier versions raise TypeError despite the 3.7+/3.8+ claim. Either pass 'big' everywhere and relax the version guard, or state the real minimum version (3.11) in the docs.

| File | Reason | Findings |
| --- | --- | --- |
| `contrib/p2mr/gen_hybrid_secp256k1_vectors.py` | The docstring now states the real minimum Python version (3.11), matching the requirement of the imported SHRINCS reference code. | [FND-091599](https://shrincs.review/findings/FND-091599/) |