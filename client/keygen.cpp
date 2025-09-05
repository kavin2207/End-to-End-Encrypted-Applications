#include "crypto_core.h"
#include <nlohmann/json.hpp>
#include <sodium.h>
#include <fstream>
#include <iostream>
#include <vector>
#include <stdexcept>

// Helper: convert binary to base64
std::string bin_to_b64(const unsigned char *data, size_t len) {
    size_t b64_maxlen = sodium_base64_ENCODED_LEN(len, sodium_base64_VARIANT_ORIGINAL);
    std::vector<char> b64(b64_maxlen);
    sodium_bin2base64(b64.data(), b64.size(),
                      data, len, sodium_base64_VARIANT_ORIGINAL);
    return std::string(b64.data());
}

int main() {
    if (sodium_init() < 0) {
        std::cerr << "❌ libsodium init failed" << std::endl;
        return 1;
    }

    // Alice
    std::vector<unsigned char> alice_pk(crypto_box_PUBLICKEYBYTES);
    std::vector<unsigned char> alice_sk(crypto_box_SECRETKEYBYTES);
    crypto_box_keypair(alice_pk.data(), alice_sk.data());

    nlohmann::json alice_json;
    alice_json["public_key"] = bin_to_b64(alice_pk.data(), alice_pk.size());
    alice_json["secret_key"] = bin_to_b64(alice_sk.data(), alice_sk.size());

    std::ofstream("alice_keys.json") << alice_json.dump(4);

    // Bob
    std::vector<unsigned char> bob_pk(crypto_box_PUBLICKEYBYTES);
    std::vector<unsigned char> bob_sk(crypto_box_SECRETKEYBYTES);
    crypto_box_keypair(bob_pk.data(), bob_sk.data());

    nlohmann::json bob_json;
    bob_json["public_key"] = bin_to_b64(bob_pk.data(), bob_pk.size());
    bob_json["secret_key"] = bin_to_b64(bob_sk.data(), bob_sk.size());

    std::ofstream("bob_keys.json") << bob_json.dump(4);

    std::cout << "✅ Alice and Bob keypairs written to alice_keys.json and bob_keys.json" << std::endl;
    return 0;
}
