#pragma once
#include "data.h"
#include "x25519Pair.h"
namespace encrypt {
    data decrypt(const data& d, const x25519Pair& k);
}