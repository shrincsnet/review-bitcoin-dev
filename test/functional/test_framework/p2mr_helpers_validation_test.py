#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Input validation of the P2MR test helpers must survive python -O.

Run with: python3 test/functional/test_framework/p2mr_helpers_validation_test.py"""
from collections import namedtuple
import os
import subprocess
import sys
import unittest

FUNCTIONAL_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, FUNCTIONAL_DIR)

from test_framework import p2mr  # noqa: E402

FakeShrincsKey = namedtuple("FakeShrincsKey", "pubkey")
SHRINCS_KEY = FakeShrincsKey(bytes(48))


class P2MRHelperValidationTest(unittest.TestCase):
    def test_hybrid_pubkey_accepts_correct_lengths(self):
        key = p2mr.pqc_hybrid_secp256k1_pubkey(SHRINCS_KEY, bytes(66), bytes(32))
        self.assertEqual(len(key), 147)

    def test_hybrid_pubkey_rejects_wrong_lengths(self):
        for p521_len, secp_len in ((65, 32), (67, 32), (66, 31), (66, 33)):
            with self.assertRaises(ValueError):
                p2mr.pqc_hybrid_secp256k1_pubkey(SHRINCS_KEY, bytes(p521_len), bytes(secp_len))

    def test_sign_secp256k1_message_length(self):
        seckey, _ = p2mr.generate_secp256k1_key(b"validation test")
        self.assertEqual(len(p2mr.sign_secp256k1(seckey, bytes(32))), 64)
        for n in (0, 31, 33):
            with self.assertRaises(ValueError):
                p2mr.sign_secp256k1(seckey, bytes(n))

    def test_checks_survive_optimized_mode(self):
        code = (
            "import sys\n"
            "sys.path.insert(0, %r)\n"
            "from test_framework import p2mr\n"
            "class K:\n"
            "    pubkey = bytes(48)\n"
            "def raises(f):\n"
            "    try:\n"
            "        f()\n"
            "    except ValueError:\n"
            "        return True\n"
            "    return False\n"
            "seckey, _ = p2mr.generate_secp256k1_key(b'x')\n"
            "assert_ = lambda c: None if c else sys.exit(1)\n"
            "for a, b in ((65, 32), (67, 32), (66, 31), (66, 33)):\n"
            "    if not raises(lambda: p2mr.pqc_hybrid_secp256k1_pubkey(K, bytes(a), bytes(b))):\n"
            "        sys.exit(1)\n"
            "for n in (31, 33):\n"
            "    if not raises(lambda: p2mr.sign_secp256k1(seckey, bytes(n))):\n"
            "        sys.exit(1)\n"
        ) % FUNCTIONAL_DIR
        result = subprocess.run([sys.executable, "-O", "-c", code], capture_output=True)
        self.assertEqual(result.returncode, 0, result.stderr.decode())


if __name__ == "__main__":
    unittest.main()
