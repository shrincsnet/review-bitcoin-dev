#!/usr/bin/env python3
# Copyright (c) 2026-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or http://www.opensource.org/licenses/mit-license.php.
"""Test how the node handles P2MR spends: packages, relay, mining, size, versions and decodescript."""
from test_framework.crypto import p521
from test_framework.messages import (
    COutPoint,
    CTransaction,
    CTxIn,
    CTxInWitness,
    CTxOut,
)
from test_framework.p2mr import (
    KEY_TYPE_SHRINCS,
    LEAF_VERSION_ECC,
    LEAF_VERSION_PQC,
    ShrincsKey,
    p2mr_construct,
    p2mr_control_block,
    p2mr_sighash,
    pqc_shrincs_pubkey,
    sign_ecc,
    sign_pqc_shrincs,
)
from test_framework.script import (
    CScript,
    OP_CHECKSIG,
    SIGHASH_ALL,
)
from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import (
    assert_equal,
    assert_raises_rpc_error,
)
from test_framework.wallet import MiniWallet

ACTIVATION_HEIGHT = 120
AMOUNT = 100_000
FEE = 20_000


class P2MRNodeSurfaceTest(BitcoinTestFramework):
    def set_test_params(self):
        self.num_nodes = 3
        self.setup_clean_chain = True
        _, tripwire_pubkey = p521.generate_key(b"tripwire")
        p2mr_args = [
            f"-testactivationheight=p2mr@{ACTIVATION_HEIGHT}",
            f"-testp2mrtripwirekey={tripwire_pubkey.hex()}",
            "-acceptnonstdtxn=0",
        ]
        self.extra_args = [p2mr_args, p2mr_args, ["-acceptnonstdtxn=0"]]
        # Stateless SHRINCS signing is slow in Python.
        self.rpc_timeout = 240

    def fund(self, scripts):
        """Pay AMOUNT to each script in one transaction. Returns (outpoint, output) pairs."""
        tx = self.wallet.create_self_transfer(fee_rate=0)["tx"]
        tx.vout[0].nValue -= AMOUNT * len(scripts) + FEE
        for script in scripts:
            tx.vout.append(CTxOut(AMOUNT, script))
        self.wallet.sendrawtransaction(from_node=self.nodes[0], tx_hex=tx.serialize().hex())
        return [(COutPoint(tx.txid_int, 1 + i), tx.vout[1 + i]) for i in range(len(scripts))]

    def make_spend(self, funded, name, version, dest, stateless=False):
        """Spend a funded output through the "pqc" or "ecc" leaf of the tree."""
        outpoint, spent = funded
        leaf = self.tree.leaves[name]
        tx = CTransaction()
        tx.version = version
        tx.vin = [CTxIn(outpoint, nSequence=0xfffffffd)]
        tx.vout = [CTxOut(AMOUNT - FEE, dest)]
        if name == "pqc":
            sighash = p2mr_sighash(tx, [spent], SIGHASH_ALL, 0, leaf, key_version=KEY_TYPE_SHRINCS)
            sig = sign_pqc_shrincs(self.shrincs, sighash, SIGHASH_ALL, stateless=stateless)
        else:
            sighash = p2mr_sighash(tx, [spent], 0, 0, leaf)
            sig = sign_ecc(self.p521_seckey, sighash)
        tx.wit.vtxinwit = [CTxInWitness()]
        tx.wit.vtxinwit[0].scriptWitness.stack = [sig, bytes(leaf.script), p2mr_control_block(leaf)]
        return tx

    def submit_and_check_size(self, tx):
        """Check the size the node reports, before and after admission. Returns the txid."""
        node = self.nodes[0]
        weight = 3 * len(tx.serialize_without_witness()) + len(tx.serialize_with_witness())
        vsize = (weight + 3) // 4
        res = node.testmempoolaccept([tx.serialize().hex()])[0]
        assert res["allowed"], res
        assert_equal(res["vsize"], vsize)
        txid = node.sendrawtransaction(tx.serialize().hex())
        entry = node.getmempoolentry(txid)
        assert_equal(entry["weight"], weight)
        assert_equal(entry["vsize"], vsize)
        return txid

    def run_test(self):
        node = self.nodes[0]
        self.wallet = MiniWallet(node)
        self.shrincs = ShrincsKey(b"one", depth=60)
        self.p521_seckey, p521_pubkey = p521.generate_key(b"one")
        self.tree = p2mr_construct([
            ("pqc", CScript([pqc_shrincs_pubkey(self.shrincs), OP_CHECKSIG]), LEAF_VERSION_PQC),
            ("ecc", CScript([p521_pubkey, OP_CHECKSIG]), LEAF_VERSION_ECC),
        ])
        p2mr_script = self.tree.scriptPubKey

        self.log.info("decodescript of a P2MR output: no wrappers, and a valid bech32m address")
        decoded = node.decodescript(p2mr_script.hex())
        assert_equal(decoded["type"], "witness_v2_p2mr")
        assert "p2sh" not in decoded
        assert "segwit" not in decoded
        assert decoded["address"].startswith("bcrt1z")
        assert_equal(len(decoded["address"]), 64)
        valid = node.validateaddress(decoded["address"])
        assert valid["isvalid"]
        assert_equal(valid["scriptPubKey"], p2mr_script.hex())
        assert_equal(len(bytes(p2mr_script)), 34)

        self.generate(self.wallet, 110)
        self.generate(node, ACTIVATION_HEIGHT + 5 - node.getblockcount())

        self.log.info("Relay, size and block template selection of standard spends")
        funded = self.fund([p2mr_script] * 7)
        self.generate(node, 1)
        dest = self.wallet.get_output_script()
        relayed = [
            self.make_spend(funded[0], "pqc", 2, dest),
            self.make_spend(funded[1], "ecc", 2, dest),
            self.make_spend(funded[2], "pqc", 2, dest, stateless=True),
            # Transaction versions 1 and a standalone 3.
            self.make_spend(funded[3], "pqc", 1, dest),
            self.make_spend(funded[4], "ecc", 3, dest),
        ]
        txids = [self.submit_and_check_size(tx) for tx in relayed]
        # The stateless signature makes the largest of them.
        assert relayed[2].get_vsize() > relayed[0].get_vsize() > relayed[1].get_vsize()
        self.sync_mempools([self.nodes[0], self.nodes[1]])
        assert_equal(sorted(self.nodes[1].getrawmempool()), sorted(txids))
        self.generate(node, 1, sync_fun=self.sync_blocks)
        for n in self.nodes:
            assert_equal(n.getrawmempool(), [])
        for i in range(5):
            assert node.gettxout(funded[i][0].hash.to_bytes(32, "big").hex(), funded[i][0].n) is None
        for txid in txids:
            assert node.getrawtransaction(txid, True)["confirmations"] >= 1

        self.log.info("A version 3 child above 1000 vbytes is rejected, a small one is accepted")
        parent = self.make_spend(funded[5], "pqc", 3, p2mr_script)
        self.submit_and_check_size(parent)
        parent_out = (COutPoint(parent.txid_int, 0), parent.vout[0])
        big_child = self.make_spend(parent_out, "pqc", 3, dest, stateless=True)
        assert big_child.get_vsize() > 1000
        assert_raises_rpc_error(-26, "TRUC-violation", node.sendrawtransaction, big_child.serialize().hex())
        small_child = self.make_spend(parent_out, "ecc", 3, dest)
        assert small_child.get_vsize() <= 1000
        small_txid = node.sendrawtransaction(small_child.serialize().hex())
        assert small_txid in node.getrawmempool()
        self.generate(node, 1, sync_fun=self.sync_blocks)
        assert_equal(node.getrawmempool(), [])

        self.log.info("A child-with-parents package: an ECC leaf parent and a PQC leaf child")
        pkg_parent = self.make_spend(funded[6], "ecc", 2, p2mr_script)
        pkg_child = self.make_spend((COutPoint(pkg_parent.txid_int, 0), pkg_parent.vout[0]), "pqc", 2, dest)
        res = node.submitpackage([pkg_parent.serialize().hex(), pkg_child.serialize().hex()])
        assert_equal(res["package_msg"], "success")
        assert_equal(sorted(res["tx-results"].keys()), sorted([pkg_parent.wtxid_hex, pkg_child.wtxid_hex]))
        mempool = node.getrawmempool()
        assert pkg_parent.txid_hex in mempool
        assert pkg_child.txid_hex in mempool
        self.generate(node, 1, sync_fun=self.sync_blocks)
        assert_equal(node.getrawmempool(), [])


if __name__ == '__main__':
    P2MRNodeSurfaceTest(__file__).main()
