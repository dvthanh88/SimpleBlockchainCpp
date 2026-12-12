# SimpleBlockchainCpp

**Bài tập lớn môn Công nghệ Blockchain** — Khoa Công nghệ thông tin, Trường Đại học Hải Phòng.  
**Đề tài:** Xây dựng Blockchain đơn giản từ đầu bằng ngôn ngữ C++17 (tự cài đặt thuật toán băm SHA-256 chuẩn NIST FIPS 180-4, cơ chế Proof of Work và kiểm tra tính toàn vẹn dữ liệu 3 tầng).

---

## Thông tin nhóm thực hiện

- **Giảng viên hướng dẫn:** ThS. Đào Việt Anh
- **Lớp:** CNTT5.K25
- **Nhóm thực hiện:** Nhóm 13
  1. **Dương Văn Thành** (Nhóm trưởng) — MSSV: `243148201211`
  2. **Vũ Thị Thu Hiền** — MSSV: `243148201325`
  3. **Nguyễn Thị Bích Toàn** — MSSV: `243148201237`

---

## Cấu trúc thư mục

```text
SimpleBlockchainCpp/
├── include/
│   ├── SHA256.h            # Khai báo thuật toán băm SHA-256 (NIST FIPS 180-4)
│   ├── Block.h             # Khai báo lớp Block (6 thuộc tính công khai)
│   └── Blockchain.h        # Khai báo lớp Blockchain (PoW & kiểm tra toàn vẹn 3 tầng)
├── src/
│   ├── SHA256.cpp          # Cài đặt chi tiết SHA-256 (không dùng thư viện ngoài)
│   ├── Block.cpp           # Cài đặt Block, calculateHash() và mineBlock()
│   ├── Blockchain.cpp      # Cài đặt Genesis Block, addBlock(), isChainValid(), tamperBlock()
│   └── main.cpp            # Giao diện dòng lệnh (CLI) tương tác 5 chức năng
├── tests/
│   └── test_blockchain.cpp # Bộ kiểm thử Unit Test (UT-01..06), Integration Test & Security Test (SEC-01..06)
├── .gitignore
└── README.md
```

---

## Yêu cầu môi trường

- Trình biên dịch `g++` (GCC / MinGW-w64) hỗ trợ chuẩn **C++17** (`-std=c++17`)
- Hệ điều hành Windows 10/11 (PowerShell / CMD) hoặc Linux / macOS
- Không phụ thuộc thư viện mật mã bên ngoài

---

## Hướng dẫn biên dịch và chạy

### 1. Biên dịch và chạy bộ kiểm thử tự động (`test_blockchain.exe`)

```powershell
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/SHA256.cpp src/Block.cpp src/Blockchain.cpp tests/test_blockchain.cpp -o test_blockchain.exe
.\test_blockchain.exe
```

Bộ kiểm thử bao gồm:
- **6 Unit Tests (`UT-01` đến `UT-06`):** Kiểm chứng vector chuẩn SHA-256 (`sha256("hello world") == "b94d27b9934d3e08a52e52d7da7dabfac484efe37a5380ee9088f7ace2efcde9"`), hiệu ứng tuyết lở, khởi tạo `Block`, đào khối `mineBlock`, khởi tạo Genesis Block, `addBlock`, và `tamperBlock`.
- **Integration Test:** Nối liên tiếp 5 khối sau Genesis Block (tổng 6 khối) và kiểm tra tính toàn vẹn + đo thời gian thực thi.
- **6 Security Tests (`SEC-01` đến `SEC-06`):** Chuỗi nguyên vẹn, sửa 1 ký tự data Khối #1, sửa và đào lại Khối #1 nhưng không cập nhật Khối #2, sửa `previousHash` Khối #2, sửa `nonce`/`timestamp` Khối #1, và sửa Genesis Block #0.

### 2. Biên dịch và chạy ứng dụng chính (`blockchain.exe`)

```powershell
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/SHA256.cpp src/Block.cpp src/Blockchain.cpp src/main.cpp -o blockchain.exe
.\blockchain.exe
```

### 3. Các chức năng trên giao diện CLI

1. `[1] Them khoi moi (Add Block)` — Nhập dữ liệu giao dịch mới và thực hiện đào khối (`difficulty = 3`).
2. `[2] Xem toan bo chuoi (View Blockchain)` — Hiển thị chi tiết toàn bộ các khối từ Genesis Block đến khối mới nhất.
3. `[3] Kiem tra toan ven chuoi (Validate Chain)` — Thực hiện kiểm tra 3 tầng (hash nội tại, điều kiện `"000"` ở đầu hash, và liên kết `previousHash`).
4. `[4] Gia lap sua du lieu khoi (Tamper Data)` — Cố tình sửa dữ liệu của một khối bất kỳ để kiểm chứng khả năng phát hiện sai lệch.
5. `[5] Thoat chuong trinh (Exit)` — Thoát chương trình.
