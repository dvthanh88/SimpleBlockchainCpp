#include "Block.h"
#include "SHA256.h"

#include <ctime>
#include <sstream>

namespace {

std::string currentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    char buffer[32];
    if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime) == 0) {
        return "1970-01-01 00:00:00";
    }
    return std::string(buffer);
}

} // namespace

Block::Block(int index, const std::string& data, const std::string& previousHash)
    : index(index),
      timestamp(currentTimestamp()),
      data(data),
      previousHash(previousHash),
      nonce(0),
      hash("") {
    hash = calculateHash();
}

std::string Block::calculateHash() const {
    std::ostringstream oss;
    oss << index << "|" << timestamp << "|" << data << "|" << previousHash << "|" << nonce;
    return sha256(oss.str());
}

void Block::mineBlock(int difficulty) {
    if (difficulty <= 0) {
        hash = calculateHash();
        return;
    }

    const std::string target(static_cast<size_t>(difficulty), '0');
    while (hash.size() < static_cast<size_t>(difficulty) ||
           hash.substr(0, static_cast<size_t>(difficulty)) != target) {
        ++nonce;
        hash = calculateHash();
    }
}
