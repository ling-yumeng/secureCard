#include "publicKey.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdexcept>
namespace exportKey {
    publicKey callGetPubKey() {
        auto pipe = popen("exportKey", "r");
        if(!pipe) {
            throw std::runtime_error("open() failed");
        }
        unsigned char buffer[4096];
        unsigned char* data = NULL;
        int dataL = 0;
        size_t n;
        while( (n = fread(buffer, 1, sizeof(buffer), pipe)) > 0) {
            if(data == NULL) {
                data = new unsigned char[n];
                dataL = n;
                memcpy(data, buffer, n*sizeof(unsigned char));
            }
            else {
                auto old_data = data;
                data = new unsigned char[dataL + n];
                memcpy(data, old_data, dataL*sizeof(unsigned char));
                memcpy(data+dataL, buffer, n*sizeof(unsigned char));
                delete[] old_data;
                dataL += n;
            }
        }
        int keyLength = 0;
        unsigned char* key;
        auto old_data = data;
        memcpy((char*)&keyLength, data, sizeof(int));
        data+=sizeof(int);
        key = new unsigned char[keyLength];
        memcpy((char*)key, data, keyLength*sizeof(unsigned char));
        data+=keyLength*sizeof(unsigned char);
        publicKey retv(keyLength, key);
        delete[] old_data;
        delete[] key;
        return retv;
    }
}