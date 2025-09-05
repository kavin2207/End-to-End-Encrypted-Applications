# 🔒 End-to-End Encrypted Applications

This repository is a **prototype secure messaging system** that demonstrates how to build an **end-to-end encrypted messenger** using:

- 🟦 **C++ (libsodium)** for cryptographic operations (key generation, encryption, decryption)  
- ⚡ **FastAPI (Python)** as a message relay / delivery server  
- 🗄️ **PostgreSQL** for message persistence  
- 🔴 **Redis Pub/Sub** for real-time notifications  

The system is designed so that the **server never sees plaintext messages**. Messages are encrypted on the client and decrypted only by the intended recipient.

---

## 📂 Project Structure
EndToEnd-Encrypted-Messenger/
├── client/ # C++ crypto layer + apps
│ ├── crypto_core.h
│ ├── crypto_core.cpp
│ ├── client.cpp # Encrypts & writes message.json
│ ├── server.cpp # Decrypts message.json
│ ├── keygen.cpp # Generates Alice/Bob keypairs
│ ├── main.cpp # Demo: Alice → Bob
│ ├── CMakeLists.txt
│ └── build/ # Compiled binaries (ignored in git)
│
├── relay/ # FastAPI relay service
│ ├── main.py # API endpoints (/send, /receive)
│ ├── db.py # SQLAlchemy models & DB init
│ ├── redis_client.py # Redis pub/sub helper
│ └── requirements.txt
│
├── README.md # Project docs
└── .gitignore


---

## ⚡ Features

- **Key generation**: Generates Curve25519 keypairs (`alice_keys.json`, `bob_keys.json`)  
- **Encryption**: Alice encrypts a message using Bob’s public key  
- **Decryption**: Bob decrypts using Alice’s public key + his private key  
- **Relay server**:
  - Store encrypted messages in PostgreSQL
  - Notify receivers via Redis
  - REST API for sending and receiving  

---

## 🛠️ Setup Instructions

### 1. Dependencies

#### System packages
```bash
sudo apt update && sudo apt install -y \
    cmake g++ libsodium-dev \
    nlohmann-json3-dev \
    python3 python3-pip \
    postgresql redis-server

cd relay
pip install -r requirements.txt

cd client
mkdir -p build && cd build
cmake ..
make

Run the Relay (FastAPI)
uvicorn main:app --reload --port 8000

curl -X POST "http://127.0.0.1:8000/send" \
  -H "Content-Type: application/json" \
  -d '{"sender_id":"alice","receiver_id":"bob","ciphertext":"SGVsbG8=", "nonce":"AAECAwQFBgcICQ=="}'





