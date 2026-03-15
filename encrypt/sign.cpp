#include "../getKey/keyPair.h"
#include "data.h"
#include <sodium.h>
namespace encrypt {
    data sign(const data& d, const getKey::keyPair& k)
    {
        unsigned char sig[crypto_sign_BYTES];
        crypto_sign_detached(
            sig,
            nullptr,
            d.getData(),
            d.getLength(),
            k.secretKey
        );
        return data(crypto_sign_BYTES, sig);
    }
}