#include "Blockchain.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

namespace {

void printMenu() {
    std::cout << "\n========== MENU CHUONG TRINH BLOCKCHAIN ==========\n"
              << "[1] Them khoi moi (Add Block)\n"
              << "[2] Xem toan bo chuoi (View Blockchain)\n"
              << "[3] Kiem tra toan ven chuoi (Validate Chain)\n"
              << "[4] Gia lap sua du lieu khoi (Tamper Data)\n"
              << "[5] Thoat chuong trinh (Exit)\n"
              << "==================================================\n"
              << "Nhap lua chon cua ban (1-5): ";
}

void clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

} // namespace

int main() {
    std::cout << "=== HE THONG MO PHONG BLOCKCHAIN DON GIAN (C++17) ===" << std::endl;
    std::cout << "[INFO] Dang khoi tao Genesis Block (Do kho = 3)..." << std::endl;

    auto initStart = std::chrono::steady_clock::now();
    Blockchain blockchain(3);
    auto initEnd = std::chrono::steady_clock::now();
    double initMs = std::chrono::duration<double, std::milli>(initEnd - initStart).count();

    const Block& genesis = blockchain.getLatestBlock();
    std::cout << "[INFO] Khoi #0 (Genesis) san sang! Nonce = " << genesis.nonce
              << " | Thoi gian = " << std::fixed << std::setprecision(2) << initMs << " ms\n"
              << "       Hash: " << genesis.hash << std::endl;

    int choice = 0;
    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                std::cout << "\n[INFO] Ket thuc phien lam viec." << std::endl;
                break;
            }
            clearInputStream();
            std::cout << "[LOI] Vui long nhap mot so tu 1 den 5!" << std::endl;
            continue;
        }
        clearInputStream();

        if (choice == 1) {
            std::cout << "Nhap noi dung du lieu / giao dich cho khoi moi: ";
            std::string data;
            std::getline(std::cin, data);

            if (data.empty()) {
                std::cout << "[CANH BAO] Du lieu khong duoc de trong!" << std::endl;
                continue;
            }

            std::cout << "[INFO] Dang dao khoi moi (Proof of Work, difficulty = "
                      << blockchain.getDifficulty() << ")..." << std::endl;
            auto start = std::chrono::steady_clock::now();
            blockchain.addBlock(data);
            auto end = std::chrono::steady_clock::now();
            double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

            const Block& latest = blockchain.getLatestBlock();
            std::cout << "[INFO] Da them Khoi #" << latest.index
                      << " thanh cong! (Nonce = " << latest.nonce
                      << ", Thoi gian = " << std::fixed << std::setprecision(2) << elapsedMs << " ms)\n"
                      << "       Hash: " << latest.hash << std::endl;
        } else if (choice == 2) {
            blockchain.displayChain();
        } else if (choice == 3) {
            std::cout << "\n>>> Kiem tra tinh toan ven chuoi:" << std::endl;
            if (blockchain.isChainValid(true)) {
                std::cout << "XAC MINH HE THONG: Chuoi khoi HOP LE!" << std::endl;
            } else {
                std::cout << "XAC MINH HE THONG: Chuoi khoi KHONG HOP LE!" << std::endl;
            }
        } else if (choice == 4) {
            int maxIndex = static_cast<int>(blockchain.getChainSize()) - 1;
            std::cout << "Nhap chi so khoi muon gia lap sua du lieu (0 - " << maxIndex << "): ";
            int targetIndex = -1;
            if (!(std::cin >> targetIndex)) {
                clearInputStream();
                std::cout << "[LOI] Chi so khoi khong hop le!" << std::endl;
                continue;
            }
            clearInputStream();

            if (targetIndex < 0 || targetIndex > maxIndex) {
                std::cout << "[LOI] Chi so khoi phai nam trong khoang 0 den " << maxIndex << "!"
                          << std::endl;
                continue;
            }

            std::cout << "Nhap du lieu gia mao moi cho Khoi #" << targetIndex << ": ";
            std::string fakeData;
            std::getline(std::cin, fakeData);

            if (blockchain.tamperBlock(targetIndex, fakeData)) {
                std::cout << "[GIA LAP] Da sua du lieu Khoi #" << targetIndex
                          << " thanh: \"" << fakeData << "\" (khong dao lai)." << std::endl;
            }
        } else if (choice == 5) {
            std::cout << "Tam biet! Ket thuc chuong trinh SimpleBlockchainCpp." << std::endl;
            break;
        } else {
            std::cout << "[LOI] Lua chon khong hop le. Vui long chon tu 1 den 5!" << std::endl;
        }
    }

    return 0;
}
