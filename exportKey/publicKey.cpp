#include "publicKey.h"
#include <string.h>
namespace exportKey {
    publicKey::publicKey(int length, unsigned char* key) {
        this->length = length;
        this->key = new unsigned char[length];
        memcpy(this->key, key, length);
    }
    publicKey::publicKey(const publicKey& other) {
        this->length = other.length;
        this->key = new unsigned char[other.length];
        memcpy(this->key, other.key, other.length);
    }
    publicKey::publicKey(publicKey&& other) {
        this->length = other.length;
        this->key = other.key;
        other.key = nullptr;
    }
    publicKey::~publicKey() {
        delete[] this->key;
        this->length = 0;
        this->key = NULL;
    }
    publicKey& publicKey::operator=(const publicKey& other) {
        this->length = other.length;
        this->key = new unsigned char[other.length];
        memcpy(this->key, other.key, other.length);
        return *this;
    }
    publicKey& publicKey::operator=(publicKey&& other) {
        this->length = other.length;
        this->key = other.key;
        other.key = nullptr;
        return *this;
    }
}