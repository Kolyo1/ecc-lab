#include "Rfc6979.h"
#include "core/hash/SHA256.h"
#include "core/bigint/BigInt.h"
#include <openssl/hmac.h>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>

namespace ecc {
static std::vector<unsigned char> bigIntToBytes(const BigInt& n) {
    std::string hex = n.toString(16);
    if (hex.size() % 2 != 0) hex = "0" + hex;
    std::vector<unsigned char> bytes;
    for (std::size_t i = 0; i < hex.size(); i += 2) {
        unsigned int byte = 0;
        std::istringstream(hex.substr(i, 2)) >> std::hex >> byte;
        bytes.push_back(static_cast<unsigned char>(byte));
    }
    return bytes;
}

static BigInt bytesToInt(const std::vector<unsigned char>& bytes) {
    std::string hex;
    for (unsigned char b : bytes) {
        char buf[3];
        std::snprintf(buf, sizeof(buf), "%02x", b);
        hex += buf;
    }
    return BigInt(hex, 16);
}

static std::vector<unsigned char> hmacSha256(const std::vector<unsigned char>& key,
                                             const std::vector<unsigned char>& data) {
    unsigned int len = 0;
    std::vector<unsigned char> out(EVP_MAX_MD_SIZE);
    HMAC(EVP_sha256(), key.data(), static_cast<int>(key.size()),
         data.data(), data.size(), out.data(), &len);
    out.resize(len);
    return out;
}

BigInt Rfc6979::generate(const BigInt& d, const std::vector<unsigned char>& h, const BigInt& n) {
    const std::size_t qlen = n.bitLength();
    const std::size_t rolen = (qlen + 7) / 8;

    // Step A: k = 0x00...0, v = 0x01...01
    std::vector<unsigned char> k((qlen + 7) / 8, 0x00);
    std::vector<unsigned char> v((qlen + 7) / 8, 0x01);

    // Step B: k = HMAC(k, v || 0x00 || seckey || h1)
    {
        std::vector<unsigned char> data = v;
        data.push_back(0x00);
        auto dBytes = bigIntToBytes(d);
        data.insert(data.end(), dBytes.begin(), dBytes.end());
        data.insert(data.end(), h.begin(), h.end());
        k = hmacSha256(k, data);
    }

    // Step C: v = HMAC(k, v)
    v = hmacSha256(k, v);

    // Step D: k = HMAC(k, v || 0x01 || seckey || h1)
    {
        std::vector<unsigned char> data = v;
        data.push_back(0x01);
        auto dBytes = bigIntToBytes(d);
        data.insert(data.end(), dBytes.begin(), dBytes.end());
        data.insert(data.end(), h.begin(), h.end());
        k = hmacSha256(k, data);
    }

    // Step E: v = HMAC(k, v)
    v = hmacSha256(k, v);

    // Step F-H: generate candidate k values
    while (true) {
        // Step G: v = HMAC(k, v)
        v = hmacSha256(k, v);

        // Step H: k1 = first bitlen bits of v
        std::vector<unsigned char> k1Bytes(v.begin(), v.begin() + rolen);
        BigInt k1 = bytesToInt(k1Bytes);

        // Step I: if 1 <= k1 < n, return k1
        if (k1 >= BigInt("1") && k1 < n) {
            return k1;
        }

        // Step J: k = HMAC(k, v || 0x00), v = HMAC(k, v)
        {
            std::vector<unsigned char> data = v;
            data.push_back(0x00);
            k = hmacSha256(k, data);
        }
        v = hmacSha256(k, v);
    }
}

} // namespace ecc