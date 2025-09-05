#include "b64_helper.h"
#include <sodium.h>
#include <stdexcept>

std::string bin_to_b64(const unsigned char* bin, size_t len) {
    if (sodium_init() < 0) throw std::runtime_error("libsodium init failed");

    // compute required buffer size for base64
    size_t b64_maxlen = sodium_base64_ENCODED_LEN(len, sodium_base64_VARIANT_URLSAFE_NO_PADDING);
    std::string out;
    out.resize(b64_maxlen);

    sodium_bin2base64(out.data(), out.size(), bin, len, sodium_base64_VARIANT_URLSAFE_NO_PADDING);

    // sodium_bin2base64 writes a null-terminated C string; trim at first '\0'
    size_t real_len = strnlen(out.c_str(), out.size());
    out.resize(real_len);
    return out;
}

std::vector<unsigned char> b64_to_bin(const std::string &b64) {
    if (sodium_init() < 0) throw std::runtime_error("libsodium init failed");

    std::vector<unsigned char> out;
    out.resize(512); // initial large enough buffer; will shrink
    size_t olen = 0;
    if (sodium_base642bin(out.data(), out.size(),
                          b64.c_str(), b64.size(),
                          NULL, &olen, NULL,
                          sodium_base64_VARIANT_URLSAFE_NO_PADDING) != 0) {
        throw std::runtime_error("base64 decode failed");
    }
    out.resize(olen);
    return out;
}
