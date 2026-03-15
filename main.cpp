#include "exportKey/callGetPubKey.h"
#include <stdio.h>
#include <iostream>

int main() {
    auto key = exportKey::callGetPubKey();
    std::cout << "pubKey" << std::endl;
    for(int i = 0; i < key.length; i++)
        printf("%02x", key.key[i]);
    std::cout << std::endl;
    return 0;
}