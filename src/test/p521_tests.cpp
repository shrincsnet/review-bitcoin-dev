// Copyright (c) 2026-present The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <crypto/p521.h>
#include <crypto/sha512.h>

#include <test/data/p521_schnorr_vectors.json.h>
#include <test/util/json.h>
#include <test/util/setup_common.h>
#include <univalue.h>
#include <util/strencodings.h>

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <string_view>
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
    // p - 1 is the largest field element; b + 2 is a square, so it is on the curve.
    auto p_minus_1{p};
    p_minus_1.back() = 0xfe;
    BOOST_CHECK(p521::IsValidPubKey(p_minus_1));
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

// With secret key 1 and nonce 1 the signature is (r, 1 + e). Signatures whose r
// is not below p, but which are otherwise correct for the same challenge, must
// be rejected by the r < p check alone.
BOOST_AUTO_TEST_CASE(noncanonical_r)
{
    constexpr size_t ELEM{66};
    const auto gx{ParseHex("00c6858e06b70404e9cd9e3ecb662395b4429c648139053fb521f828af606b4d3dbaa14b5e77efe75928fe1dc127a2ffa8de3348b3c1856a429bf97e7e31c2e5bd66")};
    BOOST_REQUIRE_EQUAL(gx.size(), ELEM);
    const std::vector<unsigned char> msg(32, 0x42);

    auto sign_with_r = [&](const std::vector<unsigned char>& r) {
        static constexpr std::string_view TAG{"P521Schnorr/challenge"};
        unsigned char tag_hash[CSHA512::OUTPUT_SIZE];
        CSHA512().Write(reinterpret_cast<const unsigned char*>(TAG.data()), TAG.size()).Finalize(tag_hash);
        unsigned char e[CSHA512::OUTPUT_SIZE];
        CSHA512()
            .Write(tag_hash, sizeof(tag_hash))
            .Write(tag_hash, sizeof(tag_hash))
            .Write(r.data(), r.size())
            .Write(gx.data(), gx.size())
            .Write(msg.data(), msg.size())
            .Finalize(e);
        std::vector<unsigned char> sig(r);
        sig.resize(2 * ELEM, 0);
        unsigned char* s{sig.data() + ELEM};
        // s = e + 1. As e < 2^512 < n, no reduction is needed.
        std::copy(e, e + sizeof(e), s + (ELEM - sizeof(e)));
        for (size_t i = ELEM; i-- > 0;) {
            if (++s[i] != 0) break;
        }
        return sig;
    };

    // Control: the canonical r = G_x verifies.
    BOOST_CHECK(p521::VerifySchnorr(msg, sign_with_r(gx), gx));

    // r = G_x + p: the same value modulo p.
    auto r_plus_p{gx};
    r_plus_p.back() -= 1;
    r_plus_p[0] |= 0x02;
    BOOST_CHECK(!p521::VerifySchnorr(msg, sign_with_r(r_plus_p), gx));

    // r = G_x + 2^521: the same value when the top bits are masked off.
    auto r_plus_2_521{gx};
    r_plus_2_521[0] |= 0x02;
    BOOST_CHECK(!p521::VerifySchnorr(msg, sign_with_r(r_plus_2_521), gx));
}

BOOST_AUTO_TEST_SUITE_END()
