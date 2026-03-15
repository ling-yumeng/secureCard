#pragma once
namespace exportKey {
    class publicKey {
        public:
        unsigned char* key;
        int length;
        publicKey(int length, unsigned char* key);
        ~publicKey();
        publicKey(const publicKey& other);
        publicKey(publicKey&& other);
        publicKey& operator=(const publicKey& other);
        publicKey& operator=(publicKey&& other);
    };
}