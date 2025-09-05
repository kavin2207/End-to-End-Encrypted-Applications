#include "crypto_core.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <sodium.h>
#include <string>

// Helper: read keys from JSON file
nlohmann::json load_keys(const std::string &filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Failed to open key file: " + filename);
    }
    nlohmann::json j;
    in >> j;
    return j;
}

int main(int argc, char *argv[]) {
    if (sodium_init() < 0) {
        std::cerr << "[Client] libsodium init failed" << std::endl;
        return 1;
    }

    std::string message_file = (argc > 1) ? argv[1] : "message.json";

    // Load Alice (sender) secret key
    auto alice_keys = load_keys("alice_keys.json");
    auto bob_keys   = load_keys("bob_keys.json");

    std::string alice_sk_b64 = alice_keys["secret_key"];
    std::string bob_pk_b64   = bob_keys["public_key"];

    std::vector<unsigned char> alice_sk = b64_to_bin(alice_sk_b64);
    std::vector<unsigned char> bob_pk   = b64_to_bin(bob_pk_b64);

    // Plaintext message
    std::string plaintext = "Hello Bob! This is Alice 🔒";

    // Encrypt
    std::vector<unsigned char> nonce(crypto_box_NONCEBYTES);
    randombytes_buf(nonce.data(), nonce.size());

    std::vector<unsigned char> ciphertext(plaintext.size() + crypto_box_MACBYTES);

    if (crypto_box_easy(ciphertext.data(),
                        reinterpret_cast<const unsigned char *>(plaintext.data()), plaintext.size(),
                        nonce.data(), bob_pk.data(), alice_sk.data()) != 0) {
        std::cerr << "[Client] Encryption failed" << std::endl;
        return 1;
    }

    // Write simulated "send"
    std::ofstream out(message_file);
    if (!out.is_open()) {
        std::cerr << "[Client] Failed to open output file: " << message_file << std::endl;
        return 1;
    }

    nlohmann::json msg;
    msg["ciphertext"] = bin_to_b64(ciphertext.data(), ciphertext.size());
    msg["nonce"]      = bin_to_b64(nonce.data(), nonce.size());
    msg["sender_pk"]  = alice_keys["public_key"];
    out << msg.dump(4);
    out.close();

    std::cout << "[Client] Sent encrypted message -> " << message_file << std::endl;
    return 0;
}
