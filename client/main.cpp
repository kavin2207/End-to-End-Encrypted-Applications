#include "crypto_core.h"
#include <iostream>

int main() {
    CryptoCore crypto;

    // Generate keypairs
    auto alice = crypto.generateKeyPair();
    auto bob = crypto.generateKeyPair();

    std::string message = "Hello, Bob!";

    // Generate nonce
    auto nonce = crypto.generateNonce();

    // Encrypt (Alice -> Bob)
    auto cipherText = crypto.encrypt(message, nonce, bob.publicKey, alice.privateKey);

    // Decrypt (Bob receives)
    std::string decrypted = crypto.decrypt(cipherText, nonce, alice.publicKey, bob.privateKey);

    std::cout << "Original: " << message << std::endl;
    std::cout << "Decrypted: " << decrypted << std::endl;

    return 0;
}
