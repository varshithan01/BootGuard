#pragma once
#include <openssl/sha.h>
#include <fstream>
#include <iterator>
#include <optional>
#include <string>

namespace bg {
inline std::string sha256(const std::string& in) {
    unsigned char d[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(in.data()), in.size(), d);
    static const char* hex = "0123456789abcdef";
    std::string out;
    for (unsigned char c : d) { out += hex[c >> 4]; out += hex[c & 15]; }
    return out;
}
// Software model of a TPM PCR extend: new = H(old || H(data))
inline std::string extend(const std::string& pcr, const std::string& data) {
    return sha256(pcr + sha256(data));
}
inline std::optional<std::string> readFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return std::nullopt;
    return std::string(std::istreambuf_iterator<char>(f), {});
}
// Reads one string field from a flat Redfish-style JSON body
inline std::optional<std::string> field(const std::string& json, const std::string& key) {
    auto k = json.find("\"" + key + "\"");
    if (k == std::string::npos) return std::nullopt;
    auto a = json.find('"', json.find(':', k));
    if (a == std::string::npos) return std::nullopt;
    auto b = json.find('"', a + 1);
    if (b == std::string::npos) return std::nullopt;
    return json.substr(a + 1, b - a - 1);
}
// EFI variable layout: 4 attribute bytes, then the value
inline std::string secureBoot(const std::optional<std::string>& var) {
    if (!var || var->size() < 5) return "unknown";
    return (*var)[4] == 1 ? "enabled" : "disabled";
}
}
