#pragma once
#include "../getKey/keyPair.h"
#include "data.h"
namespace encrypt {
    data sign(const data& d, const getKey::keyPair& k);
}