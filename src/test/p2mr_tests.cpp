// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <addresstype.h>
#include <chainparams.h>
#include <core_io.h>
#include <crypto/p521.h>
#include <crypto/ripemd160.h>
#include <crypto/sha1.h>
#include <crypto/sha256.h>
#include <crypto/sha512.h>
#include <crypto/shrincs.h>
#include <hash.h>
#include <key_io.h>
#include <policy/policy.h>
#include <primitives/transaction.h>
#include <pubkey.h>
#include <script/interpreter.h>
#include <script/p2mr.h>
#include <script/script_error.h>
#include <script/sigcache.h>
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

namespace {
using Stack = std::vector<std::vector<unsigned char>>;

/** Spend a P2MR output of two leaves through the first one, with `stack` below the script, under the consensus rules. */
std::optional<std::string> SpendScript(uint8_t leaf_version, const CScript& script, const Stack& stack, uint32_t lock_time, uint32_t sequence)
{
    const uint256 leaf_hash{ComputeTapleafHash(leaf_version, script)};
    std::vector<unsigned char> control{static_cast<unsigned char>(leaf_version | 1)};
    const std::vector<unsigned char> sibling(32, 0x42);
    control.insert(control.end(), sibling.begin(), sibling.end());
    const auto root{ComputeP2MRMerkleRoot(control, leaf_hash)};
    const CTxOut prevout{100000, CScript{} << OP_2 << std::vector<unsigned char>(root.begin(), root.end())};

    CMutableTransaction mtx;
    mtx.version = 2;
    mtx.nLockTime = lock_time;
    mtx.vin.resize(1);
    mtx.vin[0].nSequence = sequence;
    Stack witness{stack};
    witness.emplace_back(script.begin(), script.end());
    witness.push_back(control);
    mtx.vin[0].scriptWitness.stack = witness;
    return ScriptResult(CTransaction{mtx}, prevout, CONSENSUS_FLAGS | SCRIPT_VERIFY_P2MR);
}

void CheckSpend(uint8_t leaf_version, const CScript& script, const Stack& stack, const std::optional<std::string>& expected, uint32_t lock_time = 0, uint32_t sequence = CTxIn::SEQUENCE_FINAL)
{
    const auto result{SpendScript(leaf_version, script, stack, lock_time, sequence)};
    BOOST_CHECK_MESSAGE(result == expected, "leaf version " + std::to_string(leaf_version) + ", script " + HexStr(script).substr(0, 40));
}

CScript RawScript(const std::vector<unsigned char>& bytes)
{
    return CScript(bytes.begin(), bytes.end());
}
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

// Scripts without signatures, in both leaf versions: branches, timelocks, hashes, the
// legacy size limits, OP_SUCCESSx and OP_CODESEPARATOR.
BOOST_AUTO_TEST_CASE(script_semantics)
{
    const std::optional<std::string> valid{std::nullopt};
    const std::optional<std::string> false_result{ScriptErrorString(SCRIPT_ERR_EVAL_FALSE)};
    const std::optional<std::string> locktime_error{ScriptErrorString(SCRIPT_ERR_UNSATISFIED_LOCKTIME)};
    const std::vector<unsigned char> one{1}, empty;

    for (const uint8_t version : {P2MR_LEAF_PQC, P2MR_LEAF_ECC}) {
        // OP_IF and OP_NOTIF, taken and not taken.
        const CScript if_script{CScript{} << OP_IF << OP_TRUE << OP_ELSE << OP_0 << OP_ENDIF};
        CheckSpend(version, if_script, {one}, valid);
        CheckSpend(version, if_script, {empty}, false_result);
        const CScript notif_script{CScript{} << OP_NOTIF << OP_TRUE << OP_ELSE << OP_0 << OP_ENDIF};
        CheckSpend(version, notif_script, {empty}, valid);
        CheckSpend(version, notif_script, {one}, false_result);

        // OP_CHECKLOCKTIMEVERIFY and OP_CHECKSEQUENCEVERIFY.
        const CScript cltv_script{CScript{} << int64_t{500} << OP_CHECKLOCKTIMEVERIFY << OP_DROP << OP_TRUE};
        CheckSpend(version, cltv_script, {}, valid, /*lock_time=*/500, /*sequence=*/0xfffffffd);
        CheckSpend(version, cltv_script, {}, locktime_error, /*lock_time=*/499, /*sequence=*/0xfffffffd);
        CheckSpend(version, cltv_script, {}, locktime_error, /*lock_time=*/500, /*sequence=*/CTxIn::SEQUENCE_FINAL);
        const CScript csv_script{CScript{} << int64_t{10} << OP_CHECKSEQUENCEVERIFY << OP_DROP << OP_TRUE};
        CheckSpend(version, csv_script, {}, valid, /*lock_time=*/0, /*sequence=*/10);
        CheckSpend(version, csv_script, {}, locktime_error, /*lock_time=*/0, /*sequence=*/9);

        // The hash opcodes.
        const std::vector<unsigned char> preimage{'a', 'b', 'c'};
        const std::vector<unsigned char> wrong{'x'};
        std::vector<unsigned char> sha1(CSHA1::OUTPUT_SIZE);
        CSHA1().Write(preimage.data(), preimage.size()).Finalize(sha1.data());
        std::vector<unsigned char> sha256(CSHA256::OUTPUT_SIZE);
        CSHA256().Write(preimage.data(), preimage.size()).Finalize(sha256.data());
        std::vector<unsigned char> ripemd160(CRIPEMD160::OUTPUT_SIZE);
        CRIPEMD160().Write(preimage.data(), preimage.size()).Finalize(ripemd160.data());
        const uint160 h160{Hash160(preimage)};
        const uint256 h256{Hash(preimage)};
        const std::vector<std::pair<opcodetype, std::vector<unsigned char>>> hashes{
            {OP_SHA1, sha1},
            {OP_SHA256, sha256},
            {OP_RIPEMD160, ripemd160},
            {OP_HASH160, std::vector<unsigned char>(h160.begin(), h160.end())},
            {OP_HASH256, std::vector<unsigned char>(h256.begin(), h256.end())},
        };
        for (const auto& [op, digest] : hashes) {
            const CScript hash_script{CScript{} << op << digest << OP_EQUAL};
            CheckSpend(version, hash_script, {preimage}, valid);
            CheckSpend(version, hash_script, {wrong}, false_result);
        }

        // More than 201 non-push opcodes, and more than 10,000 bytes.
        CScript few_nops;
        for (int i = 0; i < 202; ++i) few_nops << OP_NOP;
        few_nops << OP_TRUE;
        CheckSpend(version, few_nops, {}, valid);
        CScript many_nops;
        for (int i = 0; i < 10001; ++i) many_nops << OP_NOP;
        many_nops << OP_TRUE;
        BOOST_CHECK_GT(many_nops.size(), 10000U);
        CheckSpend(version, many_nops, {}, valid);

        // OP_CODESEPARATOR at the first position, later, and in a branch that is not taken.
        CheckSpend(version, CScript{} << OP_CODESEPARATOR << OP_TRUE, {}, valid);
        CheckSpend(version, CScript{} << OP_NOP << OP_CODESEPARATOR << OP_TRUE, {}, valid);
        CheckSpend(version, CScript{} << OP_0 << OP_IF << OP_CODESEPARATOR << OP_ENDIF << OP_TRUE, {}, valid);
    }

    // Two pushes of 6000 bytes make a script of more than 10,000 bytes in the PQC leaf version.
    const std::vector<unsigned char> big(6000);
    const CScript big_script{CScript{} << big << OP_DROP << big << OP_DROP << OP_TRUE};
    BOOST_CHECK_GT(big_script.size(), 10000U);
    CheckSpend(P2MR_LEAF_PQC, big_script, {}, valid);

    // OP_SUCCESSx is found before anything is run, and before a later truncated push.
    CheckSpend(P2MR_LEAF_PQC, RawScript({0x50}), {}, valid);
    CheckSpend(P2MR_LEAF_PQC, RawScript({OP_RETURN, 0x50}), {}, valid);
    CheckSpend(P2MR_LEAF_PQC, RawScript({OP_CHECKMULTISIG, 0x50}), {}, valid);
    CheckSpend(P2MR_LEAF_PQC, RawScript({0x7e}), {}, valid);
    CheckSpend(P2MR_LEAF_PQC, RawScript({0x50, 0x02, 0x01}), {}, valid);
    // A truncated push before OP_SUCCESSx fails to parse.
    CheckSpend(P2MR_LEAF_PQC, RawScript({0x02, 0x50}), {}, ScriptErrorString(SCRIPT_ERR_BAD_OPCODE));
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
