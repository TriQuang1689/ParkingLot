#include "BaiDoXe.h"
#include "NgoaiLe.h"
#include "NguoiDung.h"

#include <chrono>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace {

void inThongTinVeThang(const DangKyVeThang& ve, MocThoiGian mocKiemTra) {
    std::cout << "  - Ma dang ky : " << ve.layMaDangKy() << "\n"
              << "  - Bien so    : " << ve.layBienSo() << "\n"
              << "  - Ma KH      : " << ve.layMaKhachHang() << "\n"
              << "  - Loai xe    : " << loaiPhuongTienHienThi(ve.layLoaiXe()) << "\n"
              << "  - Ngay BD    : " << formatMocThoiGian(ve.layNgayBatDau()) << "\n"
              << "  - Ngay HH    : " << formatMocThoiGian(ve.layNgayHetHan()) << "\n"
              << "  - Tong phi   : " << ve.layPhiThang() << " VND\n"
              << "  - Con han    : " << (ve.conHieuLuc(mocKiemTra) ? "CON HIEU LUC" : "HET HAN") << "\n";
    if (ve.sapHetHan(mocKiemTra, 3)) {
        auto gioConLai = std::chrono::duration_cast<std::chrono::hours>(ve.layNgayHetHan() - mocKiemTra).count();
        std::cout << "  [CANH BAO] Ve sap het han trong <= 3 ngay (con ~" << gioConLai << " gio)!\n";
    }
}

void chayKichBanDemoTuDong() {
    std::cout << "\n==========================================================\n";
    std::cout << " DEMO TU DONG - TV3: VE THANG & PHAN QUYEN NGUOI DUNG\n";
    std::cout << "==========================================================\n";

    BaiDoXe baiDoXe(std::make_unique<TinhPhiTheoGio>(), "data_demo");

    // 1. Khoi tao 2 vai tro: NhanVienQuanLy va KhachHang
    NhanVienQuanLy quanLy("NV01", "Nguyen Van Quan Ly", "Ca sang");
    KhachHang khach1("KH01", "Tran Thi Minh", "0901234567", {"51A-123.45"});
    KhachHang khach2("KH02", "Le Hoang Nam", "0987654321", {"29H1-888.99"});

    OTo xeKhach1("51a-123.45", "Tran Thi Minh");
    MoTo xeKhach2("29h1 88899", "Le Hoang Nam");

    MocThoiGian ngayDangKy = taoMocThoiGian(2026, 3, 1, 8, 0, 0);

    std::cout << "\n[1] Dang nhap 2 vai tro & kiem tra coQuyenQuanLy():\n";
    std::cout << "  - " << quanLy.layHoTen() << " -> coQuyenQuanLy = "
              << (quanLy.coQuyenQuanLy() ? "true" : "false") << "\n";
    std::cout << "  - " << khach1.layHoTen() << " -> coQuyenQuanLy = "
              << (khach1.coQuyenQuanLy() ? "true" : "false") << "\n";

    // 2. Test phan quyen: KhachHang co gang dangKyVeThang -> LoiKhongDuQuyen
    std::cout << "\n[2] Test phan quyen dangKyVeThang:\n";
    try {
        baiDoXe.dangKyVeThang(khach1, khach1, xeKhach1, 1, ngayDangKy);
    } catch (const LoiKhongDuQuyen& ex) {
        std::cout << "  [OK - Bi chan] KhachHang dang ky -> LoiKhongDuQuyen: " << ex.what() << "\n";
    }

    // NhanVienQuanLy dang ky ve thang thanh cong
    std::string maVe1 = baiDoXe.dangKyVeThang(quanLy, khach1, xeKhach1, 1, ngayDangKy);
    std::string maVe2 = baiDoXe.dangKyVeThang(quanLy, khach2, xeKhach2, 2, ngayDangKy);
    std::cout << "  [OK] NhanVienQuanLy da dang ky thanh cong: " << maVe1 << " (KH01), " << maVe2 << " (KH02).\n";

    // 3. Test kiem soat quyen duocXemBienSo qua xemThongTinVeThang
    std::cout << "\n[3] Test kiem soat quyen duocXemBienSo:\n";
    auto kqKhach1XemXeMinh = baiDoXe.xemThongTinVeThang(khach1, "51a12345");
    if (kqKhach1XemXeMinh.has_value()) {
        std::cout << "  [OK] KH01 xem ve xe cua minh (51a12345):\n";
        inThongTinVeThang(*kqKhach1XemXeMinh, ngayDangKy);
    }

    try {
        (void)baiDoXe.xemThongTinVeThang(khach1, "29H1-888.99");
    } catch (const LoiKhongDuQuyen& ex) {
        std::cout << "  [OK - Bi chan] KH01 co xem xe KH02 -> LoiKhongDuQuyen: " << ex.what() << "\n";
    }

    auto kqQuanLyXemXe2 = baiDoXe.xemThongTinVeThang(quanLy, maVe2);
    if (kqQuanLyXemXe2.has_value()) {
        std::cout << "  [OK] NhanVienQuanLy xem duoc ve cua KH02 (" << kqQuanLyXemXe2->layBienSo() << ").\n";
    }

    // 4. Test canh bao sap het han <= 3 ngay
    std::cout << "\n[4] Test canh bao sap het han <= 3 ngay (Ve 1 thang het han 2026-03-31 08:00:00):\n";
    MocThoiGian mocCon5Ngay = taoMocThoiGian(2026, 3, 26, 8, 0, 0);
    MocThoiGian mocCon3Ngay = taoMocThoiGian(2026, 3, 28, 8, 0, 0);
    MocThoiGian mocCon1Ngay = taoMocThoiGian(2026, 3, 30, 8, 0, 0);
    MocThoiGian mocQuaHan   = taoMocThoiGian(2026, 4, 1, 8, 0, 0);

    std::cout << "  - Tai 2026-03-26 (con 5 ngay): so ve sap het han = "
              << baiDoXe.layDanhSachVeSapHetHan(quanLy, mocCon5Ngay, 3).size() << "\n";

    auto dsCanhBao3 = baiDoXe.layDanhSachVeSapHetHan(quanLy, mocCon3Ngay, 3);
    std::cout << "  - Tai 2026-03-28 (con 3 ngay): so ve sap het han = " << dsCanhBao3.size() << "\n";
    for (const auto& ve : dsCanhBao3) {
        inThongTinVeThang(ve, mocCon3Ngay);
    }

    std::cout << "  - Tai 2026-03-30 (con 1 ngay): kiemTraVeThangConHan = "
              << (baiDoXe.kiemTraVeThangConHan("51A12345", mocCon1Ngay) ? "true" : "false")
              << ", sapHetHan = "
              << (baiDoXe.layDanhSachVeSapHetHan(khach1, mocCon1Ngay, 3).size() == 1 ? "CANH BAO" : "KHONG") << "\n";

    std::cout << "  - Tai 2026-04-01 (qua han): kiemTraVeThangConHan = "
              << (baiDoXe.kiemTraVeThangConHan("51A12345", mocQuaHan) ? "true" : "false") << "\n";

    // 5. Test gia han ve thang & kiem tra phan quyen gia han
    std::cout << "\n[5] Test giaHanVeThang & phan quyen:\n";
    try {
        baiDoXe.giaHanVeThang(khach1, maVe1, 1);
    } catch (const LoiKhongDuQuyen& ex) {
        std::cout << "  [OK - Bi chan] KhachHang tu gia han -> LoiKhongDuQuyen: " << ex.what() << "\n";
    }

    TienTe phiGiaHan = baiDoXe.giaHanVeThang(quanLy, maVe1, 1);
    std::cout << "  [OK] NhanVienQuanLy gia han " << maVe1 << " them 1 thang. Phi thu them: "
              << phiGiaHan << " VND\n";
    std::cout << "  - Kiem tra lai hieu luc tai 2026-04-01: "
              << (baiDoXe.kiemTraVeThangConHan("51A12345", mocQuaHan) ? "CON HIEU LUC" : "HET HAN") << "\n";

    std::cout << "\n[6] Du lieu ve thang da duoc tu dong luu CSV tai thu muc: data_demo/ve_thang.csv\n";
}

std::unique_ptr<PhuongTien> taoPhuongTienTuLuaChon(int loai, const std::string& bienSo, const std::string& chuXe) {
    switch (loai) {
        case 1: return std::make_unique<OTo>(bienSo, chuXe);
        case 2: return std::make_unique<XeTai>(bienSo, chuXe);
        case 3: return std::make_unique<MoTo>(bienSo, chuXe);
        default: throw LoiDuLieuKhongHopLe("Loai phuong tien khong hop le.");
    }
}

void menuTuongTac() {
    BaiDoXe baiDoXe(std::make_unique<TinhPhiTheoGio>(), "data_cli");
    baiDoXe.docDuLieuCSV();

    NhanVienQuanLy quanLy("NV01", "Nguyen Van Quan Ly", "Ca hanh chinh");
    KhachHang khach1("KH01", "Tran Thi Minh", "0901234567", {"51A-123.45"});
    KhachHang khach2("KH02", "Le Hoang Nam", "0987654321", {"29H1-888.99"});

    // Mac dinh dang nhap duoi vai tro Quan ly
    NguoiDung* nguoiDangNhap = &quanLy;
    MocThoiGian mocHienTai = taoMocThoiGian(2026, 3, 29, 9, 0, 0);

    // Seed 1 ve sap het han neu thu muc rong de tien test ngay
    if (baiDoXe.layTatCaVeThang(quanLy).empty()) {
        OTo xeMau("51A-123.45", "Tran Thi Minh");
        baiDoXe.dangKyVeThang(quanLy, khach1, xeMau, 1, taoMocThoiGian(2026, 3, 1, 9, 0, 0));
    }

    while (true) {
        std::cout << "\n----------------------------------------------------------\n";
        std::cout << "TAI KHOAN HIEN TAI: " << nguoiDangNhap->layHoTen()
                  << " [" << (nguoiDangNhap->coQuyenQuanLy() ? "NhanVienQuanLy" : "KhachHang") << "]\n";
        std::cout << "MOC THOI GIAN GIA LAP: " << formatMocThoiGian(mocHienTai) << "\n";
        std::cout << "----------------------------------------------------------\n";
        std::cout << "1. Chuyen doi tai khoan dang nhap (Quan ly / KH01 / KH02)\n";
        std::cout << "2. Dang ky ve thang (chi Quan ly)\n";
        std::cout << "3. Gia han ve thang (chi Quan ly)\n";
        std::cout << "4. Kiem tra ve thang con han theo bien so\n";
        std::cout << "5. Xem thong tin ve thang (kiem tra duocXemBienSo)\n";
        std::cout << "6. Xem canh bao ve thang sap het han <= 3 ngay\n";
        std::cout << "7. Doi moc thoi gian gia lap\n";
        std::cout << "0. Quay lai / Thoat\n";
        std::cout << "Chon chuc nang: ";

        int chon = -1;
        if (!(std::cin >> chon)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (chon == 0) {
            break;
        }

        try {
            if (chon == 1) {
                std::cout << "Chon tai khoan (1: NhanVienQuanLy NV01, 2: KhachHang KH01 [51A-123.45], 3: KhachHang KH02 [29H1-888.99]): ";
                int tk = 1;
                std::cin >> tk;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                if (tk == 1) nguoiDangNhap = &quanLy;
                else if (tk == 2) nguoiDangNhap = &khach1;
                else if (tk == 3) nguoiDangNhap = &khach2;
                else std::cout << "Lua chon khong hop le.\n";
            } else if (chon == 2) {
                std::cout << "Chon khach hang (1: KH01, 2: KH02): ";
                int chonKH = 1;
                std::cin >> chonKH;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                KhachHang& kh = (chonKH == 2) ? khach2 : khach1;

                std::string bienSo;
                std::cout << "Nhap bien so xe: ";
                std::getline(std::cin, bienSo);

                int loai = 1, soThang = 1;
                std::cout << "Loai xe (1: O to, 2: Xe tai, 3: Mo to): ";
                std::cin >> loai;
                std::cout << "So thang dang ky: ";
                std::cin >> soThang;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                auto pt = taoPhuongTienTuLuaChon(loai, bienSo, kh.layHoTen());
                std::string ma = baiDoXe.dangKyVeThang(*nguoiDangNhap, kh, *pt, soThang, mocHienTai);
                std::cout << "Dang ky thanh cong! Ma ve thang: " << ma << "\n";
            } else if (chon == 3) {
                std::string maHoacBienSo;
                int soThang = 1;
                std::cout << "Nhap ma dang ky (VD: VT0001) hoac bien so: ";
                std::getline(std::cin, maHoacBienSo);
                std::cout << "So thang muon gia han: ";
                std::cin >> soThang;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                TienTe phi = baiDoXe.giaHanVeThang(*nguoiDangNhap, maHoacBienSo, soThang);
                std::cout << "Gia han thanh cong! Phi thu them: " << phi << " VND\n";
            } else if (chon == 4) {
                std::string bienSo;
                std::cout << "Nhap bien so can kiem tra: ";
                std::getline(std::cin, bienSo);
                bool conHan = baiDoXe.kiemTraVeThangConHan(bienSo, mocHienTai);
                std::cout << "Ket qua: " << (conHan ? "CON HIEU LUC" : "KHONG CO / HET HAN") << "\n";
            } else if (chon == 5) {
                std::string maHoacBienSo;
                std::cout << "Nhap ma dang ky hoac bien so can xem: ";
                std::getline(std::cin, maHoacBienSo);
                auto kq = baiDoXe.xemThongTinVeThang(*nguoiDangNhap, maHoacBienSo);
                if (!kq.has_value()) {
                    std::cout << "Khong tim thay thong tin ve thang cho xe nay.\n";
                } else {
                    inThongTinVeThang(*kq, mocHienTai);
                }
            } else if (chon == 6) {
                auto ds = baiDoXe.layDanhSachVeSapHetHan(*nguoiDangNhap, mocHienTai, 3);
                if (ds.empty()) {
                    std::cout << "Khong co ve thang nao sap het han trong <= 3 ngay thuoc pham vi quyen cua ban.\n";
                } else {
                    std::cout << "Co " << ds.size() << " ve thang sap het han (<= 3 ngay):\n";
                    for (const auto& ve : ds) {
                        inThongTinVeThang(ve, mocHienTai);
                    }
                }
            } else if (chon == 7) {
                int nam, thang, ngay;
                std::cout << "Nhap nam thang ngay (VD: 2026 3 30): ";
                std::cin >> nam >> thang >> ngay;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                mocHienTai = taoMocThoiGian(nam, thang, ngay, 9, 0, 0);
                std::cout << "Da cap nhat moc thoi gian gia lap.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "[LOI] " << ex.what() << "\n";
        }
    }
}

} // namespace

int main() {
    chayKichBanDemoTuDong();

    std::cout << "\nBan co muon vao Menu tuong tac CLI khong? (1: Co, 0: Thoat): ";
    int luaChon = 0;
    if (std::cin >> luaChon && luaChon == 1) {
        menuTuongTac();
    }
    return 0;
}
