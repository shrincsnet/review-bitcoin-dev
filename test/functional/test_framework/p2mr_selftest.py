#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Checks of the hash type validation in the P2MR test signing helpers.

Run from test/functional: python3 -m unittest test_framework.p2mr_selftest"""
import unittest

from . import p2mr

VALID = [0x01, 0x02, 0x03, 0x81, 0x82, 0x83]
INVALID = [0x00, 0x04, 0x80, 0x84, 0xff]


class FakeShrincsKey:
    """Counts signatures like ShrincsKey, without the cost of real signing."""

    def __init__(self):
        self.counter = 0

    def sign(self, msg, *, stateless=False):
        if not stateless:
            self.counter += 1
        return b"sig"


class P2MRHashTypeTest(unittest.TestCase):
    def test_pqc_shrincs_rejects_before_state_change(self):
        key = FakeShrincsKey()
        for ht in INVALID:
            with self.assertRaises(ValueError):
                p2mr.sign_pqc_shrincs(key, bytes(32), ht)
        self.assertEqual(key.counter, 0)
        for ht in VALID:
            self.assertEqual(p2mr.sign_pqc_shrincs(key, bytes(32), ht), b"sig" + bytes([ht]))
        self.assertEqual(key.counter, len(VALID))

    def test_pqc_hybrids_reject_before_state_change(self):
        key = FakeShrincsKey()
        for ht in INVALID:
            with self.assertRaises(ValueError):
                p2mr.sign_pqc_hybrid(key, bytes(66), bytes(32), ht)
            with self.assertRaises(ValueError):
                p2mr.sign_pqc_hybrid_secp256k1(key, bytes(66), bytes(32), bytes(32), ht)
        self.assertEqual(key.counter, 0)

    def test_ecc_helpers_reject_undefined_values(self):
        for ht in [0x04, 0x80, 0x84, 0xff]:
            with self.assertRaises(ValueError):
                p2mr.sign_ecc(bytes(66), bytes(32), ht)
            with self.assertRaises(ValueError):
                p2mr.sign_ecc_hybrid_secp256k1(bytes(66), bytes(32), bytes(32), ht)

    def test_check_accepts_default_only_when_allowed(self):
        p2mr.check_hash_type(0, allow_default=True)
        with self.assertRaises(ValueError):
            p2mr.check_hash_type(0)
        for ht in VALID:
            p2mr.check_hash_type(ht)
            p2mr.check_hash_type(ht, allow_default=True)


if __name__ == "__main__":
    unittest.main()
