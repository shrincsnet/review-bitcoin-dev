#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test startup validation of -testp2mrtripwirekey."""

from test_framework.test_framework import BitcoinTestFramework
from test_framework.test_node import ErrorMatch

# 66-byte key with the last byte changed to 0x03; the x coordinate is not on the curve.
OFF_CURVE_KEY = "0000bfe86a12f143db5220fa5bd86835014a0e76e7cfa755febe50605ecd89c1b25cec53c71b436fe869b5f23ef380e0b85791fde78ff190f76f9341a05414474a03"


class P2MRTripwireKeyTest(BitcoinTestFramework):
    def set_test_params(self):
        self.num_nodes = 1
        self.setup_clean_chain = True

    def run_test(self):
        self.log.info("A key that is not a valid P-521 x-only public key is rejected at startup")
        self.stop_node(0)
        self.nodes[0].assert_start_raises_init_error(
            extra_args=[f"-testp2mrtripwirekey={OFF_CURVE_KEY}"],
            expected_msg="-testp2mrtripwirekey is not a valid P-521 x-only public key",
            match=ErrorMatch.PARTIAL_REGEX,
        )


if __name__ == '__main__':
    P2MRTripwireKeyTest(__file__).main()
