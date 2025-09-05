#pragma once
#include <string>
#include <vector>
#include <sodium.h>

class CryptoCore {
public:
    static constexpr size_t KEY_SIZE   = crypto_box_PUBLICKEYBYTES;
    static constexpr size_t PRIV_SIZE  = crypto_box_SECRETKEYBYTES;
    static constexpr size_t NONCE_SIZE = crypto_box_NONCEBYTES;

    struct KeyPair {
        std::vector<unsigned char> publicKey;
        std::vector<unsigned char> privateKey;
    };

    CryptoCore();

    // Generate X25519 keypair
    KeyPair generateKeyPair();

    // Encrypt with recipient’s public key and sender’s private key
    std::vector<unsigned char> encrypt(const std::string& message,
                                       const std::vector<unsigned char>& nonce,
                                       const std::vector<unsigned char>& receiver_pk,
                                       const std::vector<unsigned char>& sender_sk);

    // Decrypt with sender’s public key and recipient’s private key
    std::string decrypt(const std::vector<unsigned char>& ciphertext,
                        const std::vector<unsigned char>& nonce,
                        const std::vector<unsigned char>& sender_pk,
                        const std::vector<unsigned char>& receiver_sk);

    // In class CryptoCore, add:
    std::vector<unsigned char> generateNonce();
};

// 🔹 Helpers for base64 encoding/decoding
std::string bin_to_b64(const unsigned char* data, size_t len);
std::vector<unsigned char> b64_to_bin(const std::string& b64);
