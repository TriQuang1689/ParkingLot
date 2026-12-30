# Hệ thống Quản lý Bãi đỗ xe (C++20 OOP)

Đồ án môn học **Lập trình hướng đối tượng (C++)** — **Học viện Kỹ thuật Quân sự (MTA)**  
**Mã học phần:** `12522151` · **Đề tài 15:** Hệ thống Quản lý Bãi đỗ xe (Parking Lot Management System) · **Nhóm:** 4 thành viên

## 1. Kiến trúc & Tính năng chính

- **3 loại phương tiện & OCP + Static Factory:** `OTo` (`20.000 đ/h`, `1.200.000 đ/tháng`, `'O'`), `XeTai` (`40.000 đ/h`, `2.000.000 đ/tháng`, `'T'`), `MoTo` (`5.000 đ/h`, `100.000 đ/tháng`, `'M'`); chuẩn hóa biển số tự động (`PhuongTien::chuanHoaBienSo`) và tạo đối tượng đa hình qua `PhuongTien::taoPhuongTien`.
- **Tách riêng tầng lưu trữ CSV (`LuuTruCSV` — SRP):** Đọc/ghi trực tiếp 3 tệp trong `data/` (`vitri.csv`, `vethang.csv` 6 cột, `ve.csv` 9 cột; `gioRa` rỗng nghĩa là xe đang gửi). Dựng thẳng lên RAM không dùng `std::swap`.
- **Vé tháng `1-1` theo `bienSo` + `matKhau` (`DangKyVeThang`):** Quản lý đơn giản trong `std::vector<DangKyVeThang>`; mật khẩu được đóng gói kín (chỉ `friend class LuuTruCSV` được đọc để lưu file); tự tính `phiThang` bằng hàm ảo `layDonGiaThang()` và tự suy ra `layNgayHetHan()` từ `ngayBatDau + 30 * soThang`.
- **Tính phí thống nhất (`VeGuiXe::tinhPhi`):** Vé thường làm tròn lên theo giờ thực tế; vé tháng áp trần `10h / 24h`; mất vé cộng thêm `50.000 đ` phạt (`traXeMatVe`).
- **Lọc theo loại phương tiện & Thống kê:** `locViTriTheoLoai` (ô đỗ hiện tại), `locVeTheoLoai` (danh sách vé), `xemLichSuXe` và `thongKeDoanhThu` (`THEO_NGAY` chỉ tính phí vé lượt, `THEO_THANG`/`THEO_NAM` cộng thêm `phiThang`).
- **Phân quyền tầng Menu (2 khung / 3 menu):** *Nhân viên* (PIN `1234`), *Khách vãng lai* và *Khách vé tháng* (đăng nhập bằng `bienSo` + `matKhau`).

## 2. Cấu trúc thư mục

```text
ParkingLot chot/
├── CMakeLists.txt
├── README.md
├── data/
│   ├── vitri.csv          # 15 o do co dinh (O01-O05, M01-M05, T01-T05)
│   ├── vethang.csv        # 6 cot: bienSo,matKhau,tenKhachHang,loaiXe,ngayBatDau,soThang
│   └── ve.csv             # 9 cot: maVe,bienSo,loaiXe,maViTri,gioVao,gioRa,donGiaGio,phiGuiXe,dungVeThang
├── docs/
│   ├── ParkingLot.puml
│   ├── ParkingLot.png
│   └── kichBanDemo.md     # Kich ban demo van dap & test tay
├── include/
│   ├── KieuDuLieu.h, NgoaiLe.h
│   ├── PhuongTien.h, OTo.h, XeTai.h, MoTo.h
│   ├── ViTriDo.h, VeGuiXe.h, DangKyVeThang.h
│   ├── BaiDoXe.h, LuuTruCSV.h
├── src/
│   ├── main.cpp
│   ├── PhuongTien.cpp, OTo.cpp, XeTai.cpp, MoTo.cpp
│   ├── ViTriDo.cpp, VeGuiXe.cpp, DangKyVeThang.cpp
│   ├── BaiDoXe_VaoRa.cpp, BaiDoXe_VeThang.cpp, BaiDoXe_ThongKe.cpp
│   └── LuuTruCSV.cpp
└── tests/
    └── test_main.cpp      # 11 kich ban kiem thu tu dong (RAII backup CSV)
```

## 3. Build, Chạy & Dữ liệu mẫu

Luôn chạy chương trình từ **thư mục gốc dự án** để đường dẫn tương đối `data/` khớp chính xác.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure --verbose
.\build\QuanLyBaiDoXe.exe
```

**Tài khoản mẫu có sẵn:** *(Chi tiết từng bước demo xem tại [docs/kichBanDemo.md](docs/kichBanDemo.md).)*
- **Cổng Nhân viên (PIN):** `1234`
- **Cổng Khách vé tháng:** `30A99999` / `123456` (Ô tô — Nguyen Van An, đang đỗ tại `O01` với vé `VE0003`) và `29B88888` / `654321` (Mô tô — Tran Thi Binh).
- **Xe thường đang đỗ:** Xe tải `51C55555` tại `T01` với vé `VE0004`.

## 4. Phân công nhóm 4 thành viên (25% × 4)

| Thành viên | Họ và tên | Tệp chính |
| :--- | :--- | :--- |
| **TV 1 (Nhóm trưởng)** | Quang Minh Trí | `KieuDuLieu.h`, `NgoaiLe.h`, `ViTriDo.*`, `VeGuiXe.*`, `BaiDoXe.h`, `BaiDoXe_VaoRa.cpp`, `CMakeLists.txt`, `docs/ParkingLot.*` |
| **TV 2** | Đặng Hoàng Tân | `PhuongTien.*`, `OTo.*`, `XeTai.*`, `MoTo.*` |
| **TV 3** | Nguyễn Hữu Nam | `DangKyVeThang.*`, `BaiDoXe_VeThang.cpp` |
| **TV 4** | Lê Nguyễn Gia Bảo | `LuuTruCSV.*`, `BaiDoXe_ThongKe.cpp`, `src/main.cpp`, `tests/test_main.cpp`, `data/*.csv` |
