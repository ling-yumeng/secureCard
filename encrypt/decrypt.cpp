#include "x25519Pair.h"
#include "data.h"
#include "sodium.h"
#include <stdexcept>
namespace encrypt {
    data decrypt(const data& d, const x25519Pair& k)
    {
        if (d.getLength() < crypto_box_SEALBYTES)
            throw std::runtime_error("ciphertext too short");
        size_t mlen = d.getLength() - crypto_box_SEALBYTES;
        unsigned char* message = new unsigned char[mlen];
        if(crypto_box_seal_open(
            message,
            d.getData(),
            d.getLength(),
            k.publicKey,
            k.secretKey
        ) != 0)
        {
            delete[] message;
            throw std::runtime_error("decrypt failed");
        }
        data out(mlen, message);
        delete[] message;
        return out;
    }
}