#ifndef SHA256_H
#define SHA256_H

#include <cstdint>
#include <string>

/**
 * @brief Lop cai dat thuat toan bam SHA-256 theo chuan NIST FIPS 180-4.
 */
class SHA256 {
public:
    SHA256();
    void update(const uint8_t* data, size_t length);
    void update(const std::string& data);
    std::string finalHex();

private:
    uint32_t state[8];
    uint64_t bitLength;
    uint8_t buffer[64];
    size_t bufferLength;

    void transform(const uint8_t block[64]);
};

/**
 * @brief Ham tien ich tinh ma bam SHA-256 tra ve chuoi hex 64 ky tu thuong.
 */
std::string sha256(const std::string& input);

#endif // SHA256_H
