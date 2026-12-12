#include "Block.h"
#include "Blockchain.h"
#include "SHA256.h"

#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

int totalTests = 0;
int passedTests = 0;

void reportTest(const std::string& id, const std::string& name, bool condition) {
    ++totalTests;
    if (condition) {
        ++passedTests;
        std::cout << "[PASS] " << id << " - " << name << std::endl;
    } else {
        std::cout << "[FAIL] " << id << " - " << name << std::endl;
    }
}

bool isHex64(const std::string& s) {
    if (s.size() != 64) {
        return false;
    }
    for (char c : s) {
        bool isDigit = (c >= '0' && c <= '9');
        bool isLowerHex = (c >= 'a' && c <= 'f');
        if (!isDigit && !isLowerHex) {
            return false;
        }
    }
    return true;
}

} // namespace

int main() {
    std::cout << "=================================================================\n"
              << "         BO KIEM THU TU DONG - SIMPLEBLOCKCHAINCPP (C++17)\n"
              << "=================================================================\n"
              << std::endl;

    // -----------------------------------------------------------------
    // PHAN 1: 6 UNIT TESTS (UT-01 den UT-06)
    // -----------------------------------------------------------------
    std::cout << "--- PHAN 1: UNIT TESTS (UT-01 -> UT-06) ---" << std::endl;

    // UT-01: Kiem tra SHA-256 chuan NIST FIPS 180-4 & Avalanche Effect
    {
        const std::string hEmpty = sha256("");
        const std::string hAbc = sha256("abc");
        const std::string hHelloWorld = sha256("hello world");
        const std::string hHelloWorldAlt = sha256("hello worle");
        const std::string hLong = sha256(
            "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq");

        bool ok =
            isHex64(hEmpty) &&
            hEmpty == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855" &&
            hAbc == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad" &&
            hHelloWorld == "b94d27b9934d3e08a52e52d7da7dabfac484efe37a5380ee9088f7ace2efcde9" &&
            hLong == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1" &&
            hHelloWorld != hHelloWorldAlt;

        reportTest("UT-01", "SHA-256 NIST FIPS 180-4 & Avalanche Effect", ok);
    }

    // UT-02: Khoi tao Block voi 6 thuoc tinh cong khai & calculateHash()
    {
        Block b(1, "An chuyen 10 coin cho Binh", "000abc");
        bool ok = (b.index == 1) &&
                  (!b.timestamp.empty()) &&
                  (b.data == "An chuyen 10 coin cho Binh") &&
                  (b.previousHash == "000abc") &&
                  (b.nonce == 0) &&
                  isHex64(b.hash) &&
                  (b.hash == b.calculateHash());

        reportTest("UT-02", "Khoi tao Block & tinh nhat quan cua calculateHash()", ok);
    }

    // UT-03: Co che dao khoi mineBlock(difficulty)
    {
        Block b1(1, "Giao dich A -> B", "0");
        b1.mineBlock(1);
        Block b2(2, "Giao dich B -> C", b1.hash);
        b2.mineBlock(2);
        Block b3(3, "Giao dich C -> D", b2.hash);
        b3.mineBlock(3);

        bool ok = (b1.hash.substr(0, 1) == "0") && (b1.hash == b1.calculateHash()) &&
                  (b2.hash.substr(0, 2) == "00") && (b2.hash == b2.calculateHash()) &&
                  (b3.hash.substr(0, 3) == "000") && (b3.hash == b3.calculateHash());

        reportTest("UT-03", "Co che Proof of Work mineBlock(difficulty = 1, 2, 3)", ok);
    }

    // UT-04: Khoi tao Blockchain mac dinh (difficulty = 3) & Genesis Block
    {
        Blockchain bc;
        const Block& genesis = bc.getLatestBlock();
        bool ok = (bc.getDifficulty() == 3) &&
                  (bc.getChainSize() == 1) &&
                  (genesis.index == 0) &&
                  (genesis.previousHash == "0") &&
                  (genesis.hash.substr(0, 3) == "000") &&
                  bc.isChainValid(false);

        reportTest("UT-04", "Khoi tao Blockchain mac dinh & Genesis Block (#0)", ok);
    }

    // UT-05: Them khoi moi addBlock() & cap nhat getLatestBlock()
    {
        Blockchain bc(3);
        const std::string genesisHash = bc.getLatestBlock().hash;
        bc.addBlock("Giao dich 1: An -> Binh 10 coin");
        const Block& b1 = bc.getLatestBlock();

        bool ok = (bc.getChainSize() == 2) &&
                  (b1.index == 1) &&
                  (b1.data == "Giao dich 1: An -> Binh 10 coin") &&
                  (b1.previousHash == genesisHash) &&
                  (b1.hash.substr(0, 3) == "000") &&
                  bc.isChainValid(false);

        reportTest("UT-05", "addBlock() lien ket previousHash & getLatestBlock()", ok);
    }

    // UT-06: Gia lap sua du lieu tamperBlock() & xu ly chi so ngoai pham vi
    {
        Blockchain bc(3);
        bc.addBlock("Giao dich goc");
        bool invalidIndexResult = bc.tamperBlock(99, "Du lieu loi");
        bool negativeIndexResult = bc.tamperBlock(-1, "Du lieu loi");
        bool validTamper = bc.tamperBlock(1, "Giao dich gia mao");

        bool ok = (!invalidIndexResult) &&
                  (!negativeIndexResult) &&
                  validTamper &&
                  (bc.getLatestBlock().data == "Giao dich gia mao") &&
                  (!bc.isChainValid(false));

        reportTest("UT-06", "tamperBlock() sua du lieu & kiem tra chi so hop le", ok);
    }

    // -----------------------------------------------------------------
    // PHAN 2: INTEGRATION TEST (Noi lien tiep 5 khoi sau Genesis)
    // -----------------------------------------------------------------
    std::cout << "\n--- PHAN 2: INTEGRATION TEST (Noi lien tiep 5 khoi) ---" << std::endl;
    {
        auto start = std::chrono::steady_clock::now();
        Blockchain bc(3);
        for (int i = 1; i <= 5; ++i) {
            bc.addBlock("Giao dich tich hop #" + std::to_string(i));
        }
        auto end = std::chrono::steady_clock::now();
        double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

        const auto& chain = bc.getChain();
        bool chainLinksOk = (chain.size() == 6);
        for (std::size_t i = 0; i < chain.size() && chainLinksOk; ++i) {
            if (chain[i].index != static_cast<int>(i)) {
                chainLinksOk = false;
            }
            if (chain[i].hash.substr(0, 3) != "000") {
                chainLinksOk = false;
            }
            if (i == 0 && chain[i].previousHash != "0") {
                chainLinksOk = false;
            }
            if (i > 0 && chain[i].previousHash != chain[i - 1].hash) {
                chainLinksOk = false;
            }
        }
        bool valid = bc.isChainValid(false);

        std::cout << "  [INFO] Thoi gian tao Genesis + dao 5 khoi (d=3): "
                  << std::fixed << std::setprecision(2) << elapsedMs << " ms" << std::endl;

        reportTest("INT-01", "Noi lien tiep 5 khoi (tong 6 khoi) & xac minh toan ven",
                   chainLinksOk && valid);
    }

    // -----------------------------------------------------------------
    // PHAN 3: 6 SECURITY TESTS (SEC-01 den SEC-06)
    // -----------------------------------------------------------------
    std::cout << "\n--- PHAN 3: SECURITY TESTS (SEC-01 -> SEC-06) ---" << std::endl;

    // SEC-01: Chuoi nguyen ven
    {
        Blockchain bc(3);
        bc.addBlock("An chuyen 10 coin cho Binh");
        bc.addBlock("Binh chuyen 5 coin cho Cuong");
        reportTest("SEC-01", "Chuoi nguyen ven -> isChainValid() == true", bc.isChainValid(false));
    }

    // SEC-02: Sua 1 ky tu data Khoi #1
    {
        Blockchain bc(3);
        bc.addBlock("An chuyen 10 coin cho Binh");
        bc.addBlock("Binh chuyen 5 coin cho Cuong");
        bc.tamperBlock(1, "An chuyen 11 coin cho Binh"); // Thay doi 1 ky tu ('0' -> '1')
        reportTest("SEC-02", "Sua 1 ky tu data Khoi #1 -> Phat hien sai lech",
                   !bc.isChainValid(false));
    }

    // SEC-03: Sua va dao lai Khoi #1 nhung khong cap nhat Khoi #2
    {
        Blockchain bc(3);
        bc.addBlock("An chuyen 10 coin cho Binh");
        bc.addBlock("Binh chuyen 5 coin cho Cuong");

        Block& b1 = bc.getChain()[1];
        b1.data = "An chuyen 100 coin cho Binh";
        b1.nonce = 0;
        b1.hash = b1.calculateHash();
        b1.mineBlock(bc.getDifficulty()); // Dao lai Khoi #1 de hop le noi tai va PoW

        // Khoi #2 van giu previousHash cu -> Tang 3 phat hien dut gay lien ket!
        reportTest("SEC-03", "Sua & dao lai Khoi #1, khong cap nhat Khoi #2 -> Dut gay lien ket",
                   !bc.isChainValid(false));
    }

    // SEC-04: Sua previousHash Khoi #2
    {
        Blockchain bc(3);
        bc.addBlock("An chuyen 10 coin cho Binh");
        bc.addBlock("Binh chuyen 5 coin cho Cuong");

        bc.getChain()[2].previousHash = std::string(64, 'f');
        reportTest("SEC-04", "Sua previousHash Khoi #2 -> Phat hien sai lech",
                   !bc.isChainValid(false));
    }

    // SEC-05: Sua nonce / timestamp Khoi #1
    {
        Blockchain bcNonce(3);
        bcNonce.addBlock("An chuyen 10 coin cho Binh");
        bcNonce.addBlock("Binh chuyen 5 coin cho Cuong");
        bcNonce.getChain()[1].nonce += 1;
        bool nonceDetected = !bcNonce.isChainValid(false);

        Blockchain bcTime(3);
        bcTime.addBlock("An chuyen 10 coin cho Binh");
        bcTime.addBlock("Binh chuyen 5 coin cho Cuong");
        bcTime.getChain()[1].timestamp = "2099-12-31 23:59:59";
        bool timeDetected = !bcTime.isChainValid(false);

        reportTest("SEC-05", "Sua nonce / timestamp Khoi #1 -> Phat hien sai lech",
                   nonceDetected && timeDetected);
    }

    // SEC-06: Sua Genesis Block #0
    {
        Blockchain bc(3);
        bc.addBlock("An chuyen 10 coin cho Binh");
        bc.tamperBlock(0, "Genesis Block gia mao");
        reportTest("SEC-06", "Sua Genesis Block #0 -> Phat hien sai lech",
                   !bc.isChainValid(false));
    }

    // -----------------------------------------------------------------
    // TONG KET
    // -----------------------------------------------------------------
    std::cout << "\n=================================================================\n"
              << "KET QUA KIEM THU: " << passedTests << "/" << totalTests << " PASS ("
              << std::fixed << std::setprecision(1)
              << (totalTests > 0 ? (100.0 * passedTests / totalTests) : 0.0) << "%)\n"
              << "=================================================================" << std::endl;

    return (passedTests == totalTests) ? 0 : 1;
}
