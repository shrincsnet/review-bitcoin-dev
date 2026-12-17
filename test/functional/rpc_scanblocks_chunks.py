#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test that scanblocks works across its internal 10,000-block chunk boundary."""

from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import assert_equal


class ScanBlocksChunksTest(BitcoinTestFramework):
    def set_test_params(self):
        self.num_nodes = 1
        self.extra_args = [["-blockfilterindex=1"]]

    def run_test(self):
        node = self.nodes[0]
        self.generate(node, 10050)
        self.wait_until(lambda: node.getindexinfo()["basic block filter index"]["synced"])

        tip = node.getblockcount()
        res = node.scanblocks("start", ["raw(51)"], 0, tip)
        assert_equal(res["from_height"], 0)
        assert_equal(res["to_height"], tip)
        assert res["completed"]


if __name__ == '__main__':
    ScanBlocksChunksTest(__file__).main()
