#include "crypto_core.h"
#include <stdexcept>
#include <vector>
#include <sodium.h>

CryptoCore::CryptoCore() {
    if (sodium_init() < 0) {
        throw std::runtime_error("Failed to initialize libsodium");
    }
}

CryptoCore::KeyPair CryptoCore::generateKeyPair() {
    KeyPair kp;
    kp.publicKey.resize(KEY_SIZE);
    kp.privateKey.resize(PRIV_SIZE);

    crypto_box_keypair(kp.publicKey.data(), kp.privateKey.data());
    return kp;
}

std::vector<unsigned char> CryptoCore::encrypt(const std::string& message,
                                               const std::vector<unsigned char>& nonce,
                                               const std::vector<unsigned char>& receiver_pk,
                                               const std::vector<unsigned char>& sender_sk) {
    std::vector<unsigned char> ciphertext(message.size() + crypto_box_MACBYTES);

    if (crypto_box_easy(ciphertext.data(),
                        reinterpret_cast<const unsigned char*>(message.data()), message.size(),
                        nonce.data(), receiver_pk.data(), sender_sk.data()) != 0) {
        throw std::runtime_error("Encryption failed");
    }

    return ciphertext;
}

std::string CryptoCore::decrypt(const std::vector<unsigned char>& ciphertext,
                                const std::vector<unsigned char>& nonce,
                                const std::vector<unsigned char>& sender_pk,
                                const std::vector<unsigned char>& receiver_sk) {
    std::vector<unsigned char> decrypted(ciphertext.size() - crypto_box_MACBYTES);

    if (crypto_box_open_easy(decrypted.data(),
                             ciphertext.data(), ciphertext.size(),
                             nonce.data(), sender_pk.data(), receiver_sk.data()) != 0) {
        throw std::runtime_error("Decryption failed");
    }

    return std::string(decrypted.begin(), decrypted.end());
}

// 🔹 Base64 encode
std::string bin_to_b64(const unsigned char* data, size_t len) {
    size_t b64_len = sodium_base64_ENCODED_LEN(len, sodium_base64_VARIANT_ORIGINAL);
    std::vector<char> b64(b64_len);

    sodium_bin2base64(b64.data(), b64.size(),
                      data, len,
                      sodium_base64_VARIANT_ORIGINAL);

    return std::string(b64.data());
}

// 🔹 Base64 decode
std::vector<unsigned char> b64_to_bin(const std::string& b64) {
    std::vector<unsigned char> bin(b64.size());
    size_t bin_len = 0;

    if (sodium_base642bin(bin.data(), bin.size(),
                          b64.c_str(), b64.size(),
                          nullptr, &bin_len, nullptr,
                          sodium_base64_VARIANT_ORIGINAL) != 0) {
        throw std::runtime_error("Invalid base64 input");
    }

    bin.resize(bin_len);
    return bin;
}

std::vector<unsigned char> CryptoCore::generateNonce() {
    std::vector<unsigned char> nonce(NONCE_SIZE);
    randombytes_buf(nonce.data(), nonce.size());
    return nonce;
}
