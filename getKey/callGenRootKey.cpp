#include "keyPair.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdexcept>
namespace getKey {
    keyPair getRootKey() {
        auto pipe = popen("getKey", "r");
        if (!pipe) {
            throw std::runtime_error("popen() failed");
        }
        unsigned char* data = NULL;
        int dataL = 0;
        unsigned char buffer[4096];
        size_t n;
        while((n = fread(buffer, 1, sizeof(buffer), pipe)) > 0) {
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
                dataL += n;
                delete[] old_data;
            }
        }
        pclose(pipe);
        auto p_data = data;
        int scKL;
        memcpy(&scKL, data, sizeof(int));
        data+=sizeof(int);
        auto scK = new unsigned char[scKL];
        memcpy(scK, data, scKL*sizeof(unsigned char));
        data+=scKL*sizeof(unsigned char);
        int pbKL;
        memcpy(&pbKL, data, sizeof(int));
        data+=sizeof(int);
        auto pbK = new unsigned char[pbKL];
        memcpy(pbK, data, pbKL*sizeof(unsigned char));
        data+=pbKL*sizeof(unsigned char);
        delete[] p_data;
        p_data = NULL;
        data = NULL;
        keyPair key(
            scKL,
            scK,
            pbKL,
            pbK
        );
        delete[] scK;
        delete[] pbK;
        return key;
    }
}