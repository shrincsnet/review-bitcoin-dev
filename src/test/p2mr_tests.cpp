// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <addresstype.h>
#include <chainparams.h>
#include <core_io.h>
#include <crypto/p521.h>
#include <crypto/sha512.h>
#include <crypto/shrincs.h>
#include <key.h>
#include <key_io.h>
#include <policy/policy.h>
#include <primitives/transaction.h>
#include <pubkey.h>
#include <script/interpreter.h>
#include <script/p2mr.h>
#include <script/script_error.h>
#include <script/sigcache.h>
#include <script/signingprovider.h>
#include <script/solver.h>
#include <streams.h>
#include <test/data/p2mr_hybrid_secp256k1_vectors.json.h>
#include <test/data/p2mr_script_vectors.json.h>
#include <test/util/json.h>
#include <test/util/setup_common.h>
#include <univalue.h>
#include <util/chaintype.h>
#include <util/strencodings.h>

#include <boost/test/unit_test.hpp>

#include <optional>
#include <string>
#include <vector>

BOOST_FIXTURE_TEST_SUITE(p2mr_tests, BasicTestingSetup)

namespace {
/** The script error of a spend under some flags, or nothing if it is valid. */
std::optional<std::string> ScriptResult(const CTransaction& tx, const CTxOut& prevout, script_verify_flags flags)
{
    PrecomputedTransactionData txdata;
    txdata.Init(tx, std::vector<CTxOut>{prevout});
    ScriptError serror;
    const bool ok{VerifyScript(tx.vin[0].scriptSig, prevout.scriptPubKey, &tx.vin[0].scriptWitness, flags, TransactionSignatureChecker{&tx, 0, prevout.nValue, txdata, MissingDataBehavior::ASSERT_FAIL}, &serror)};
    BOOST_CHECK_EQUAL(ok, serror == SCRIPT_ERR_OK);
    if (ok) return std::nullopt;
    return ScriptErrorString(serror);
}

std::optional<std::string> OptionalString(const UniValue& value)
{
    if (value.isNull()) return std::nullopt;
    return value.get_str();
}

const script_verify_flags CONSENSUS_FLAGS{SCRIPT_VERIFY_P2SH | SCRIPT_VERIFY_DERSIG | SCRIPT_VERIFY_CHECKLOCKTIMEVERIFY | SCRIPT_VERIFY_CHECKSEQUENCEVERIFY | SCRIPT_VERIFY_WITNESS | SCRIPT_VERIFY_NULLDUMMY | SCRIPT_VERIFY_TAPROOT};
} // namespace

// The vectors are the spends of test/functional/feature_p2mr.py, which were checked
// against a node there: run it with TEST_DUMP_DIR set to make them again.
BOOST_AUTO_TEST_CASE(script_vectors)
{
    const UniValue vectors{read_json(json_tests::p2mr_script_vectors)};
    size_t valid{0}, ecc{0};
    for (const UniValue& vec : vectors.getValues()) {
        const std::string comment{vec["comment"].get_str()};
        CMutableTransaction mtx;
        BOOST_REQUIRE_MESSAGE(DecodeHexTx(mtx, vec["tx"].get_str()), comment);
        const CTransaction tx{mtx};
        CTxOut prevout;
        SpanReader{ParseHex(vec["prevout"].get_str())} >> prevout;
        const auto error{OptionalString(vec["error"])};
        const auto standard_error{OptionalString(vec["standard_error"])};
        const bool is_ecc{vec["ecc"].get_bool()};
        valid += !error;
        ecc += is_ecc;

        // Where P2MR is not active, anyone can spend the output, in a block only.
        BOOST_CHECK_MESSAGE(!ScriptResult(tx, prevout, CONSENSUS_FLAGS), comment);
        BOOST_CHECK_MESSAGE(ScriptResult(tx, prevout, STANDARD_SCRIPT_VERIFY_FLAGS) == ScriptErrorString(SCRIPT_ERR_DISCOURAGE_UPGRADABLE_WITNESS_PROGRAM), comment);
        // P2MR as a consensus rule, and with the standardness rules.
        BOOST_CHECK_MESSAGE(ScriptResult(tx, prevout, CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR) == error, comment);
        BOOST_CHECK_MESSAGE(ScriptResult(tx, prevout, STANDARD_SCRIPT_VERIFY_FLAGS | SCRIPT_VERIFY_P2MR) == standard_error, comment);
        // Once the Tripwire is tripped, every spend through the ECC leaf version fails, and nothing else changes.
        const auto disabled{ScriptResult(tx, prevout, CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_P2MR_ECC_DISABLED)};
        if (is_ecc) {
            BOOST_CHECK_MESSAGE(disabled == ScriptErrorString(SCRIPT_ERR_P2MR_ECC_DISABLED), comment);
            BOOST_CHECK_MESSAGE(MaySpendP2MREccLeaf(tx), comment);
        } else {
            BOOST_CHECK_MESSAGE(disabled == error, comment);
        }
        // The flag does nothing without the P2MR rules.
        BOOST_CHECK_MESSAGE(!ScriptResult(tx, prevout, CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR_ECC_DISABLED), comment);

        // The outputs are P2MR outputs, with a bech32m address of witness version 2.
        std::vector<std::vector<unsigned char>> solutions;
        BOOST_CHECK(Solver(prevout.scriptPubKey, solutions) == TxoutType::WITNESS_V2_P2MR);
        CTxDestination dest;
        BOOST_CHECK(ExtractDestination(prevout.scriptPubKey, dest));
        BOOST_CHECK(GetScriptForDestination(dest) == prevout.scriptPubKey);
    }
    BOOST_CHECK_GE(vectors.size(), 80U);
    BOOST_CHECK_GE(valid, 25U);
    BOOST_CHECK_GE(ecc, 20U);
}

// The vectors for other implementations of the key types with a secp256k1 part. They come
// from contrib/p2mr/gen_hybrid_secp256k1_vectors.py: run it to make them again.
BOOST_AUTO_TEST_CASE(hybrid_secp256k1_vectors)
{
    UniValue file;
    BOOST_REQUIRE(file.read(json_tests::p2mr_hybrid_secp256k1_vectors) && file.isObject());
    const UniValue& keys{file["keys"]};
    const auto secp256k1_pubkey{ParseHex(keys["secp256k1_pubkey"].get_str())};
    const auto p521_pubkey{ParseHex(keys["p521_pubkey"].get_str())};
    const auto shrincs_pubkey{ParseHex(keys["shrincs_pubkey"].get_str())};
    // Public keys go strongest first.
    std::vector<unsigned char> pqc_key{P2MR_PQC_KEY_HYBRID_SECP256K1};
    pqc_key.insert(pqc_key.end(), shrincs_pubkey.begin(), shrincs_pubkey.end());
    pqc_key.insert(pqc_key.end(), p521_pubkey.begin(), p521_pubkey.end());
    pqc_key.insert(pqc_key.end(), secp256k1_pubkey.begin(), secp256k1_pubkey.end());
    BOOST_CHECK_EQUAL(pqc_key.size(), P2MR_PQC_KEY_HYBRID_SECP256K1_SIZE);
    BOOST_CHECK_EQUAL(HexStr(pqc_key), keys["pqc_pubkey_0x07"].get_str());
    std::vector<unsigned char> ecc_key{p521_pubkey};
    ecc_key.insert(ecc_key.end(), secp256k1_pubkey.begin(), secp256k1_pubkey.end());
    BOOST_CHECK_EQUAL(ecc_key.size(), P2MR_ECC_KEY_HYBRID_SECP256K1_SIZE);
    BOOST_CHECK_EQUAL(HexStr(ecc_key), keys["ecc_pubkey_98"].get_str());

    SignatureCache signature_cache{DEFAULT_SIGNATURE_CACHE_BYTES};
    size_t valid{0};
    for (const UniValue& vec : file["vectors"].getValues()) {
        const std::string comment{vec["comment"].get_str()};
        CMutableTransaction mtx;
        BOOST_REQUIRE_MESSAGE(DecodeHexTx(mtx, vec["tx"].get_str()), comment);
        const CTransaction tx{mtx};
        CTxOut prevout;
        SpanReader{ParseHex(vec["prevouts"][0].get_str())} >> prevout;
        const auto error{OptionalString(vec["error"])};
        valid += !error;

        // The spend: as a consensus rule, as a standardness rule, and once the Tripwire is tripped.
        BOOST_CHECK_MESSAGE(ScriptResult(tx, prevout, CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR) == error, comment);
        BOOST_CHECK_MESSAGE(ScriptResult(tx, prevout, STANDARD_SCRIPT_VERIFY_FLAGS | SCRIPT_VERIFY_P2MR) == error, comment);
        const bool is_ecc{vec["leaf_version"].getInt<int>() == P2MR_LEAF_ECC};
        const auto disabled{ScriptResult(tx, prevout, CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR | SCRIPT_VERIFY_P2MR_ECC_DISABLED)};
        BOOST_CHECK_MESSAGE(disabled == (is_ecc ? ScriptErrorString(SCRIPT_ERR_P2MR_ECC_DISABLED) : error), comment);
        // With the signature cache: a second check gets its results from the cache.
        for (int i = 0; i < 2; ++i) {
            PrecomputedTransactionData txdata;
            txdata.Init(tx, std::vector<CTxOut>{prevout});
            ScriptError serror;
            const bool ok{VerifyScript(tx.vin[0].scriptSig, prevout.scriptPubKey, &tx.vin[0].scriptWitness, CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR, CachingTransactionSignatureChecker{&tx, 0, prevout.nValue, /*storeIn=*/true, signature_cache, txdata}, &serror)};
            BOOST_CHECK_MESSAGE(ok == !error, comment);
        }

        // The parts of the witness.
        const auto& stack{tx.vin[0].scriptWitness.stack};
        BOOST_REQUIRE_EQUAL(stack.size(), 3U);
        const auto pubkey{ParseHex(vec["pubkey"].get_str())};
        BOOST_CHECK(pubkey == (is_ecc ? ecc_key : pqc_key));
        const CScript leaf_script{CScript{} << pubkey << OP_CHECKSIG};
        BOOST_CHECK_EQUAL(HexStr(leaf_script), vec["leaf_script"].get_str());
        BOOST_CHECK(std::ranges::equal(stack[1], leaf_script));
        BOOST_CHECK_EQUAL(HexStr(stack[2]), vec["control_block"].get_str());
        const uint256 leaf_hash{ComputeTapleafHash(is_ecc ? P2MR_LEAF_ECC : P2MR_LEAF_PQC, leaf_script)};
        BOOST_CHECK_EQUAL(HexStr(leaf_hash), vec["leaf_hash"].get_str());
        BOOST_CHECK_EQUAL(HexStr(ComputeP2MRMerkleRoot(stack[2], leaf_hash)), vec["merkle_root"].get_str());
        BOOST_CHECK_EQUAL(HexStr(prevout.scriptPubKey), vec["script_pubkey"].get_str());

        // The signature message, with the key_version of the key type.
        const uint8_t hash_type{static_cast<uint8_t>(vec["hash_type"].getInt<int>())};
        const uint8_t key_version{static_cast<uint8_t>(vec["key_version"].getInt<int>())};
        BOOST_CHECK_EQUAL(key_version, is_ecc ? P2MR_ECC_KEY_VERSION_HYBRID_SECP256K1 : P2MR_PQC_KEY_HYBRID_SECP256K1);
        ScriptExecutionData execdata;
        execdata.m_annex_init = true;
        execdata.m_annex_present = false;
        execdata.m_tapleaf_hash_init = true;
        execdata.m_tapleaf_hash = leaf_hash;
        execdata.m_codeseparator_pos_init = true;
        execdata.m_codeseparator_pos = 0xFFFFFFFF;
        PrecomputedTransactionData txdata;
        txdata.Init(tx, std::vector<CTxOut>{prevout});
        uint256 sighash;
        BOOST_REQUIRE(SignatureHashSchnorr(sighash, execdata, tx, 0, hash_type, is_ecc ? SigVersion::P2MR_ECC : SigVersion::P2MR_PQC, txdata, MissingDataBehavior::ASSERT_FAIL, key_version));
        BOOST_CHECK_EQUAL(HexStr(sighash), vec["sighash"].get_str());

        // The signature is the parts, weakest first, then the hash type unless it is SIGHASH_DEFAULT.
        const auto secp256k1_msg{ParseHex(vec["secp256k1_msg"].get_str())};
        const auto secp256k1_sig{ParseHex(vec["secp256k1_sig"].get_str())};
        const auto p521_msg{ParseHex(vec["p521_msg"].get_str())};
        const auto p521_sig{ParseHex(vec["p521_sig"].get_str())};
        const auto shrincs_msg{is_ecc ? std::vector<unsigned char>{} : ParseHex(vec["shrincs_msg"].get_str())};
        const auto shrincs_sig{is_ecc ? std::vector<unsigned char>{} : ParseHex(vec["shrincs_sig"].get_str())};
        std::vector<unsigned char> sig{secp256k1_sig};
        sig.insert(sig.end(), p521_sig.begin(), p521_sig.end());
        sig.insert(sig.end(), shrincs_sig.begin(), shrincs_sig.end());
        if (hash_type != SIGHASH_DEFAULT) sig.push_back(hash_type);
        BOOST_CHECK(stack[0] == sig);
        BOOST_CHECK_EQUAL(HexStr(sig), vec["signature"].get_str());
        // Each part is a valid signature of its message.
        BOOST_CHECK(XOnlyPubKey{secp256k1_pubkey}.VerifySchnorr(uint256{secp256k1_msg}, secp256k1_sig));
        BOOST_CHECK(p521::VerifySchnorr(p521_msg, p521_sig, p521_pubkey));
        if (!is_ecc) BOOST_CHECK(shrincs::Verify(shrincs_msg, shrincs_sig, {}, shrincs_pubkey));
        // In the valid vectors, the messages follow the chained rule.
        if (!error) {
            std::vector<unsigned char> msg{sighash.begin(), sighash.end()};
            BOOST_CHECK(secp256k1_msg == msg);
            msg.insert(msg.end(), secp256k1_sig.begin(), secp256k1_sig.end());
            BOOST_CHECK(p521_msg == msg);
            msg.insert(msg.end(), p521_sig.begin(), p521_sig.end());
            if (!is_ecc) BOOST_CHECK(shrincs_msg == msg);
        }
    }
    BOOST_CHECK_GE(valid, 4U);
}

BOOST_AUTO_TEST_CASE(p521_signature_cache_entry)
{
    // A P-521 signature in a hybrid signature signs more than the signature message, so
    // the cache entry commits to the message and its size.
    SignatureCache cache{DEFAULT_SIGNATURE_CACHE_BYTES};
    const std::vector<unsigned char> sig(p521::SIGNATURE_SIZE, 1), pubkey(p521::PUBKEY_SIZE, 2);
    std::vector<unsigned char> msg(32, 3);
    uint256 entry32, entry96, entry96_other;
    cache.ComputeEntryP521(entry32, msg, sig, pubkey);
    msg.resize(96, 4);
    cache.ComputeEntryP521(entry96, msg, sig, pubkey);
    msg.back() = 5;
    cache.ComputeEntryP521(entry96_other, msg, sig, pubkey);
    BOOST_CHECK(entry32 != entry96);
    BOOST_CHECK(entry96 != entry96_other);
}

BOOST_AUTO_TEST_CASE(address)
{
    // The example address of BIP 360.
    SelectParams(ChainType::MAIN);
    const std::string address{"bc1zzmv50jjgxxhww6ve4g5zpewrkjqhr06fyujpm20tuezdlxmfphcqfc80ve"};
    const CTxDestination dest{DecodeDestination(address)};
    BOOST_REQUIRE(IsValidDestination(dest));
    const CScript script{GetScriptForDestination(dest)};
    BOOST_CHECK_EQUAL(script.size(), 34U);
    BOOST_CHECK_EQUAL(script[0], OP_2);
    std::vector<std::vector<unsigned char>> solutions;
    BOOST_CHECK(Solver(script, solutions) == TxoutType::WITNESS_V2_P2MR);
    BOOST_CHECK_EQUAL(GetTxnOutputType(TxoutType::WITNESS_V2_P2MR), "witness_v2_p2mr");
    CTxDestination extracted;
    BOOST_CHECK(ExtractDestination(script, extracted));
    BOOST_CHECK_EQUAL(EncodeDestination(extracted), address);
    // Other sizes of witness v2 programs are not P2MR.
    BOOST_CHECK(Solver(CScript{} << OP_2 << std::vector<unsigned char>(20), solutions) == TxoutType::WITNESS_UNKNOWN);
    SelectParams(ChainType::REGTEST);
}

BOOST_AUTO_TEST_CASE(tripwire)
{
    // The key is the first of SHA512("P2MR/Tripwire/P-521" || i) that is on the curve.
    std::optional<std::vector<unsigned char>> nums;
    for (unsigned char i = 0; !nums; ++i) {
        const std::string tag{"P2MR/Tripwire/P-521"};
        std::vector<unsigned char> candidate(p521::PUBKEY_SIZE, 0);
        CSHA512().Write(reinterpret_cast<const unsigned char*>(tag.data()), tag.size()).Write(&i, 1).Finalize(candidate.data() + 2);
        if (p521::IsValidPubKey(candidate)) nums = candidate;
    }
    BOOST_CHECK(std::ranges::equal(*nums, P2MR_TRIPWIRE_NUMS_KEY));

    // It is the Tripwire of every network, unless the test option replaces it.
    const CScript script{GetP2MRTripwireScript(P2MR_TRIPWIRE_NUMS_KEY)};
    BOOST_CHECK_EQUAL(script.size(), 34U);
    BOOST_CHECK_EQUAL(script[0], OP_2);
    for (const auto chain : {ChainType::MAIN, ChainType::TESTNET4, ChainType::SIGNET, ChainType::REGTEST}) {
        const auto params{CreateChainParams(*m_node.args, chain)};
        BOOST_CHECK(std::ranges::equal(params->GetConsensus().p2mr_tripwire_script, script));
        // P2MR is not active on any network by default.
        BOOST_CHECK_EQUAL(params->GetConsensus().P2MRHeight, std::numeric_limits<int>::max());
    }
    // The script is a tree of two leaves "<key> OP_CHECKSIG" of the ECC leaf version.
    const CScript leaf{CScript{} << std::vector<unsigned char>{P2MR_TRIPWIRE_NUMS_KEY.begin(), P2MR_TRIPWIRE_NUMS_KEY.end()} << OP_CHECKSIG};
    const uint256 leaf_hash{ComputeTapleafHash(P2MR_LEAF_ECC, leaf)};
    std::vector<unsigned char> control{P2MR_LEAF_ECC | 1};
    control.insert(control.end(), leaf_hash.begin(), leaf_hash.end());
    BOOST_CHECK(std::ranges::equal(ComputeP2MRMerkleRoot(control, leaf_hash), std::span{script}.subspan(2)));

    // The marker of a tripped Tripwire is an outpoint of no transaction.
    BOOST_CHECK_EQUAL(GetP2MRTripwireMarker().n, 0U);
    BOOST_CHECK(!GetP2MRTripwireMarker().hash.IsNull());
}

namespace {
/** A P2MR output of a single script, with a control block of the given depth (made-up siblings). */
struct P2MRTestOutput {
    CScript script_pubkey;
    std::vector<unsigned char> script;
    std::vector<unsigned char> control;
};

P2MRTestOutput MakeP2MROutput(uint8_t leaf_version, const CScript& script, size_t depth)
{
    P2MRTestOutput out;
    out.script.assign(script.begin(), script.end());
    out.control.push_back(static_cast<unsigned char>(leaf_version | 1));
    for (size_t i = 0; i < depth; ++i) out.control.insert(out.control.end(), 32, static_cast<unsigned char>(i + 1));
    const uint256 leaf_hash{ComputeTapleafHash(leaf_version, script)};
    const auto root{ComputeP2MRMerkleRoot(out.control, leaf_hash)};
    out.script_pubkey = CScript{} << OP_2 << std::vector<unsigned char>(root.begin(), root.end());
    return out;
}

/** The result of spending an output with a one-input transaction with this witness stack. */
std::optional<std::string> SpendResult(const CScript& script_pubkey, std::vector<std::vector<unsigned char>> stack, script_verify_flags flags)
{
    CMutableTransaction mtx;
    mtx.version = 2;
    mtx.vin.resize(1);
    mtx.vin[0].scriptWitness.stack = std::move(stack);
    mtx.vout.emplace_back(500, CScript{} << OP_TRUE);
    return ScriptResult(CTransaction{mtx}, CTxOut{1000, script_pubkey}, flags);
}

/** The result of checking one input of a transaction, with data precomputed over all its inputs. */
std::optional<std::string> InputResult(const CTransaction& tx, const PrecomputedTransactionData& txdata, const std::vector<CTxOut>& prevouts, unsigned int in, script_verify_flags flags)
{
    ScriptError serror;
    const bool ok{VerifyScript(tx.vin[in].scriptSig, prevouts[in].scriptPubKey, &tx.vin[in].scriptWitness, flags, TransactionSignatureChecker{&tx, in, prevouts[in].nValue, txdata, MissingDataBehavior::ASSERT_FAIL}, &serror)};
    BOOST_CHECK_EQUAL(ok, serror == SCRIPT_ERR_OK);
    if (ok) return std::nullopt;
    return ScriptErrorString(serror);
}
} // namespace

BOOST_AUTO_TEST_CASE(control_block_of_another_tree)
{
    // The same leaf is the only leaf of one output, and a leaf of a deeper tree in another.
    // Its tapleaf hash is the program of the first, so a control block that is checked after
    // folding its branch must not satisfy it.
    const script_verify_flags flags{CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR};
    const CScript script{CScript{} << OP_TRUE};
    const auto deep{MakeP2MROutput(P2MR_LEAF_PQC, script, 5)};
    const auto single{MakeP2MROutput(P2MR_LEAF_PQC, script, 0)};
    BOOST_CHECK_EQUAL(deep.control.size(), 161U);
    BOOST_CHECK_EQUAL(single.control.size(), 1U);
    BOOST_CHECK(deep.script_pubkey != single.script_pubkey);

    BOOST_CHECK(!SpendResult(deep.script_pubkey, {deep.script, deep.control}, flags));
    BOOST_CHECK(!SpendResult(single.script_pubkey, {single.script, single.control}, flags));
    const auto mismatch{ScriptErrorString(SCRIPT_ERR_WITNESS_PROGRAM_MISMATCH)};
    BOOST_CHECK(SpendResult(single.script_pubkey, {deep.script, deep.control}, flags) == mismatch);
    BOOST_CHECK(SpendResult(deep.script_pubkey, {single.script, single.control}, flags) == mismatch);
}

BOOST_AUTO_TEST_CASE(control_byte_of_another_leaf_version)
{
    const script_verify_flags flags{CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR};
    const auto mismatch{ScriptErrorString(SCRIPT_ERR_WITNESS_PROGRAM_MISMATCH)};
    const CScript script{CScript{} << OP_TRUE};
    const auto pqc{MakeP2MROutput(P2MR_LEAF_PQC, script, 1)};
    const auto ecc{MakeP2MROutput(P2MR_LEAF_ECC, script, 1)};
    BOOST_CHECK(!SpendResult(pqc.script_pubkey, {pqc.script, pqc.control}, flags));
    BOOST_CHECK(!SpendResult(ecc.script_pubkey, {ecc.script, ecc.control}, flags));

    // A PQC leaf with the control byte of an undefined version (0xc6), and a large item below the script.
    auto control{pqc.control};
    control[0] = 0xc7;
    BOOST_CHECK(SpendResult(pqc.script_pubkey, {std::vector<unsigned char>(936, 1), pqc.script, control}, flags) == mismatch);
    BOOST_CHECK(SpendResult(pqc.script_pubkey, {pqc.script, control}, flags) == mismatch);
    // A PQC leaf with the control byte of the ECC version.
    control[0] = P2MR_LEAF_ECC | 1;
    BOOST_CHECK(SpendResult(pqc.script_pubkey, {pqc.script, control}, flags) == mismatch);
    // An ECC leaf with the control byte of the PQC version, and of an undefined version.
    control[0] = P2MR_LEAF_PQC | 1;
    BOOST_CHECK(SpendResult(ecc.script_pubkey, {ecc.script, control}, flags) == mismatch);
    control[0] = 0xc7;
    BOOST_CHECK(SpendResult(ecc.script_pubkey, {ecc.script, control}, flags) == mismatch);
}

BOOST_AUTO_TEST_CASE(mixed_p2mr_and_taproot_inputs)
{
    const script_verify_flags flags{CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR};
    const CScript script{CScript{} << OP_TRUE};
    const auto p2mr{MakeP2MROutput(P2MR_LEAF_PQC, script, 1)};

    // A taproot output whose only leaf is a tapscript (0xc0) leaf.
    TaprootBuilder builder;
    builder.Add(0, script, TAPROOT_LEAF_TAPSCRIPT).Finalize(XOnlyPubKey{GenerateRandomKey().GetPubKey()});
    BOOST_REQUIRE(builder.IsComplete());
    const CScript taproot_spk{GetScriptForDestination(builder.GetOutput())};
    const TaprootSpendData spend_data{builder.GetSpendData()};
    const std::pair<std::vector<unsigned char>, int> leaf_key{p2mr.script, TAPROOT_LEAF_TAPSCRIPT};
    const auto found{spend_data.scripts.find(leaf_key)};
    BOOST_REQUIRE(found != spend_data.scripts.end());
    const std::vector<unsigned char> taproot_control{*found->second.begin()};

    for (const bool p2mr_first : {true, false}) {
        const unsigned int p2mr_in{p2mr_first ? 0U : 1U};
        const unsigned int taproot_in{1U - p2mr_in};
        std::vector<CTxOut> prevouts(2);
        prevouts[p2mr_in] = CTxOut{1000, p2mr.script_pubkey};
        prevouts[taproot_in] = CTxOut{2000, taproot_spk};
        CMutableTransaction mtx;
        mtx.version = 2;
        mtx.vin.resize(2);
        mtx.vin[0].prevout.n = 0;
        mtx.vin[1].prevout.n = 1;
        mtx.vout.emplace_back(500, CScript{} << OP_TRUE);
        mtx.vin[p2mr_in].scriptWitness.stack = {p2mr.script, p2mr.control};
        mtx.vin[taproot_in].scriptWitness.stack = {p2mr.script, taproot_control};

        for (const bool tamper : {false, true}) {
            CMutableTransaction changed{mtx};
            // The control byte of an undefined P2MR leaf version: the P2MR input fails, the other does not.
            if (tamper) changed.vin[p2mr_in].scriptWitness.stack[1][0] = 0xc7;
            const CTransaction tx{changed};
            PrecomputedTransactionData txdata;
            txdata.Init(tx, std::vector<CTxOut>{prevouts});
            const auto p2mr_result{InputResult(tx, txdata, prevouts, p2mr_in, flags)};
            const auto taproot_result{InputResult(tx, txdata, prevouts, taproot_in, flags)};
            if (tamper) {
                BOOST_CHECK(p2mr_result == ScriptErrorString(SCRIPT_ERR_WITNESS_PROGRAM_MISMATCH));
            } else {
                BOOST_CHECK(!p2mr_result);
            }
            BOOST_CHECK(!taproot_result);
        }
    }
}

BOOST_AUTO_TEST_CASE(may_spend_ecc_leaf)
{
    CMutableTransaction mtx;
    mtx.vin.resize(1);
    auto& stack{mtx.vin[0].scriptWitness.stack};
    BOOST_CHECK(!MaySpendP2MREccLeaf(CTransaction{mtx}));
    stack = {{}, {P2MR_LEAF_ECC | 1}};
    BOOST_CHECK(MaySpendP2MREccLeaf(CTransaction{mtx}));
    stack = {{}, std::vector<unsigned char>(65, P2MR_LEAF_ECC)};
    BOOST_CHECK(MaySpendP2MREccLeaf(CTransaction{mtx}));
    // With an annex.
    stack.push_back({ANNEX_TAG});
    BOOST_CHECK(MaySpendP2MREccLeaf(CTransaction{mtx}));
    // Another leaf version, a control block of another size, and a single element.
    stack = {{}, {P2MR_LEAF_PQC | 1}};
    BOOST_CHECK(!MaySpendP2MREccLeaf(CTransaction{mtx}));
    stack = {{}, std::vector<unsigned char>(64, P2MR_LEAF_ECC)};
    BOOST_CHECK(!MaySpendP2MREccLeaf(CTransaction{mtx}));
    stack = {{P2MR_LEAF_ECC | 1}};
    BOOST_CHECK(!MaySpendP2MREccLeaf(CTransaction{mtx}));
}

BOOST_AUTO_TEST_SUITE_END()
