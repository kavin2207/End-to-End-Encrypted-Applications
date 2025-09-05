#include "crypto_core.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <sodium.h>
#include <string>

// Helper: read JSON
nlohmann::json load_json(const std::string &filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    nlohmann::json j;
    in >> j;
    return j;
}

int main(int argc, char *argv[]) {
    if (sodium_init() < 0) {
        std::cerr << "[Server] libsodium init failed" << std::endl;
        return 1;
    }

    std::string message_file = (argc > 1) ? argv[1] : "message.json";

    // Load Bob’s secret key + Alice’s public key
    auto alice_keys = load_json("alice_keys.json");
    auto bob_keys   = load_json("bob_keys.json");

    std::string alice_pk_b64 = alice_keys["public_key"];
    std::string bob_sk_b64   = bob_keys["secret_key"];

    std::vector<unsigned char> alice_pk = b64_to_bin(alice_pk_b64);
    std::vector<unsigned char> bob_sk   = b64_to_bin(bob_sk_b64);

    // Load message
    auto msg = load_json(message_file);
    std::vector<unsigned char> ciphertext = b64_to_bin(msg["ciphertext"].get<std::string>());
    std::vector<unsigned char> nonce      = b64_to_bin(msg["nonce"].get<std::string>());
    std::vector<unsigned char> sender_pk  = b64_to_bin(msg["sender_pk"].get<std::string>());

    // Decrypt
    std::vector<unsigned char> decrypted(ciphertext.size() - crypto_box_MACBYTES);

    if (crypto_box_open_easy(decrypted.data(),
                             ciphertext.data(), ciphertext.size(),
                             nonce.data(), sender_pk.data(), bob_sk.data()) != 0) {
        std::cerr << "[Server] ❌ Decryption failed" << std::endl;
        return 1;
    }

    std::string plaintext(reinterpret_cast<char *>(decrypted.data()), decrypted.size());
    std::cout << "[Server] ✅ Decrypted message: " << plaintext << std::endl;

    return 0;
}
