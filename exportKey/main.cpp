#include "getPubKey.h"
#include <iostream>
int main() {
    auto pubKey = exportKey::getPubKey();
    std::cout.write((char*)&pubKey.length, sizeof(int));
    std::cout.write((char*)pubKey.key, pubKey.length*sizeof(unsigned char));
    return 0;
}