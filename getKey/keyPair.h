#pragma once
namespace getKey {
    class keyPair {
        public:
        keyPair(
            int secretKeyL,
            unsigned char* secretKey,
            int publicKeyL,
            unsigned char* publicKey
        );
        ~keyPair();
        keyPair(const keyPair& other) noexcept;
        keyPair& operator=(const keyPair& other) noexcept;
        keyPair(keyPair&& other) noexcept;
        keyPair& operator=(keyPair&& other) noexcept;
        int secretKeyL;
        int publicKeyL;
        unsigned char* secretKey;
        unsigned char* publicKey;
    };
}