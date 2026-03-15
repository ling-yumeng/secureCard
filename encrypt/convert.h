#pragma once
#include "x25519Pair.h"
#include "../getKey/keyPair.h"
namespace encrypt {
    x25519Pair convert(const getKey::keyPair& edk);
}