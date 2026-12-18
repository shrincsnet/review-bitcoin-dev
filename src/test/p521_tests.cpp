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

#include <vector>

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

    // SEC1 encodings of a valid point (the generator) are not x-only keys.
    const auto gx{ParseHex("00c6858e06b70404e9cd9e3ecb662395b4429c648139053fb521f828af606b4d3dbaa14b5e77efe75928fe1dc127a2ffa8de3348b3c1856a429bf97e7e31c2e5bd66")};
    const auto gy{ParseHex("011839296a789a3bc0045c8a5fb42c7d1bd998f54449579b446817afbd17273e662c97ee72995ef42640c550b9013fad0761353c7086a272c24088be94769fd16650")};
    BOOST_REQUIRE_EQUAL(gx.size(), p521::PUBKEY_SIZE);
    BOOST_REQUIRE_EQUAL(gy.size(), p521::PUBKEY_SIZE);
    BOOST_CHECK(p521::IsValidPubKey(gx));
    for (const uint8_t prefix : {uint8_t{0x02}, uint8_t{0x03}}) {
        std::vector<unsigned char> compressed{prefix};
        compressed.insert(compressed.end(), gx.begin(), gx.end());
        BOOST_CHECK_EQUAL(compressed.size(), 67U);
        BOOST_CHECK(!p521::IsValidPubKey(compressed));
    }
    std::vector<unsigned char> uncompressed{0x04};
    uncompressed.insert(uncompressed.end(), gx.begin(), gx.end());
    uncompressed.insert(uncompressed.end(), gy.begin(), gy.end());
    BOOST_CHECK_EQUAL(uncompressed.size(), 133U);
    BOOST_CHECK(!p521::IsValidPubKey(uncompressed));
}

BOOST_AUTO_TEST_SUITE_END()
