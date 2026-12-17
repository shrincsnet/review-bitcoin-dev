// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <crypto/sha256.h>
#include <crypto/shrincs.h>

#include <test/data/shrincs_vectors.json.h>
#include <test/util/json.h>
#include <test/util/setup_common.h>
#include <univalue.h>
#include <util/strencodings.h>

#include <boost/test/unit_test.hpp>

#include <vector>

BOOST_FIXTURE_TEST_SUITE(shrincs_tests, BasicTestingSetup)

// The vectors come from the reference implementation of the specification,
// test/functional/test_framework/crypto/shrincs.py. They cover both shapes of
// the stateful tree, leaf depths on both sides of the 64-bit leaf index, the
// stateless fallback, and messages and contexts of several sizes.
BOOST_AUTO_TEST_CASE(reference_vectors)
{
    const UniValue vectors{read_json(json_tests::shrincs_vectors)};
    size_t valid{0}, stateless{0};
    for (const UniValue& vec : vectors.getValues()) {
        const auto pubkey{ParseHex(vec["pubkey"].get_str())};
        const auto msg{ParseHex(vec["msg"].get_str())};
        const auto ctx{ParseHex(vec["ctx"].get_str())};
        const auto sig{ParseHex(vec["sig"].get_str())};
        const bool expected{vec["valid"].get_bool()};
        BOOST_CHECK_MESSAGE(shrincs::Verify(msg, sig, ctx, pubkey) == expected, vec["comment"].get_str());
        if (!expected) continue;
        ++valid;
        stateless += sig.size() == shrincs::STATELESS_SIGNATURE_SIZE;
        BOOST_CHECK(sig.size() == shrincs::STATELESS_SIGNATURE_SIZE ||
                    (sig.size() >= shrincs::STATEFUL_SIGNATURE_SIZE_MIN && sig.size() <= shrincs::STATEFUL_SIGNATURE_SIZE_MAX));

        // A valid signature stops verifying when any part of it, the key, the
        // message or the context changes. Flipping every byte of a stateless
        // signature is slow, so sample those.
        const size_t step{sig.size() == shrincs::STATELESS_SIGNATURE_SIZE ? size_t{97} : size_t{7}};
        for (size_t pos = 0; pos < sig.size(); pos += (pos < 32 ? 1 : step)) {
            auto bad{sig};
            bad[pos] ^= 1 << (pos % 8);
            BOOST_CHECK_MESSAGE(!shrincs::Verify(msg, bad, ctx, pubkey), vec["comment"].get_str() << ", signature byte " << pos);
        }
        for (size_t pos = 0; pos < pubkey.size(); ++pos) {
            auto bad{pubkey};
            bad[pos] ^= 0x80;
            BOOST_CHECK(!shrincs::Verify(msg, sig, ctx, bad));
        }
        for (const size_t cut : {size_t{1}, size_t{16}, sig.size() - 1, sig.size()}) {
            BOOST_CHECK(!shrincs::Verify(msg, std::span{sig}.first(sig.size() - cut), ctx, pubkey));
        }
        auto longer{sig};
        longer.push_back(0);
        BOOST_CHECK(!shrincs::Verify(msg, longer, ctx, pubkey));
        longer.resize(sig.size() + 16);
        BOOST_CHECK(!shrincs::Verify(msg, longer, ctx, pubkey));
        auto other_msg{msg};
        other_msg.push_back(0);
        BOOST_CHECK(!shrincs::Verify(other_msg, sig, ctx, pubkey));
        auto other_ctx{ctx};
        if (other_ctx.size() < shrincs::CONTEXT_SIZE_MAX) {
            other_ctx.push_back(0);
        } else {
            other_ctx.back() ^= 1;
        }
        BOOST_CHECK(!shrincs::Verify(msg, sig, other_ctx, pubkey));
        BOOST_CHECK(!shrincs::Verify(msg, sig, ctx, std::span{pubkey}.first(47)));
    }
    BOOST_CHECK_GE(valid, 25U);
    BOOST_CHECK_GE(stateless, 2U);
}

BOOST_AUTO_TEST_CASE(malformed_input)
{
    const std::vector<unsigned char> pubkey(shrincs::PUBKEY_SIZE, 0x42);
    const std::vector<unsigned char> msg(32, 0x01);
    // Every size up to past the largest signature, for every kind of indicator byte.
    for (const unsigned char indicator : {0x00, 0x01, 0x7f, 0xbf, 0xc0, 0xfd, 0xfe, 0xff}) {
        for (size_t size = 0; size <= shrincs::SIGNATURE_SIZE_MAX + 20; size += (size < 700 ? 1 : 13)) {
            std::vector<unsigned char> sig(size, 0);
            if (size > 0) sig[0] = indicator;
            BOOST_CHECK(!shrincs::Verify(msg, sig, {}, pubkey));
        }
    }
    // A context that is too long is rejected.
    BOOST_CHECK(!shrincs::Verify(msg, std::vector<unsigned char>(548), std::vector<unsigned char>(256), pubkey));
}

// SHRINCS hashing starts from a seeded midstate (one block already absorbed)
// and large inputs make CSHA256::Write call Transform for many blocks at once.
// Check an 89-block call from such a midstate against the same data written in
// smaller pieces, which takes the one-block path instead.
BOOST_AUTO_TEST_CASE(sha256_salted_midstate_89_blocks)
{
    constexpr size_t BLOCKS{89};
    constexpr size_t LEN{BLOCKS * 64};
    std::vector<unsigned char> data(LEN);
    for (size_t i = 0; i < LEN; ++i) data[i] = static_cast<unsigned char>(i * 7 + 3);

    // Salted midstate: 16 bytes of seed followed by 48 zero bytes, one full block.
    const std::vector<unsigned char> salt(64 - 16, 0);
    const std::vector<unsigned char> seed(16, 0xa5);
    CSHA256 seeded;
    seeded.Write(seed.data(), seed.size()).Write(salt.data(), salt.size());

    unsigned char bulk[CSHA256::OUTPUT_SIZE];
    {
        CSHA256 h{seeded};
        h.Write(data.data(), data.size()).Finalize(bulk);
    }

    // One byte at a time.
    unsigned char bytewise[CSHA256::OUTPUT_SIZE];
    {
        CSHA256 h{seeded};
        for (size_t i = 0; i < LEN; ++i) h.Write(data.data() + i, 1);
        h.Finalize(bytewise);
    }
    BOOST_CHECK(std::equal(bulk, bulk + sizeof(bulk), bytewise));

    // Misaligned chunks of 63 bytes.
    unsigned char chunked[CSHA256::OUTPUT_SIZE];
    {
        CSHA256 h{seeded};
        for (size_t pos = 0; pos < LEN; pos += 63) {
            h.Write(data.data() + pos, std::min<size_t>(63, LEN - pos));
        }
        h.Finalize(chunked);
    }
    BOOST_CHECK(std::equal(bulk, bulk + sizeof(bulk), chunked));

    // One byte short of the full input, then the last byte separately.
    unsigned char split[CSHA256::OUTPUT_SIZE];
    {
        CSHA256 h{seeded};
        h.Write(data.data(), LEN - 1).Write(data.data() + LEN - 1, 1).Finalize(split);
    }
    BOOST_CHECK(std::equal(bulk, bulk + sizeof(bulk), split));

    // An off-by-one block count must change the digest.
    unsigned char short_digest[CSHA256::OUTPUT_SIZE];
    {
        CSHA256 h{seeded};
        h.Write(data.data(), LEN - 64).Finalize(short_digest);
    }
    BOOST_CHECK(!std::equal(bulk, bulk + sizeof(bulk), short_digest));
}

BOOST_AUTO_TEST_SUITE_END()
