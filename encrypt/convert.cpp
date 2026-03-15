#include "x25519Pair.h"
#include "../getKey/keyPair.h"
#include <sodium.h>
#include <iostream>
namespace encrypt {
    x25519Pair convert(const getKey::keyPair& edk)
    {
        x25519Pair xk(
            crypto_box_SECRETKEYBYTES,
            crypto_box_PUBLICKEYBYTES
        );
        if(crypto_sign_ed25519_pk_to_curve25519(
            xk.publicKey,
            edk.publicKey
        ) != 0) {
            std::cerr << "[WARN] crypto_sign_ed25519_pk_to_curve25519 returned with non-zero value" << std::endl;
        }
        crypto_sign_ed25519_sk_to_curve25519(
            xk.secretKey,
            edk.secretKey
        );
        return xk;
    }
}