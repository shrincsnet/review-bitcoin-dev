#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Unit tests for the helpers of the P2MR demo script."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.realpath(__file__)))

import demo  # noqa: E402


class DemoHelpersTest(unittest.TestCase):
    def test_split_cli_rejects_empty(self):
        for value in ("", "   "):
            with self.assertRaises(SystemExit):
                demo.split_cli(value)
        self.assertEqual(demo.split_cli("bitcoin-cli -regtest"), ["bitcoin-cli", "-regtest"])

    def test_all_decimal_txid_stays_text(self):
        txid = "1" * 64
        parsed = demo.parse_cli_output(txid + "\n")
        self.assertIsInstance(parsed, str)
        self.assertEqual(int(parsed, 16), int(txid, 16))

    def test_objects_and_arrays_are_parsed(self):
        self.assertEqual(demo.parse_cli_output('{"a": 1}'), {"a": 1})
        self.assertEqual(demo.parse_cli_output("[1, 2]"), [1, 2])

    def test_block_height(self):
        self.assertEqual(demo.block_height("100"), 100)
        self.assertEqual(demo.block_height(100), 100)
        with self.assertRaises(SystemExit):
            demo.block_height("abc")

    def test_wait_ignores_lowered_tip(self):
        heights = iter([99, 100, 101])
        sleeps = []
        demo.wait_for_height_above(lambda: next(heights), 100, sleep=sleeps.append)
        self.assertEqual(len(sleeps), 2)

    def test_wait_with_string_height(self):
        heights = iter(["100", "101"])
        sleeps = []
        demo.wait_for_height_above(lambda: demo.block_height(next(heights)), 100, sleep=sleeps.append)
        self.assertEqual(len(sleeps), 1)


if __name__ == "__main__":
    unittest.main()
