# Reproduction — Fix misprinted P-521 constants in n-1, order and seed records

Pinned source commit: `d8b78453361927175ce9c3c4465bd9294659f26a` (`shrincsnet/bitcoin-dev`).

## Files changed

- `src/crypto/p521.cpp`

## Cited source locations

- `src/crypto/p521.cpp:94-112` (`CURVE_N and the secp521r1 domain parameters`) — FND-100345
- `src/crypto/p521.cpp:94-112` (`CURVE_N and the secp521r1 domain parameters`) — FND-102001
- `src/crypto/p521.cpp:94-112` (`CURVE_N and the secp521r1 domain parameters`) — FND-102138
- `src/crypto/p521.cpp:94-112` (`CURVE_N and the field prime 2^521 - 1`) — FND-102097
- `src/crypto/p521.cpp:94-112` (`CURVE_N and the field prime 2^521 - 1`) — FND-102147
- `src/crypto/p521.cpp:94-112` (`CURVE_B, used to anchor the seed stream`) — FND-101520

## Suggested fix for FND-100345

Correct the `where_it_broke` value to the body value, so the record states one `P391` that is a 391-bit probable prime
and satisfies `n - 1 = 790328 * 1458105463 * 1647781915921980690468599 * P391`.

## Suggested fix for FND-102001

Replace `789816` (and `789,816`) by `790328` in the summary, the tried-steps and reusable-results fields, the body and
the follow-up question.

## Suggested fix for FND-102138

Replace `1,898,874,078,340,775,541,259,759,289,144,613,182,776` by
`1,898,873,518,475,180,724,503,002,533,770,555,108,536` in that record.

## Suggested fix for FND-102097

Replace the decimal with 657877501894328237357444332315020117536923257219387276263472201219398408051702, the exact
value of the field prime modulo the order, which is also the value of its hexadecimal printing.

## Suggested fix for FND-102147

Print the order with one f fewer in its leading run, exactly as the source constant, and print p - n as
0x5ae79787c40d069948033feb708f65a2fc44a36477663b851449048e16ec79bf6, the value the record already gives elsewhere.

## Suggested fix for FND-101520

Correct the single digit in the row for index 740 to the value the stream produces at bytes 14800 through 14819, which is the value the published hash already covers, and check tables of this kind against that hash rather than against the two anchor states alone.
