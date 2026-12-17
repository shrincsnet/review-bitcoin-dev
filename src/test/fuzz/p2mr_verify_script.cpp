// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <crypto/shrincs.h>
#include <primitives/transaction.h>
#include <script/interpreter.h>
#include <script/script.h>
#include <script/script_error.h>
#include <test/fuzz/FuzzedDataProvider.h>
#include <test/fuzz/fuzz.h>
#include <test/fuzz/util.h>
#include <uint256.h>
#include <util/check.h>

#include <cstdint>
#include <optional>
#include <span>
#include <vector>

FUZZ_TARGET(shrincs_verify)
{
    FuzzedDataProvider provider(buffer.data(), buffer.size());
    std::vector<unsigned char> pubkey;
    if (provider.ConsumeBool()) {
        // Usually a correctly sized key, so the checks after the size check are reached.
        pubkey = provider.ConsumeBytes<unsigned char>(shrincs::PUBKEY_SIZE);
    } else {
        pubkey = ConsumeRandomLengthByteVector(provider, 2 * shrincs::PUBKEY_SIZE);
    }
    const std::vector<unsigned char> ctx{ConsumeRandomLengthByteVector(provider, 2 * shrincs::CONTEXT_SIZE_MAX + 1)};
    const std::vector<unsigned char> message{ConsumeRandomLengthByteVector(provider, 128)};
    std::vector<unsigned char> sig{ConsumeRandomLengthByteVector(provider, 8192)};
    if (provider.ConsumeBool() && !sig.empty()) {
        // Pick between the stateless indicator and an arbitrary stateful leaf height.
        sig[0] = provider.ConsumeBool() ? 255 : provider.ConsumeIntegral<uint8_t>();
    }

    const bool first{shrincs::Verify(message, sig, ctx, pubkey)};
    const bool second{shrincs::Verify(message, sig, ctx, pubkey)};
    Assert(first == second);
}

FUZZ_TARGET(p2mr_verify_script)
{
    FuzzedDataProvider provider(buffer.data(), buffer.size());

    const std::optional<CMutableTransaction> tx_opt{[&]() -> std::optional<CMutableTransaction> {
        CMutableTransaction tx{ConsumeTransaction(provider, std::nullopt)};
        if (tx.vin.empty()) return std::nullopt;
        return tx;
    }()};
    if (!tx_opt) return;
    const CMutableTransaction& tx{*tx_opt};
    const unsigned int in_index{provider.ConsumeIntegralInRange<unsigned int>(0, tx.vin.size() - 1)};
    const CAmount amount{ConsumeMoney(provider)};

    // Leaf script, and a control block whose first byte selects the leaf version.
    const CScript leaf_script{ConsumeScript(provider)};
    const uint8_t leaf_version{provider.PickValueInArray<uint8_t>({P2MR_LEAF_PQC, P2MR_LEAF_ECC})};
    std::vector<unsigned char> control{static_cast<unsigned char>(leaf_version | provider.ConsumeIntegralInRange<int>(0, 1))};
    const size_t node_count{provider.ConsumeIntegralInRange<size_t>(0, 3)};
    for (size_t i = 0; i < node_count; ++i) {
        std::vector<unsigned char> node{provider.ConsumeBytes<unsigned char>(TAPROOT_CONTROL_NODE_SIZE)};
        node.resize(TAPROOT_CONTROL_NODE_SIZE);
        control.insert(control.end(), node.begin(), node.end());
    }

    // Commit the output to the leaf so that script execution is actually reached.
    const uint256 leaf_hash{ComputeTapleafHash(control[0] & TAPROOT_LEAF_MASK, std::span<const unsigned char>{leaf_script.data(), leaf_script.size()})};
    const uint256 root{ComputeP2MRMerkleRoot(control, leaf_hash)};
    CScript script_pubkey;
    script_pubkey << OP_2 << ToByteVector(root);

    CScriptWitness witness;
    const size_t extra_items{provider.ConsumeIntegralInRange<size_t>(0, 6)};
    for (size_t i = 0; i < extra_items; ++i) {
        witness.stack.push_back(ConsumeRandomLengthByteVector(provider, 512));
    }
    witness.stack.emplace_back(leaf_script.begin(), leaf_script.end());
    witness.stack.push_back(control);

    std::vector<CTxOut> spent_outputs(tx.vin.size(), CTxOut{amount, script_pubkey});
    PrecomputedTransactionData txdata;
    txdata.Init(tx, std::move(spent_outputs), /*force=*/true);
    const MutableTransactionSignatureChecker checker{&tx, in_index, amount, txdata, MissingDataBehavior::FAIL};

    const script_verify_flags base_flags{SCRIPT_VERIFY_P2SH | SCRIPT_VERIFY_WITNESS | SCRIPT_VERIFY_TAPROOT | SCRIPT_VERIFY_P2MR};
    const script_verify_flags ecc_disabled_flags{base_flags | SCRIPT_VERIFY_P2MR_ECC_DISABLED};

    ScriptError err_a{SCRIPT_ERR_OK};
    ScriptError err_b{SCRIPT_ERR_OK};
    const bool ok_a{VerifyScript(CScript{}, script_pubkey, &witness, base_flags, checker, &err_a)};
    const bool ok_b{VerifyScript(CScript{}, script_pubkey, &witness, base_flags, checker, &err_b)};
    Assert(ok_a == ok_b);
    Assert(err_a == err_b);

    ScriptError err_disabled{SCRIPT_ERR_OK};
    const bool ok_disabled{VerifyScript(CScript{}, script_pubkey, &witness, ecc_disabled_flags, checker, &err_disabled)};
    // Disabling ECC leaves can only reject more scripts, never accept more.
    Assert(!ok_disabled || ok_a);
}
