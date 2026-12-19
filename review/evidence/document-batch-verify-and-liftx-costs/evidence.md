# Recorded evidence — State per-item preconditions for P-521 batch verification and fix LiftX cost

Question: Should the P-521 batch-verification soundness note list the per-item preconditions (lengths, r < p, s < n, LiftX success) and should the LiftX operation count include the Sqrt verification squaring?

## FND-104680 — P-521 256-bit batch soundness note omits s < n precondition, letting s + n aliases pass with probability 1

- Severity: **informational** · Reviews: 3
- Full record: [FND-104680](https://shrincs.review/findings/FND-104680/)

A merged P-521 batch note claims 256-bit weights bound any invalid tuple to <= 2^-256 (0 for one bad row), omitting per-item s < n checks. Consensus-invalid 66-byte aliases (r, s + k*n) such as vector row 47 have residual D = O and pass with probability 1.

### What is happening

This finding is about that merged P-521 research note, not SHRINCS itself. The note omits the mandatory per-item canonical checks from doc/p2mr-pqc.md (lines 167-178) and src/crypto/p521.cpp (lines 459-469), especially s < n. Because the challenge hash excludes s and n*G = O, adding multiples of n to a valid scalar s yields 127+ consensus-invalid 66-byte signatures (r, s + k*n) whose batch residual D_i is identically O. A batch containing such an alias passes with probability 1 for every weight vector, not 0 or <= 2^-256. Also, [1, 2^w)^u has (2^w - 1)^u points, not 2^(uw).

### Why it matters

The node's single-signature verifier already enforces s < n, and SHRINCS is unaffected. It matters only so any future batch verifier does not rely on the note's unconditional soundness bound without per-item canonical validation.

## FND-105311 — In-circuit LiftX note omits Sqrt verification squaring: full cost is 521S+1M, not 520S+1M

- Severity: **informational** · Reviews: 3
- Full record: [FND-105311](https://shrincs.review/findings/FND-105311/)

GRV-070428 counts a full P-521 x-only LiftX as 520S + 1M (519S for z^(2^519) plus 1S + 1M for x^3 - 3x + b), omitting the root-validation squaring Sqr(root) in pinned src/crypto/p521.cpp Sqrt() L314. Full canonical-x LiftX costs 521S + 1M (522 field multiplications) to reject off-curve x values.

### What is happening

This discrepancy is in the analysis note itself, not in SHRINCS or the P-521 node code (`src/crypto/p521.cpp`, lines 270–316 and 420–431). Computing `root = z^(2^519)` does not prove `z` is a quadratic residue: for any off-curve `x`, `root^2` equals `-z` rather than `z`. Consequently, `Sqrt` (lines 311–316) performs one additional verification squaring `Sqr(root)` on line 314 to reject non-residues. Counting `1` squaring and `1` multiplication for `rhs` (line 426), `519` squarings in `SqrN(a, 519)` (line 313), and `1` verification squaring (line 314) gives `521` squarings and `1` multiplication (`522` multiplicative operations), not `520` squarings and `1` multiplication.

### Why it matters

The error undercounts full `LiftX` by one modular squaring in that archived note. Neither the node implementation nor the classical-versus-in-circuit Shor conclusion is broken, but exact circuit budgets modeled on `LiftX` must include the validation squaring.
