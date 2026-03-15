#include <sodium.h>
#include <string.h>
#include "keyPair.h"

namespace getKey {
    keyPair genRootKey() {
        if(sodium_init() < 0) {
            throw((void*)NULL);
        }
        unsigned char *public_key = new unsigned char[crypto_sign_PUBLICKEYBYTES];
        unsigned char *secret_key = new unsigned char[crypto_sign_SECRETKEYBYTES];
        crypto_sign_keypair(public_key, secret_key);
        keyPair key(
            crypto_sign_SECRETKEYBYTES,
            secret_key,
            crypto_sign_PUBLICKEYBYTES,
            public_key
        );
        delete[] public_key;
        delete[] secret_key;
        return key;
    }
}