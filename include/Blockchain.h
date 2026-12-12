#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include "Block.h"

#include <cstddef>
#include <string>
#include <vector>

/**
 * @brief Lop quan ly chuoi khoi (Blockchain) voi co che Proof of Work va kiem tra toan ven 3 tang.
 */
class Blockchain {
public:
    explicit Blockchain(int difficulty = 3);

    const Block& getLatestBlock() const;
    void addBlock(const std::string& data);
    bool isChainValid(bool verbose = true) const;
    void displayChain() const;
    bool tamperBlock(int index, const std::string& newData);

    int getDifficulty() const;
    std::size_t getChainSize() const;
    std::vector<Block>& getChain();
    const std::vector<Block>& getChain() const;

private:
    std::vector<Block> chain;
    int difficulty;

    Block createGenesisBlock() const;
};

#endif // BLOCKCHAIN_H
