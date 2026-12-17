// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <crypto/shrincs.h>

#include <test/data/shrincs_vectors.json.h>
#include <test/util/json.h>
#include <test/util/setup_common.h>
#include <univalue.h>
#include <util/strencodings.h>

#include <boost/test/unit_test.hpp>

#include <utility>
#include <vector>

BOOST_FIXTURE_TEST_SUITE(shrincs_tests, BasicTestingSetup)

// The vectors come from the reference implementation of the specification,
// test/functional/test_framework/crypto/shrincs.py. They cover both shapes of
// the stateful tree, leaf depths on both sides of the 64-bit depth limit, the
// stateless fallback, and messages and contexts of several sizes. The index
// width changes are checked separately in size_around_index_width_changes,
// and the depth limit is a different check from those width changes.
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

// The leaf index is written with one more byte every 8 levels of depth, up to
// 8 bytes. A stateful signature is 531 bytes plus the index width plus 16 bytes
// per level of depth. Check both sides of the width changes after depths 24,
// 32, 40, 48 and 56 (indicator = 255 - depth). The depth limit of 64 does not
// change the width, so it is a separate check.
BOOST_AUTO_TEST_CASE(size_around_index_width_changes)
{
    const std::vector<std::pair<unsigned char, size_t>> sizes{
        {231, 918}, {230, 935},   // depths 24 and 25, widths 3 and 4
        {223, 1047}, {222, 1064}, // depths 32 and 33, widths 4 and 5
        {215, 1176}, {214, 1193}, // depths 40 and 41, widths 5 and 6
        {207, 1305}, {206, 1322}, // depths 48 and 49, widths 6 and 7
        {199, 1434}, {198, 1451}, // depths 56 and 57, widths 7 and 8
    };
    const std::vector<unsigned char> pubkey(shrincs::PUBKEY_SIZE, 0x42);
    const std::vector<unsigned char> msg(32, 0x01);
    for (size_t i = 0; i < sizes.size(); ++i) {
        const auto& [indicator, size] = sizes[i];
        BOOST_CHECK_GE(size, shrincs::STATEFUL_SIGNATURE_SIZE_MIN);
        BOOST_CHECK_LE(size, shrincs::STATEFUL_SIGNATURE_SIZE_MAX);
        // Depth and width both grow by one across the change: 16 + 1 bytes.
        if (i % 2 == 1) {
            BOOST_CHECK_EQUAL(sizes[i - 1].first, indicator + 1);
            BOOST_CHECK_EQUAL(size - sizes[i - 1].second, size_t{17});
        }
        // Exact size, and one byte either side, with no valid signature behind it.
        for (const size_t len : {size - 1, size, size + 1}) {
            std::vector<unsigned char> sig(len, 0);
            sig[0] = indicator;
            BOOST_CHECK(!shrincs::Verify(msg, sig, {}, pubkey));
        }
    }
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

BOOST_AUTO_TEST_SUITE_END()
