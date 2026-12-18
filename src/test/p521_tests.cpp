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

#include <span>
#include <vector>

namespace p521 {
//! Defined in crypto/p521.cpp: verification with the challenge e given instead of hashed.
bool VerifySchnorrWithChallenge(std::span<const unsigned char> sig, std::span<const unsigned char> pubkey, std::span<const unsigned char> challenge);
} // namespace p521

namespace {
using Bytes = std::vector<unsigned char>;

Bytes Zeros(size_t n) { return Bytes(n, 0); }

Bytes Cat(const Bytes& a, const Bytes& b)
{
    Bytes out{a};
    out.insert(out.end(), b.begin(), b.end());
    return out;
}

//! The order of the curve, 66 bytes.
Bytes OrderN()
{
    return ParseHex(
        "01ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"
        "fffa51868783bf2f966b7fcc0148f709a5d03bb5c9b8899c47aebb6fb71e9138"
        "6409");
}

//! n - 1. With e = n - 1 and s = 0, R = -e*P = P, which has an even Y coordinate.
Bytes OrderNMinus1()
{
    Bytes n{OrderN()};
    n.back() -= 1;
    return n;
}

//! The field size p = 2^521 - 1, 66 bytes.
Bytes FieldP()
{
    Bytes p(66, 0xff);
    p[0] = 0x01;
    return p;
}

//! The X coordinate of the generator, whose Y coordinate is even.
Bytes GeneratorX()
{
    return ParseHex(
        "00c6858e06b70404e9cd9e3ecb662395b4429c648139053fb521f828af606b4d"
        "3dbaa14b5e77efe75928fe1dc127a2ffa8de3348b3c1856a429bf97e7e31c2e5"
        "bd66");
}

//! The big-endian number 1, 66 bytes.
Bytes One()
{
    Bytes one{Zeros(66)};
    one.back() = 1;
    return one;
}

void Increment(Bytes& x)
{
    for (size_t i = x.size(); i-- > 0;) {
        if (++x[i] != 0) break;
    }
}

void Decrement(Bytes& x)
{
    for (size_t i = x.size(); i-- > 0;) {
        if (x[i]-- != 0) break;
    }
}
} // namespace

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

// With the challenge e = 0 the equation reads R = s*G, so s = 1 and r = G_x verify
// under any valid public key.
BOOST_AUTO_TEST_CASE(challenge_zero)
{
    const Bytes e{Zeros(66)};
    const Bytes sig{Cat(GeneratorX(), One())};
    for (const Bytes& pubkey : {GeneratorX(), Zeros(p521::PUBKEY_SIZE)}) {
        BOOST_REQUIRE(p521::IsValidPubKey(pubkey));
        BOOST_CHECK(p521::VerifySchnorrWithChallenge(sig, pubkey, e));
        // A different r no longer matches R = G.
        BOOST_CHECK(!p521::VerifySchnorrWithChallenge(Cat(Zeros(66), One()), pubkey, e));
        // e = 0 and s = 0 give the point at infinity.
        BOOST_CHECK(!p521::VerifySchnorrWithChallenge(Cat(GeneratorX(), Zeros(66)), pubkey, e));
    }
    // The challenge must be 66 bytes.
    BOOST_CHECK(!p521::VerifySchnorrWithChallenge(sig, GeneratorX(), Bytes(65, 0)));
}

// s = 0 is allowed, unlike in ECDSA; s = n is not.
BOOST_AUTO_TEST_CASE(scalar_s_range)
{
    const Bytes e{OrderNMinus1()};
    for (const Bytes& pubkey : {GeneratorX(), Zeros(p521::PUBKEY_SIZE)}) {
        BOOST_REQUIRE(p521::IsValidPubKey(pubkey));
        // R = 0*G - (n-1)*P = P.
        BOOST_CHECK(p521::VerifySchnorrWithChallenge(Cat(pubkey, Zeros(66)), pubkey, e));
        // The same inputs with s = n.
        BOOST_CHECK(!p521::VerifySchnorrWithChallenge(Cat(pubkey, OrderN()), pubkey, e));
        // And with a wrong r.
        Bytes wrong_r{pubkey};
        wrong_r.back() ^= 1;
        BOOST_CHECK(!p521::VerifySchnorrWithChallenge(Cat(wrong_r, Zeros(66)), pubkey, e));
    }
}

// r is a field element, so 0 <= r < p: r = 0 is allowed (x = 0 is on the curve) and so
// is any r in [n, p). Signatures with r in [n, p) cannot be made by signing, as that
// takes about 2^262 attempts, but a public key with such an X coordinate gives one.
BOOST_AUTO_TEST_CASE(field_r_range)
{
    const Bytes e{OrderNMinus1()};

    // r = 0, with the public key of X coordinate 0.
    const Bytes zero{Zeros(p521::PUBKEY_SIZE)};
    BOOST_REQUIRE(p521::IsValidPubKey(zero));
    BOOST_CHECK(p521::VerifySchnorrWithChallenge(Cat(zero, Zeros(66)), zero, e));

    // The first X coordinate on the curve from n upwards: r >= n is accepted.
    Bytes x{OrderN()};
    bool found_up{false};
    for (int i = 0; i < 1000 && !found_up; ++i, Increment(x)) {
        found_up = p521::IsValidPubKey(x);
        if (found_up) BOOST_CHECK(p521::VerifySchnorrWithChallenge(Cat(x, Zeros(66)), x, e));
    }
    BOOST_CHECK(found_up);

    // The first X coordinate on the curve from p - 1 downwards.
    x = FieldP();
    Decrement(x);
    bool found_down{false};
    for (int i = 0; i < 1000 && !found_down; ++i, Decrement(x)) {
        found_down = p521::IsValidPubKey(x);
        if (found_down) BOOST_CHECK(p521::VerifySchnorrWithChallenge(Cat(x, Zeros(66)), x, e));
    }
    BOOST_CHECK(found_down);

    // r = p and r of 522 bits or more are rejected, even with otherwise valid inputs.
    BOOST_CHECK(!p521::VerifySchnorrWithChallenge(Cat(FieldP(), Zeros(66)), zero, e));
    Bytes big{Zeros(66)};
    big[0] = 0x02;
    BOOST_CHECK(!p521::VerifySchnorrWithChallenge(Cat(big, Zeros(66)), zero, e));
}

BOOST_AUTO_TEST_SUITE_END()
