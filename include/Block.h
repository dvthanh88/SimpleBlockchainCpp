#ifndef BLOCK_H
#define BLOCK_H

#include <string>

/**
 * @brief Lop dai dien cho mot khoi (Block) trong chuoi Blockchain.
 */
class Block {
public:
    int index;                  // Chi so thu tu cua khoi trong chuoi
    std::string timestamp;      // Dau thoi gian khoi tao (YYYY-MM-DD HH:MM:SS)
    std::string data;           // Noi dung du lieu / giao dich cua khoi
    std::string previousHash;   // Ma bam SHA-256 cua khoi dung lien truoc
    long long nonce;            // Gia tri thu nghiem cho co che Proof of Work
    std::string hash;           // Ma bam SHA-256 hien tai cua khoi

    Block(int index, const std::string& data, const std::string& previousHash = "0");

    /**
     * @brief Tinh lai ma bam SHA-256 tu toan bo thuoc tinh noi tai cua khoi.
     */
    std::string calculateHash() const;

    /**
     * @brief Dao khoi bang cach tang nonce cho den khi hash co `difficulty` ky tu '0' o dau.
     */
    void mineBlock(int difficulty);
};

#endif // BLOCK_H
