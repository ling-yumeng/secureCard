#include "x25519Pair.h"
#include <string.h>
namespace encrypt {
    x25519Pair::x25519Pair(
        int secretKeyL,
        int publicKeyL
    )
    {
        this->secretKeyL = secretKeyL;
        this->publicKeyL = publicKeyL;
        this->secretKey = new unsigned char[secretKeyL];
        this->publicKey = new unsigned char[publicKeyL];
    }
    x25519Pair::x25519Pair(
        int secretKeyL,
        unsigned char *secretKey,
        int publicKeyL,
        unsigned char *publicKey
    )
    {
        this->publicKeyL = publicKeyL;
        this->publicKey = new unsigned char[publicKeyL];
        memcpy(this->publicKey, publicKey, publicKeyL);
        this->secretKeyL = secretKeyL;
        this->secretKey = new unsigned char[secretKeyL];
        memcpy(this->secretKey, secretKey, secretKeyL);
    }
    x25519Pair::x25519Pair(const x25519Pair& other)
    {
        this->publicKeyL = other.publicKeyL;
        this->publicKey = new unsigned char[other.publicKeyL];
        memcpy(this->publicKey, other.publicKey, other.publicKeyL);
        this->secretKeyL = other.secretKeyL;
        this->secretKey = new unsigned char[other.secretKeyL];
        memcpy(this->secretKey, other.secretKey, other.secretKeyL);
    }
    x25519Pair::x25519Pair(x25519Pair&& other)
    {
        this->publicKeyL = other.publicKeyL;
        this->publicKey = other.publicKey;
        other.publicKey = nullptr;
        this->secretKeyL = other.secretKeyL;
        this->secretKey = other.secretKey;
        other.secretKey = nullptr;
    }
    x25519Pair& x25519Pair::operator=(const x25519Pair& other)
    {
        auto random_memory = new unsigned char[this->secretKeyL];
        memcpy(this->secretKey, random_memory, this->secretKeyL);
        delete[] random_memory;
        delete[] this->secretKey;
        delete[] this->publicKey;
        this->publicKeyL = other.publicKeyL;
        this->publicKey = new unsigned char[other.publicKeyL];
        memcpy(this->publicKey, other.publicKey, other.publicKeyL);
        this->secretKeyL = other.secretKeyL;
        this->secretKey = new unsigned char[other.secretKeyL];
        memcpy(this->secretKey, other.secretKey, other.secretKeyL);
        return *this;
    }
    x25519Pair& x25519Pair::operator=(x25519Pair&& other)
    {
        auto random_memory = new unsigned char[this->secretKeyL];
        memcpy(this->secretKey, random_memory, this->secretKeyL);
        delete[] random_memory;
        delete[] this->secretKey;
        delete[] this->publicKey;
        this->publicKeyL = other.publicKeyL;
        this->publicKey = other.publicKey;
        other.publicKey = nullptr;
        this->secretKeyL = other.secretKeyL;
        this->secretKey = other.secretKey;
        other.secretKey = nullptr;
        return *this;
    }
    x25519Pair::~x25519Pair()
    {
        auto random_memory = new unsigned char[this->secretKeyL];
        memcpy(this->secretKey, random_memory, this->secretKeyL);
        delete[] random_memory;
        delete[] this->secretKey;
        this->secretKey = NULL;
        this->secretKeyL = 0;
        delete[] this->publicKey;
        this->publicKey = NULL;
        this->publicKeyL = 0;
    }
}