# Kịch Bản Chạy Thử & Demo Vấn Đáp (`ParkingLot` — Đề tài 15)

Luôn chạy chương trình từ **thư mục gốc dự án** (hoặc nhấn **`F5`** trong VS Code) để đường dẫn tương đối `data/` khớp chính xác.

## Dữ liệu mẫu gốc trong `data/`

- **Mã PIN cổng Nhân viên:** `1234`
- **15 ô đỗ cố định (`data/vitri.csv`):** `O01–O05` (Ô tô), `M01–M05` (Mô tô), `T01–T05` (Xe tải).
- **Vé tháng mẫu (`data/vethang.csv`):**
  - `30A99999` / `123456` — Ô tô (`Nguyen Van An`, 1 tháng từ `2026-12-10`, đang đỗ tại `O01`, mã vé **`VE0003`**).
  - `29B88888` / `654321` — Mô tô (`Tran Thi Binh`, 2 tháng từ `2026-12-15`).
- **Xe thường đang đỗ (`data/ve.csv`):** Xe tải `51C55555` tại `T01`, mã vé **`VE0004`**.

> **Lưu ý:** Sao lưu nhanh 3 file gốc trong `data/` trước khi tập dượt demo tay, để lúc bảo vệ chính thức các mã vé mẫu `VE0003` và `VE0004` vẫn còn nguyên.

---

## 1. Kiểm thử tự động 11 kịch bản (`test_app.exe` — ~0,4 giây)

Chạy bằng Terminal (hoặc nhấn `Ctrl + Shift + D` → chọn **`Run AutoTests (test_app)`** → **`F5`**):

```powershell
.\build\test_app.exe
```

Chương trình in báo cáo đầy đủ **Tình huống / Kỳ vọng / Thực tế / `[ DAT ]`** cho cả 11 kịch bản và tự sao lưu/khôi phục 3 file `data/*.csv` qua RAII `SaoLuuDuLieu`.

---

## 2. Kịch bản Demo tay trên `QuanLyBaiDoXe.exe` (8–10 phút — Phân quyền tách sạch)

### Phần 1 — Cổng Khách vãng lai: Gửi xe, Lấy xe & Đăng ký vé tháng (2 phút)
1. Mở chương trình (`F5`) → chọn `2` (Cổng Khách hàng) → `1` (Khách vãng lai).
2. Bấm **`2`** (Lọc vị trí trống) → chọn `0` (Ô tô) → **Kỳ vọng:** Chỉ hiện 5 ô `O01–O05`, **không lộ biển số xe khác** (`4/5` trống).
3. Bấm **`3`** (Gửi xe) → chọn `0` (Ô tô) → nhập `30a-666.66` → **Kỳ vọng:** chuẩn hóa `30A66666` qua Static Factory `PhuongTien::taoPhuongTien`, cấp ô `O02`, in mã vé **`VE0005`**.
4. Bấm **`4`** (Lấy xe) → nhập `VE0005` → **Kỳ vọng:** thu `20000 VND` (tối thiểu 1 giờ) và giải phóng `O02`.
5. Thử trả lại vé đã thanh toán (`4` → `VE0005`) → **Kỳ vọng:** `[LOI] Ve VE0005 da thanh toan truoc do` (`LoiVeKhongHopLe`).
6. Thử đăng ký vé tháng trùng `1-1` (`5` → chọn `0` → biển `30A99999`, tên `Test`, mật khẩu `111111`, `1` tháng) → **Kỳ vọng:** `[LOI] Bien so 30A99999 da co ve thang, vui long su dung gia han`.

### Phần 2 — Cổng Khách vé tháng: Xác thực & Trần `10h/24h` (2 phút)
1. Quay lại (`0`) → chọn `2` → `2` (Khách vé tháng).
2. Thử sai mật khẩu (`30A99999` / `sai123`) → **Kỳ vọng:** `[LOI] Sai bien so hoac mat khau ve thang`.
3. Đăng nhập đúng **`30A99999`** / **`123456`**.
4. Bấm **`3`** (Xem thông tin & hạn vé tháng) và **`5`** (Xem lịch sử xe mình, thấy `VE0003` đang `DANG_GUI`).
5. Thử lấy nhầm vé của người khác: bấm **`2`** → nhập `VE0001` → **Kỳ vọng:** `[LOI] Ma ve khong thuoc phuong tien trong phien dang nhap`.
6. Lấy đúng xe mình: bấm **`2`** → nhập **`VE0003`** → **Kỳ vọng:** thanh toán theo trần `10h/24h` và giải phóng `O01`.

### Phần 3 — Cổng Nhân viên: Giám sát, Xử lý mất vé & Thống kê (2,5 phút)
1. Đăng xuất (`0`) → chọn `1` (Cổng Nhân viên) → thử sai PIN `0000` → **Kỳ vọng:** `[LOI] Ma PIN nhan vien khong chinh xac`.
2. Đăng nhập đúng PIN **`1234`** → bấm **`1`** (Xem sơ đồ) → **Kỳ vọng:** hiện đủ biển số (`T01` vẫn đang `DA DO` — `51C55555`).
3. Bấm **`3`** (Xử lý trả xe mất vé — **độc quyền Nhân viên**) → nhập `51c-555.55` → **Kỳ vọng:** thu phí xe tải + `50000 VND` phạt mất vé và giải phóng `T01`.
4. Bấm **`4`** (Tra cứu vé tháng & lịch sử) → nhập `30A99999` → thấy thông tin vé tháng và lịch sử các lượt gửi.
5. Bấm **`5`** (Lọc danh sách vé theo loại xe) → chọn `0` (Ô tô) → lọc bằng `std::copy_if` + in bằng `operator<<`.
6. Bấm **`6`** (Thống kê doanh thu) → so sánh `0` (Theo ngày: chỉ phí vé lượt) với `1` (Theo tháng: cộng thêm `phiThang`).

### Phần 4 — Bền vững CSV (1 phút)
1. Thoát chương trình (`0` → `0`) rồi nhấn **`F5`** mở lại.
2. Vào Nhân viên (`1` → `1234`) → bấm **`1`** (Xem sơ đồ) → **Kỳ vọng:** Cả `15/15` ô đều `TRONG`, toàn bộ giao dịch đã lưu bền vững trong `data/ve.csv`.
