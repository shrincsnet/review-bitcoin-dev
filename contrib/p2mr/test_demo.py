#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Tests for the helpers of contrib/p2mr/demo.py."""
import os
import subprocess
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.realpath(__file__)))

import demo  # noqa: E402


class DemoHelpersTest(unittest.TestCase):
    def test_block_height_accepts_int(self):
        self.assertEqual(demo.block_height(1), 1)
        self.assertEqual(demo.block_height(0), 0)

    def test_block_height_rejects_non_int(self):
        for bad in (True, False, 1.0, "1", None, [1]):
            with self.assertRaises(SystemExit):
                demo.block_height(bad)

    @unittest.skipUnless(hasattr(os, "killpg"), "needs POSIX process groups")
    def test_kill_group_stops_child(self):
        proc = subprocess.Popen("sleep 30", shell=True, start_new_session=True)
        self.assertIsNone(proc.poll())
        demo.kill_group(proc)
        self.assertIsNotNone(proc.poll())
        # Killing an already finished child is a no-op.
        demo.kill_group(proc)

    @unittest.skipUnless(hasattr(os, "killpg"), "needs POSIX process groups")
    def test_run_mine_cmd(self):
        children = []
        demo.run_mine_cmd("true", children)
        self.assertEqual(children, [])
        with self.assertRaises(subprocess.CalledProcessError):
            demo.run_mine_cmd("false", children)
        self.assertEqual(children, [])


if __name__ == "__main__":
    unittest.main()
