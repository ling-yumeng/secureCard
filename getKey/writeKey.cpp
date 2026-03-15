#include "keyPair.h"
#include <fstream>

namespace getKey {
    void writeKey(keyPair& key) {
        std::ofstream keyOut("keyfile.dat");
        keyOut.write("ED2K", 4);
        keyOut.write((char*)&key.secretKeyL, sizeof(int));
        keyOut.write((char*)key.secretKey, key.secretKeyL*sizeof(unsigned char));
        keyOut.write((char*)&key.publicKeyL, sizeof(int));
        keyOut.write((char*)key.publicKey, key.publicKeyL*sizeof(unsigned char));
        keyOut.close();
    }
}