#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Negative checks of the input validation in the P2MR test-framework helpers.

Run directly: python3 test/functional/test_framework/p2mr_helper_checks.py"""
import os
import sys
import unittest
from types import SimpleNamespace

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from test_framework import p2mr  # noqa: E402
from test_framework.crypto import p521  # noqa: E402


class P2MRHelperValidationTest(unittest.TestCase):
    def test_tripwire_script_key_checks(self):
        good = bytes(p521.PUBKEY_SIZE)
        p2mr.p2mr_tripwire_script(good)
        for bad in (good[:-1], good + b"\x00", b"", 1):
            with self.assertRaises(AssertionError):
                p2mr.p2mr_tripwire_script(bad)

    def test_hybrid_pubkey_length_checks(self):
        shrincs_key = SimpleNamespace(pubkey=bytes(48))
        good = bytes(p521.PUBKEY_SIZE)
        self.assertEqual(len(p2mr.pqc_hybrid_pubkey(shrincs_key, good)), 115)
        for bad in (good[:-1], good + b"\x00"):
            with self.assertRaises(AssertionError):
                p2mr.pqc_hybrid_pubkey(shrincs_key, bad)
        with self.assertRaises(AssertionError):
            p2mr.pqc_hybrid_pubkey(SimpleNamespace(pubkey=bytes(47)), good)

    def test_odd_leaf_version_rejected(self):
        odd = p2mr.P2MRLeafInfo(b"", 0xc5, b"", b"")
        even = p2mr.P2MRLeafInfo(b"", 0xc4, b"", b"")
        self.assertEqual(p2mr.p2mr_control_block(even), bytes([0xc5]))
        with self.assertRaises(AssertionError):
            p2mr.p2mr_control_block(odd)
        with self.assertRaises(AssertionError):
            p2mr.p2mr_sighash(None, None, 0, 0, odd)


if __name__ == "__main__":
    unittest.main()
