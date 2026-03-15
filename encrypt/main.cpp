#include "data.h"
#include "../getKey/keyPair.h"
#include "x25519Pair.h"
#include "convert.h"
#include "decrypt.h"
#include "sign.h"
#include "../getKey/callGenRootKey.h"
#include <iostream>
#include <string>
int main(int argc, char** argv) {
    if(argc == 2) {
        if(std::string(argv[1]) == std::string("decrypt")) {
            auto edk = getKey::getRootKey();
            auto xk = encrypt::convert(edk);
            int dlength;
            std::cin.read((char*)&dlength, sizeof(int));
            unsigned char* buffer = new unsigned char[dlength];
            std::cin.read((char*)buffer, dlength*sizeof(unsigned char));
            encrypt::data dIn(dlength, buffer);
            delete[] buffer;
            auto dOut = encrypt::decrypt(dIn, xk);
            int dOutL = dOut.getLength();
            std::cout.write((char*)&dOutL, sizeof(int));
            std::cout.write((char*)dOut.getData(), dOutL*sizeof(unsigned char));
        }
        else if(std::string(argv[1]) == std::string("sign")) {
            auto edk = getKey::getRootKey();
            int dlength;
            std::cin.read((char*)&dlength, sizeof(int));
            unsigned char* buffer = new unsigned char[dlength];
            std::cin.read((char*)buffer, dlength*sizeof(unsigned char));
            encrypt::data dIn(dlength, buffer);
            delete[] buffer;
            auto dOut = encrypt::sign(dIn, edk);
            int dOutL = dOut.getLength();
            std::cout.write((char*)&dOutL, sizeof(int));
            std::cout.write((char*)dOut.getData(), dOutL*sizeof(unsigned char));
        }
    }
    return 0;
}