#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test-only implementation of Schnorr signatures over NIST P-521 (secp521r1)

The scheme is BIP 340 carried over to P-521, see doc/p2mr-pqc.md.

WARNING: This code is slow, uses bad randomness, does not properly protect
keys, and is trivially vulnerable to side channel attacks. Do not use for
anything but tests."""
import hashlib
import json
import os
import unittest

# Curve parameters, from SEC 2 section 2.6.1.
P = 2**521 - 1
B = 0x0051953eb9618e1c9a1f929a21a0b68540eea2da725b99b315f3b8b489918ef109e156193951ec7e937b1652c0bd3bb1bf073573df883d2c34f1ef451fd46b503f00
GX = 0x00c6858e06b70404e9cd9e3ecb662395b4429c648139053fb521f828af606b4d3dbaa14b5e77efe75928fe1dc127a2ffa8de3348b3c1856a429bf97e7e31c2e5bd66
GY = 0x011839296a789a3bc0045c8a5fb42c7d1bd998f54449579b446817afbd17273e662c97ee72995ef42640c550b9013fad0761353c7086a272c24088be94769fd16650
ORDER = 0x01fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffa51868783bf2f966b7fcc0148f709a5d03bb5c9b8899c47aebb6fb71e91386409

# Size in bytes of a field element, coordinate or scalar.
ELEMENT_SIZE = 66
PUBKEY_SIZE = ELEMENT_SIZE
SIGNATURE_SIZE = 2 * ELEMENT_SIZE

# The point at infinity.
INFINITY = None
G = (GX, GY)


def tagged_hash(tag, data):
    """SHA512(SHA512(tag) || SHA512(tag) || data)"""
    tag_hash = hashlib.sha512(tag.encode()).digest()
    return hashlib.sha512(tag_hash + tag_hash + data).digest()


def point_add(a, b):
    """Add two points in affine coordinates."""
    if a is INFINITY:
        return b
    if b is INFINITY:
        return a
    if a[0] == b[0]:
        if (a[1] + b[1]) % P == 0:
            return INFINITY
        lam = (3 * a[0] * a[0] - 3) * pow(2 * a[1], -1, P) % P
    else:
        lam = (b[1] - a[1]) * pow(b[0] - a[0], -1, P) % P
    x = (lam * lam - a[0] - b[0]) % P
    return (x, (lam * (a[0] - x) - a[1]) % P)


def point_mul(k, a):
    """Multiply a point by a scalar."""
    r = INFINITY
    for i in reversed(range(k.bit_length())):
        r = point_add(r, r)
        if (k >> i) & 1:
            r = point_add(r, a)
    return r


def lift_x(x):
    """The point with X coordinate x and even Y coordinate, or None."""
    if x >= P:
        return None
    c = (x**3 - 3 * x + B) % P
    y = pow(c, (P + 1) // 4, P)
    if y * y % P != c:
        return None
    return (x, y if y % 2 == 0 else P - y)


def compute_xonly_pubkey(seckey):
    """The x-only public key of a secret key (66 bytes each), and whether the
    point with that secret key has an odd Y coordinate."""
    assert len(seckey) == ELEMENT_SIZE
    d = int.from_bytes(seckey, 'big')
    assert 0 < d < ORDER
    point = point_mul(d, G)
    return (point[0].to_bytes(ELEMENT_SIZE, 'big'), point[1] % 2 == 1)


def generate_key(seed):
    """Derive a (secret key, x-only public key) pair from a seed, deterministically."""
    wide = hashlib.sha512(b'\x00' + seed).digest() + hashlib.sha512(b'\x01' + seed).digest()
    d = int.from_bytes(wide, 'big') % (ORDER - 1) + 1
    seckey = d.to_bytes(ELEMENT_SIZE, 'big')
    return (seckey, compute_xonly_pubkey(seckey)[0])


def verify_schnorr(pubkey, sig, msg):
    """Verify a signature (132 bytes) under an x-only public key (66 bytes)."""
    if len(pubkey) != PUBKEY_SIZE or len(sig) != SIGNATURE_SIZE:
        return False
    point = lift_x(int.from_bytes(pubkey, 'big'))
    if point is None:
        return False
    r = int.from_bytes(sig[:ELEMENT_SIZE], 'big')
    s = int.from_bytes(sig[ELEMENT_SIZE:], 'big')
    if r >= P or s >= ORDER:
        return False
    # The order is larger than 2^512: the challenge needs no reduction.
    e = int.from_bytes(tagged_hash("P521Schnorr/challenge", sig[:ELEMENT_SIZE] + pubkey + msg), 'big')
    R = point_add(point_mul(s, G), point_mul(ORDER - e, point))
    if R is INFINITY or R[1] % 2 != 0 or R[0] != r:
        return False
    return True


def sign_schnorr(seckey, msg, aux=bytes(32), flip_p=False, flip_r=False):
    """Sign msg with a secret key (66 bytes).

    flip_p and flip_r produce invalid signatures, by negating the public key or
    the nonce point."""
    assert len(seckey) == ELEMENT_SIZE
    d = int.from_bytes(seckey, 'big')
    assert 0 < d < ORDER
    point = point_mul(d, G)
    if (point[1] % 2 == 1) != flip_p:
        d = ORDER - d
    pubkey = point[0].to_bytes(ELEMENT_SIZE, 'big')
    # The nonce comes from 1024 bits of hash output, so its bias is negligible
    # after the reduction modulo the 521-bit order.
    t = tagged_hash("P521Schnorr/aux", d.to_bytes(ELEMENT_SIZE, 'big') + aux)
    wide = b''.join(tagged_hash("P521Schnorr/nonce", bytes([i]) + t + pubkey + msg) for i in range(2))
    k = int.from_bytes(wide, 'big') % ORDER
    assert k != 0
    R = point_mul(k, G)
    if (R[1] % 2 == 1) != flip_r:
        k = ORDER - k
    r = R[0].to_bytes(ELEMENT_SIZE, 'big')
    e = int.from_bytes(tagged_hash("P521Schnorr/challenge", r + pubkey + msg), 'big')
    return r + ((k + e * d) % ORDER).to_bytes(ELEMENT_SIZE, 'big')


class TestFrameworkP521(unittest.TestCase):
    def test_curve(self):
        self.assertEqual((GY * GY - GX**3 + 3 * GX - B) % P, 0)
        self.assertIs(point_mul(ORDER, G), INFINITY)
        self.assertEqual(point_mul(ORDER - 1, G), (GX, P - GY))

    def test_sign_verify(self):
        for i in range(4):
            seckey, pubkey = generate_key(bytes([i]))
            msg = hashlib.sha256(bytes([i])).digest()
            sig = sign_schnorr(seckey, msg)
            self.assertTrue(verify_schnorr(pubkey, sig, msg))
            self.assertFalse(verify_schnorr(pubkey, sig, msg + b'\x00'))
            self.assertFalse(verify_schnorr(pubkey, sign_schnorr(seckey, msg, flip_p=True), msg))
            self.assertFalse(verify_schnorr(pubkey, sign_schnorr(seckey, msg, flip_r=True), msg))
            for pos in (0, 65, 66, 131):
                bad = bytearray(sig)
                bad[pos] ^= 1
                self.assertFalse(verify_schnorr(pubkey, bytes(bad), msg))

    def test_known_answer(self):
        # The first stored vector: secret key 1, a 32-byte message, default aux.
        # Fixes the exact output of the signer, including its 1024-bit nonce.
        seckey = (1).to_bytes(ELEMENT_SIZE, 'big')
        pubkey = bytes.fromhex("00c6858e06b70404e9cd9e3ecb662395b4429c648139053fb521f828af606b4d3dbaa14b5e77efe75928fe1dc127a2ffa8de3348b3c1856a429bf97e7e31c2e5bd66")
        msg = bytes.fromhex("8b88b43905a9709b2866ba9d1360f5455357966d7b37bfe25d40d5b6b52f1454")
        expected = bytes.fromhex("01c69a48c43c52bfddb33b32cb5a87b507de5b33f8c8c6af72f3feb0794464979e63241c9e82c8f1fb99e21121ba66d5868a812e8df5cb0001224d0ae118d25442f000efdbdd3d58d2d3b488254bddb7e448c2f2e63ef44e4abc039728315a3332b3ca710d5e7486a8f367d04a2eb52605d93abd3a07316c5c66dabd1c9ac70cdee22762")
        self.assertEqual(compute_xonly_pubkey(seckey)[0], pubkey)
        self.assertEqual(sign_schnorr(seckey, msg), expected)
        self.assertTrue(verify_schnorr(pubkey, expected, msg))

    def test_nonce_binds_message(self):
        seckey, _ = generate_key(b'\x00')
        sig1 = sign_schnorr(seckey, b'message one')
        sig2 = sign_schnorr(seckey, b'message two')
        self.assertNotEqual(sig1[:ELEMENT_SIZE], sig2[:ELEMENT_SIZE])
        self.assertNotEqual(sig1, sig2)

    def test_vectors(self):
        path = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'src', 'test', 'data', 'p521_schnorr_vectors.json')
        if not os.path.exists(path):
            self.skipTest("vector file not found")
        with open(path, encoding='utf-8') as f:
            vectors = json.load(f)
        self.assertEqual(len(vectors), 64)
        for vec in vectors:
            result = verify_schnorr(bytes.fromhex(vec['pubkey']), bytes.fromhex(vec['sig']), bytes.fromhex(vec['msg']))
            self.assertEqual(result, vec['valid'], vec['comment'])

    def test_lift_x(self):
        # A valid x: the generator, with an even Y coordinate.
        self.assertEqual(lift_x(GX), (GX, GY if GY % 2 == 0 else P - GY))
        point = lift_x(0)
        self.assertIsNotNone(point)
        self.assertEqual(point[1] % 2, 0)
        # x = p is out of range, although x reduced modulo p is on the curve.
        self.assertIsNone(lift_x(P))
        self.assertIsNone(lift_x(P + GX))
        # An x whose right-hand side is not a square has no point.
        found = False
        for x in range(1, 100):
            c = (x**3 - 3 * x + B) % P
            if pow(c, (P - 1) // 2, P) == P - 1:
                self.assertIsNone(lift_x(x))
                found = True
                break
        self.assertTrue(found)

    def test_generate_key_width(self):
        # Derived secrets must use the whole range: with 24 seeds, one of them
        # is above 2^520 unless the derivation is narrower than the order.
        widest = 0
        for i in range(24):
            seckey, pubkey = generate_key(bytes([i]))
            d = int.from_bytes(seckey, 'big')
            self.assertTrue(0 < d < ORDER)
            widest = max(widest, d)
        self.assertGreater(widest, 2**520)
