#include "Hasher.h"

#include <openssl/evp.h>
#include <stdexcept>

std::string Hasher::hashObject(const std::string& type, const std::string& content) {
    std::string data = type + " " + std::to_string(content.size());
    data.push_back('\0');
    data += content;

    EVP_MD_CTX* context = EVP_MD_CTX_new();

    if (context == nullptr)
        throw std::runtime_error("Failed to create hash context");

    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int hashLength = 0;

    if (EVP_DigestInit_ex(context, EVP_sha1(), nullptr) != 1) {
        EVP_MD_CTX_free(context);
        throw std::runtime_error("Failed to initialize SHA-1");
    }

    if (EVP_DigestUpdate(context, data.data(), data.size()) != 1) {
        EVP_MD_CTX_free(context);
        throw std::runtime_error("Failed to update SHA-1");
    }

    if (EVP_DigestFinal_ex(context, hash, &hashLength) != 1) {
        EVP_MD_CTX_free(context);
        throw std::runtime_error("Failed to finalize SHA-1");
    }

    EVP_MD_CTX_free(context);

    const char hexDigits[] = "0123456789abcdef";
    std::string result;

    for (unsigned int i = 0; i < hashLength; i++) {
        result += hexDigits[hash[i] >> 4];
        result += hexDigits[hash[i] & 15];
    }

    return result;
}

std::string Hasher::hashBlob(const std::string& content) {
    return hashObject("blob", content);
}

std::string Hasher::hashCommit(const std::string& commitData) {
    return hashObject("commit", commitData);
}