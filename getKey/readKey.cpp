#include "keyPair.h"
#include <fstream>
#include <string>

namespace getKey {
    bool readable() {
        std::ifstream keyIn("keyfile.dat");
        if(!keyIn) return false;
        char ident[5];
        keyIn.read(ident, 4);
        ident[4] = 0;
        if(std::string(ident) == std::string("ED2K"))
            return true;
        else
            return false;
    }
    keyPair readKey() {
        std::ifstream keyIn("keyfile.dat");
        char ident[4];
        keyIn.read(ident, 4);
        int secretKeyL;
        keyIn.read((char*)&secretKeyL, sizeof(int));
        unsigned char* secretKey = new unsigned char[secretKeyL];
        keyIn.read((char*)secretKey, secretKeyL*sizeof(unsigned char));
        int publicKeyL;
        keyIn.read((char*)&publicKeyL, sizeof(int));
        unsigned char* publicKey = new unsigned char[publicKeyL];
        keyIn.read((char*)publicKey, publicKeyL*sizeof(unsigned char));
        keyPair retv(
            secretKeyL,
            secretKey,
            publicKeyL,
            publicKey
        );
        return retv;
    }
}