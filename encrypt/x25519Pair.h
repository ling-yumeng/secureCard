#pragma once
namespace encrypt {
    class x25519Pair {
        public:
        int publicKeyL;
        unsigned char *publicKey;
        int secretKeyL;
        unsigned char *secretKey;
        x25519Pair(
            int secretKeyL,
            int publicKeyL
        );
        x25519Pair(
            int secretKeyL,
            unsigned char *secretKey,
            int publicKeyL,
            unsigned char *publicKey
        );
        x25519Pair(const x25519Pair& other);
        x25519Pair(x25519Pair&& other);
        x25519Pair& operator=(const x25519Pair& other);
        x25519Pair& operator=(x25519Pair&& other);
        ~x25519Pair();
    };
}