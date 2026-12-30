#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test that utxoupdatepsbt fills in a confirmed P2MR (witness v2) input.

The node has no transaction index, and the funding transaction is confirmed, so
the input can only be found in the UTXO set. Such an input gets its
witness_utxo only if its output counts as a segwit output, whatever the
witness version.
"""
from decimal import Decimal

from test_framework.blocktools import COINBASE_MATURITY
from test_framework.messages import COIN
from test_framework.script import (
    CScript,
    OP_2,
)
from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import assert_equal
from test_framework.wallet import MiniWallet

AMOUNT = 100_000


class UtxoUpdatePSBTP2MRTest(BitcoinTestFramework):
    def set_test_params(self):
        self.num_nodes = 1
        self.setup_clean_chain = True

    def run_test(self):
        node = self.nodes[0]
        self.wallet = MiniWallet(node)
        self.generate(self.wallet, COINBASE_MATURITY + 1)

        # A witness v2 program: OP_2 followed by a push of 32 bytes.
        script = CScript([OP_2, bytes(32)])
        assert_equal(script.hex(), "5220" + "00" * 32)

        self.log.info("Fund and confirm a witness v2 output, without a transaction index")
        funded = self.wallet.send_to(from_node=node, scriptPubKey=script, amount=AMOUNT)
        self.generate(node, 1)
        assert_equal(node.getrawmempool(), [])
        assert node.gettxout(funded["txid"], funded["sent_vout"]) is not None

        self.log.info("utxoupdatepsbt attaches witness_utxo to the confirmed input")
        psbt = node.createpsbt([{"txid": funded["txid"], "vout": funded["sent_vout"]}], [{"data": "00"}])
        before = node.decodepsbt(psbt)["inputs"][0]
        assert "witness_utxo" not in before

        updated = node.utxoupdatepsbt(psbt)
        after = node.decodepsbt(updated)["inputs"][0]
        assert "witness_utxo" in after
        assert "non_witness_utxo" not in after
        assert_equal(after["witness_utxo"]["scriptPubKey"]["hex"], script.hex())
        assert_equal(after["witness_utxo"]["amount"], Decimal(AMOUNT) / COIN)


if __name__ == '__main__':
    UtxoUpdatePSBTP2MRTest(__file__).main()
