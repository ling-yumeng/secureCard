cmake_minimum_required(VERSION 4.2)

add_library(getKey_keyPair SHARED getKey/keyPair.cpp)

add_library(getKey_genRootKey getKey/genRootKey.cpp)
target_link_libraries(getKey_genRootKey PUBLIC getKey_keyPair sodium)

add_library(getKey_readKey getKey/readKey.cpp)
target_link_libraries(getKey_readKey PUBLIC getKey_keyPair)

add_library(getKey_writeKey getKey/writeKey.cpp)
target_link_libraries(getKey_writeKey getKey_keyPair)

add_library(getKey_callGenRootKey SHARED getKey/callGenRootKey.cpp)
target_link_libraries(getKey_callGenRootKey PUBLIC getKey_keyPair)

add_executable(getKey getKey/main.cpp)
set_target_properties(getKey PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/libexec
)
target_link_libraries(getKey PUBLIC getKey_genRootKey getKey_keyPair getKey_readKey getKey_writeKey)

add_library(exportKey_publicKey SHARED exportKey/publicKey.cpp)

add_library(exportKey_getPubKey exportKey/getPubKey.cpp)
target_link_libraries(exportKey_getPubKey PUBLIC exportKey_publicKey getKey_callGenRootKey)

add_executable(exportKey exportKey/main.cpp)
set_target_properties(exportKey PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/libexec
)
target_link_libraries(exportKey PUBLIC exportKey_publicKey exportKey_getPubKey)

add_library(exportKey_callGetPubKey SHARED exportKey/callGetPubKey.cpp)

add_library(encrypt_x25519Pair SHARED encrypt/x25519Pair.cpp)

add_library(encrypt_data SHARED encrypt/data.cpp)

add_library(encrypt_decrypt encrypt/decrypt.cpp)
target_link_libraries(encrypt_decrypt PUBLIC encrypt_x25519Pair encrypt_data sodium)

add_library(encrypt_sign encrypt/sign.cpp)
target_link_libraries(encrypt_sign PUBLIC encrypt_data getKey_keyPair sodium)

add_library(encrypt_convert encrypt/convert.cpp)
target_link_libraries(encrypt_convert PUBLIC encrypt_x25519Pair getKey_keyPair sodium)

add_library(encrypt_callDecrypt encrypt/callDecrypt.cpp)
target_link_libraries(encrypt_callDecrypt PUBLIC encrypt_data)

add_library(encrypt_callSign encrypt/callSign.cpp)
target_link_libraries(encrypt_callSign PUBLIC encrypt_data)

add_executable(encrypt encrypt/main.cpp)
set_target_properties(encrypt PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/libexec
)
target_link_libraries(encrypt PUBLIC 
    encrypt_decrypt
    encrypt_sign
    encrypt_convert
    getKey_callGenRootKey
    encrypt_x25519Pair
    encrypt_data
    getKey_keyPair
)

add_executable(testbuild main.cpp)
target_link_libraries(testbuild PUBLIC exportKey_callGetPubKey exportKey_publicKey)
