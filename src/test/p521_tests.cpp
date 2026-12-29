// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <crypto/p521.h>

#include <test/data/p521_schnorr_vectors.json.h>
#include <test/util/json.h>
#include <test/util/setup_common.h>
#include <univalue.h>
#include <util/strencodings.h>

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace p521 {
// Test-only hooks defined in crypto/p521.cpp.
std::optional<std::vector<unsigned char>> LiftXYForTest(std::span<const unsigned char> x_bytes);
std::vector<unsigned char> CurveOrderForTest();
} // namespace p521

BOOST_FIXTURE_TEST_SUITE(p521_tests, BasicTestingSetup)

// The vectors come from an independent implementation with Python integers,
// test/functional/test_framework/crypto/p521.py.
BOOST_AUTO_TEST_CASE(reference_vectors)
{
    const UniValue vectors{read_json(json_tests::p521_schnorr_vectors)};
    size_t valid{0};
    for (const UniValue& vec : vectors.getValues()) {
        const auto pubkey{ParseHex(vec["pubkey"].get_str())};
        const auto msg{ParseHex(vec["msg"].get_str())};
        const auto sig{ParseHex(vec["sig"].get_str())};
        const bool expected{vec["valid"].get_bool()};
        BOOST_CHECK_MESSAGE(p521::VerifySchnorr(msg, sig, pubkey) == expected, vec["comment"].get_str());
        if (!expected) continue;
        ++valid;
        BOOST_CHECK(p521::IsValidPubKey(pubkey));
        // Every single-bit change of a valid signature is invalid.
        for (size_t pos = 0; pos < sig.size(); ++pos) {
            auto bad{sig};
            bad[pos] ^= 1 << (pos % 8);
            BOOST_CHECK_MESSAGE(!p521::VerifySchnorr(msg, bad, pubkey), vec["comment"].get_str() << ", signature byte " << pos);
        }
        auto other_msg{msg};
        other_msg.push_back(0);
        BOOST_CHECK(!p521::VerifySchnorr(other_msg, sig, pubkey));
    }
    BOOST_CHECK_GE(valid, 30U);
}

BOOST_AUTO_TEST_CASE(pubkey_validity)
{
    std::vector<unsigned char> pubkey(p521::PUBKEY_SIZE, 0);
    // x = 0 is on the curve: b is a square.
    BOOST_CHECK(p521::IsValidPubKey(pubkey));
    BOOST_CHECK(!p521::IsValidPubKey(std::span{pubkey}.first(65)));
    BOOST_CHECK(!p521::IsValidPubKey({}));
    // p itself, and anything of 522 bits or more, is not a field element.
    std::vector<unsigned char> p(p521::PUBKEY_SIZE, 0xff);
    p[0] = 0x01;
    BOOST_CHECK(!p521::IsValidPubKey(p));
    pubkey[0] = 0x02;
    BOOST_CHECK(!p521::IsValidPubKey(pubkey));
    // About half of all X coordinates are on the curve.
    size_t on_curve{0};
    for (unsigned i = 0; i < 200; ++i) {
        std::vector<unsigned char> x(p521::PUBKEY_SIZE, 0);
        x[65] = static_cast<unsigned char>(i);
        x[10] = static_cast<unsigned char>((i * 7) & 0xff);
        on_curve += p521::IsValidPubKey(x);
    }
    BOOST_CHECK_GT(on_curve, 60U);
    BOOST_CHECK_LT(on_curve, 140U);
}

// LiftX always returns the point with an even Y coordinate.
BOOST_AUTO_TEST_CASE(lift_x_even_y)
{
    const auto nonzero = [](unsigned char c) { return c != 0; };

    // x = 0 is on the curve; its Y is a square root of b, so it is not zero, and it must be even.
    std::vector<unsigned char> x(p521::PUBKEY_SIZE, 0);
    const auto y0{p521::LiftXYForTest(x)};
    BOOST_REQUIRE(y0.has_value());
    BOOST_CHECK(y0->size() == p521::PUBKEY_SIZE);
    BOOST_CHECK(std::ranges::any_of(*y0, nonzero));
    BOOST_CHECK_EQUAL(y0->back() & 1, 0);

    // The keys of the reference vectors lift to even Y coordinates.
    const UniValue vectors{read_json(json_tests::p521_schnorr_vectors)};
    size_t lifted{0};
    for (const UniValue& vec : vectors.getValues()) {
        const auto pubkey{ParseHex(vec["pubkey"].get_str())};
        if (pubkey.size() != p521::PUBKEY_SIZE) continue;
        const auto y{p521::LiftXYForTest(pubkey)};
        if (!y) continue;
        ++lifted;
        BOOST_CHECK_MESSAGE((y->back() & 1) == 0, vec["comment"].get_str());
    }
    BOOST_CHECK_GE(lifted, 30U);

    // Every X coordinate that is on the curve gives an even Y.
    size_t on_curve{0};
    for (unsigned i = 0; i < 200; ++i) {
        std::vector<unsigned char> candidate(p521::PUBKEY_SIZE, 0);
        candidate[65] = static_cast<unsigned char>(i);
        candidate[10] = static_cast<unsigned char>((i * 7) & 0xff);
        const auto y{p521::LiftXYForTest(candidate)};
        if (!y) continue;
        ++on_curve;
        BOOST_CHECK_EQUAL(y->back() & 1, 0);
    }
    BOOST_CHECK_GT(on_curve, 60U);

    // Values that are not field elements, and wrong sizes, do not lift.
    std::vector<unsigned char> p(p521::PUBKEY_SIZE, 0xff);
    p[0] = 0x01;
    BOOST_CHECK(!p521::LiftXYForTest(p).has_value());
    std::vector<unsigned char> two_pow_521(p521::PUBKEY_SIZE, 0);
    two_pow_521[0] = 0x02;
    BOOST_CHECK(!p521::LiftXYForTest(two_pow_521).has_value());
    BOOST_CHECK(!p521::LiftXYForTest(std::span{x}.first(65)).has_value());
}

// The group order used for the s < n check is the value of SEC 2 section 2.6.1.
BOOST_AUTO_TEST_CASE(curve_order)
{
    const std::string expected{
        "01ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
        "fffa51868783bf2f966b7fcc0148f709a5d03bb5c9b8899c47aebb6fb71e9138"
        "6409"};
    BOOST_CHECK_EQUAL(HexStr(p521::CurveOrderForTest()), expected);
}

BOOST_AUTO_TEST_SUITE_END()
