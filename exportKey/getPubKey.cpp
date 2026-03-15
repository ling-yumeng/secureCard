#include "publicKey.h"
#include "../getKey/callGenRootKey.h"
namespace exportKey {
    publicKey getPubKey() {
        auto keyP = getKey::getRootKey();
        publicKey retv(keyP.publicKeyL, keyP.publicKey);
        return retv;
    }
}