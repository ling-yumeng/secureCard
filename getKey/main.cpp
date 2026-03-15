#include "genRootKey.h"
#include "readKey.h"
#include "writeKey.h"
#include <iostream>

int main() {
    getKey::keyPair* key;
    if(getKey::readable()) {
        key = new getKey::keyPair(getKey::readKey());
    }
    else {
        key = new getKey::keyPair(getKey::genRootKey());
        getKey::writeKey(*key);
    }
    std::cout.write((char*)&key->secretKeyL, sizeof(int));
    std::cout.write((char*)key->secretKey, key->secretKeyL*sizeof(unsigned char));
    std::cout.write((char*)&key->publicKeyL, sizeof(int));
    std::cout.write((char*)key->publicKey, key->publicKeyL*sizeof(unsigned char));
    delete key;
    return 0;
}