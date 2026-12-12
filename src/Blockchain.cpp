#include "Blockchain.h"

#include <iostream>

Blockchain::Blockchain(int difficulty)
    : difficulty(difficulty < 0 ? 0 : difficulty) {
    chain.push_back(createGenesisBlock());
}

Block Blockchain::createGenesisBlock() const {
    Block genesis(0, "Khoi tao he thong (Genesis Block)", "0");
    genesis.mineBlock(difficulty);
    return genesis;
}

const Block& Blockchain::getLatestBlock() const {
    return chain.back();
}

void Blockchain::addBlock(const std::string& data) {
    const Block& latest = getLatestBlock();
    Block newBlock(static_cast<int>(chain.size()), data, latest.hash);
    newBlock.mineBlock(difficulty);
    chain.push_back(newBlock);
}

bool Blockchain::isChainValid(bool verbose) const {
    if (chain.empty()) {
        if (verbose) {
            std::cout << "[CANH BAO] Chuoi khoi dang rong!" << std::endl;
        }
        return false;
    }

    const std::string target(static_cast<size_t>(difficulty), '0');

    for (std::size_t i = 0; i < chain.size(); ++i) {
        const Block& currentBlock = chain[i];

        // Tang 1: Kiem tra ma bam noi tai cua tung khoi
        if (currentBlock.hash != currentBlock.calculateHash()) {
            if (verbose) {
                std::cout << "[CANH BAO] Ma bam noi tai tai Khoi " << i
                          << " khong khop voi du lieu hien tai!" << std::endl;
            }
            return false;
        }

        // Tang 2: Kiem tra dieu kien do kho (chuoi '0' o dau hash)
        if (difficulty > 0 &&
            (currentBlock.hash.size() < static_cast<size_t>(difficulty) ||
             currentBlock.hash.substr(0, static_cast<size_t>(difficulty)) != target)) {
            if (verbose) {
                std::cout << "[CANH BAO] Khoi " << i
                          << " khong dap ung tieu chuan do kho (" << target << ")!" << std::endl;
            }
            return false;
        }

        // Tang 3: Kiem tra lien ket previousHash voi khoi truoc (hoac "0" voi Genesis)
        if (i == 0) {
            if (currentBlock.previousHash != "0") {
                if (verbose) {
                    std::cout << "[CANH BAO] Genesis Block (#0) co previousHash khong hop le!"
                              << std::endl;
                }
                return false;
            }
        } else {
            const Block& previousBlock = chain[i - 1];
            if (currentBlock.previousHash != previousBlock.hash) {
                if (verbose) {
                    std::cout << "[CANH BAO] Dut gay lien ket giua Khoi " << (i - 1)
                              << " va Khoi " << i << "!" << std::endl;
                }
                return false;
            }
        }
    }

    return true;
}

void Blockchain::displayChain() const {
    std::cout << "\n==================== DANH SACH CAC KHOI ====================" << std::endl;
    for (const auto& block : chain) {
        std::cout << "Khoi #" << block.index << (block.index == 0 ? " (Genesis Block)" : "") << "\n"
                  << "  Timestamp    : " << block.timestamp << "\n"
                  << "  Data         : " << block.data << "\n"
                  << "  PreviousHash : " << block.previousHash << "\n"
                  << "  Nonce        : " << block.nonce << "\n"
                  << "  Hash         : " << block.hash << "\n"
                  << "------------------------------------------------------------" << std::endl;
    }
}

bool Blockchain::tamperBlock(int index, const std::string& newData) {
    if (index < 0 || static_cast<std::size_t>(index) >= chain.size()) {
        return false;
    }
    chain[static_cast<std::size_t>(index)].data = newData;
    return true;
}

int Blockchain::getDifficulty() const {
    return difficulty;
}

std::size_t Blockchain::getChainSize() const {
    return chain.size();
}

std::vector<Block>& Blockchain::getChain() {
    return chain;
}

const std::vector<Block>& Blockchain::getChain() const {
    return chain;
}
