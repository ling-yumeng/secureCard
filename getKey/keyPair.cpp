#include "keyPair.h"
#include <string.h>

namespace getKey {
    keyPair::keyPair(int secretKeyL,
        unsigned char* secretKey,
        int publicKeyL,
        unsigned char* publicKey)
    {
            this->secretKey = new unsigned char[secretKeyL];
            this->publicKey = new unsigned char[publicKeyL];
            this->secretKeyL = secretKeyL;
            this->publicKeyL = publicKeyL;
            memcpy(this->secretKey, secretKey, secretKeyL);
            memcpy(this->publicKey, publicKey, publicKeyL);
    }
    keyPair::~keyPair() {
        auto random_memory = new unsigned char[this->secretKeyL];
        memcpy(this->secretKey, random_memory, this->secretKeyL);
        delete[] random_memory;
        delete[] this->secretKey;
        delete[] this->publicKey;
        this->secretKey = NULL;
        this->publicKey = NULL;
        this->secretKeyL = 0;
        this->publicKeyL = 0;
    }
    keyPair::keyPair(const keyPair& other) noexcept {
        this->secretKeyL = other.secretKeyL;
        this->secretKey = new unsigned char[other.secretKeyL];
        this->publicKeyL = other.publicKeyL;
        this->publicKey = new unsigned char[other.publicKeyL];
        memcpy(this->secretKey, other.secretKey, other.secretKeyL);
        memcpy(this->publicKey, other.publicKey, other.publicKeyL);
    }
    keyPair::keyPair(keyPair&& other) noexcept {
        secretKey = other.secretKey;
        publicKey = other.publicKey;
        secretKeyL = other.secretKeyL;
        publicKeyL = other.publicKeyL;
        other.secretKey = nullptr;
        other.publicKey = nullptr;
    }
    keyPair& keyPair::operator=(const keyPair& other) noexcept {
        this->secretKeyL = other.secretKeyL;
        this->secretKey = new unsigned char[other.secretKeyL];
        this->publicKeyL = other.publicKeyL;
        this->publicKey = new unsigned char[other.publicKeyL];
        memcpy(this->secretKey, other.secretKey, other.secretKeyL);
        memcpy(this->publicKey, other.publicKey, other.publicKeyL);
        return *this;
    }
    keyPair& keyPair::operator=(keyPair&& other) noexcept {
        this->secretKeyL = other.secretKeyL;
        this->secretKey = other.secretKey;
        this->publicKeyL = other.publicKeyL;
        this->publicKey = other.publicKey;
        other.secretKey = nullptr;
        other.publicKey = nullptr;
        return *this;
    }
}