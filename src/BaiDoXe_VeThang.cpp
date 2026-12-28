#include "BaiDoXe.h"
#include "NgoaiLe.h"
#include "NguoiDung.h"

#include <algorithm>
#include <iomanip>
#include <sstream>

std::string BaiDoXe::taoMaVeThangMoi() const {
    int thuTu = static_cast<int>(danhSachVeThang.size()) + 1;
    while (true) {
        std::ostringstream oss;
        oss << "VT" << std::setw(4) << std::setfill('0') << thuTu;
        std::string ungVien = oss.str();

        bool trung = std::any_of(
            danhSachVeThang.begin(),
            danhSachVeThang.end(),
            [&](const DangKyVeThang& ve) { return ve.layMaDangKy() == ungVien; });
        if (!trung) {
            return ungVien;
        }
        ++thuTu;
    }
}

DangKyVeThang* BaiDoXe::timVeThangTheoMaHoacBienSo(const std::string& maHoacBienSo) {
    // 1. Uu tien tim chinh xac theo maDangKy
    for (auto& ve : danhSachVeThang) {
        if (ve.layMaDangKy() == maHoacBienSo) {
            return &ve;
        }
    }

    // 2. Neu khong trung maDangKy, tim theo bien so chuan hoa (lay ve co ngayHetHan muon nhat)
    std::string bienSoChuan = PhuongTien::chuanHoaBienSo(maHoacBienSo);
    if (bienSoChuan.empty()) {
        return nullptr;
    }

    DangKyVeThang* ketQua = nullptr;
    for (auto& ve : danhSachVeThang) {
        if (ve.layBienSo() == bienSoChuan) {
            if (!ketQua || ve.layNgayHetHan() > ketQua->layNgayHetHan()) {
                ketQua = &ve;
            }
        }
    }
    return ketQua;
}

const DangKyVeThang* BaiDoXe::timVeThangTheoMaHoacBienSo(const std::string& maHoacBienSo) const {
    for (const auto& ve : danhSachVeThang) {
        if (ve.layMaDangKy() == maHoacBienSo) {
            return &ve;
        }
    }

    std::string bienSoChuan = PhuongTien::chuanHoaBienSo(maHoacBienSo);
    if (bienSoChuan.empty()) {
        return nullptr;
    }

    const DangKyVeThang* ketQua = nullptr;
    for (const auto& ve : danhSachVeThang) {
        if (ve.layBienSo() == bienSoChuan) {
            if (!ketQua || ve.layNgayHetHan() > ketQua->layNgayHetHan()) {
                ketQua = &ve;
            }
        }
    }
    return ketQua;
}

std::string BaiDoXe::dangKyVeThang(const NguoiDung& nguoiDung,
                                   KhachHang& khachHang,
                                   const PhuongTien& phuongTien,
                                   int soThang,
                                   MocThoiGian ngayBatDau) {
    if (!nguoiDung.coQuyenQuanLy()) {
        throw LoiKhongDuQuyen("Chi nhan vien quan ly moi co quyen dang ky ve thang.");
    }
    if (soThang <= 0) {
        throw LoiDuLieuKhongHopLe("So thang dang ky phai lon hon 0.");
    }

    std::string bienSoChuan = PhuongTien::chuanHoaBienSo(phuongTien.layBienSo());
    if (bienSoChuan.empty()) {
        throw LoiDuLieuKhongHopLe("Bien so xe khong hop le.");
    }

    if (kiemTraVeThangConHan(bienSoChuan, ngayBatDau)) {
        throw LoiVeKhongHopLe("Bien so " + bienSoChuan + " da co ve thang con hieu luc. Hay su dung gia han.");
    }

    std::string maDangKy = taoMaVeThangMoi();
    TienTe phiThang = static_cast<TienTe>(soThang) * phuongTien.layDonGiaThang();
    MocThoiGian ngayHetHan = ngayBatDau + std::chrono::days{30LL * soThang};

    danhSachVeThang.emplace_back(
        maDangKy,
        bienSoChuan,
        khachHang.layMaNguoiDung(),
        phuongTien.layLoaiXe(),
        ngayBatDau,
        ngayHetHan,
        phiThang);

    // Tu dong gan bien so cho khach hang de khach hang co quyen duocXemBienSo
    khachHang.themBienSo(bienSoChuan);

    // Tu dong luu CSV sau moi giao dich theo quy uoc UML
    luuDuLieuCSV();

    return maDangKy;
}

TienTe BaiDoXe::giaHanVeThang(const NguoiDung& nguoiDung,
                              const std::string& maDangKyHoacBienSo,
                              int soThang) {
    if (!nguoiDung.coQuyenQuanLy()) {
        throw LoiKhongDuQuyen("Chi nhan vien quan ly moi co quyen gia han ve thang.");
    }
    if (maDangKyHoacBienSo.empty()) {
        throw LoiDuLieuKhongHopLe("Ma dang ky hoac bien so khong duoc de trong.");
    }
    if (soThang <= 0) {
        throw LoiDuLieuKhongHopLe("So thang gia han phai lon hon 0.");
    }

    DangKyVeThang* ve = timVeThangTheoMaHoacBienSo(maDangKyHoacBienSo);
    if (!ve) {
        throw LoiVeKhongHopLe("Khong tim thay ve thang cho: " + maDangKyHoacBienSo);
    }

    TienTe phiThem = static_cast<TienTe>(soThang) * PhuongTien::layDonGiaThangTheoLoai(ve->layLoaiXe());
    ve->giaHan(soThang, phiThem);

    // Tu dong luu CSV sau moi giao dich theo quy uoc UML
    luuDuLieuCSV();

    return phiThem;
}

bool BaiDoXe::kiemTraVeThangConHan(const std::string& bienSo, MocThoiGian thoiDiem) const {
    std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty()) {
        return false;
    }

    return std::any_of(
        danhSachVeThang.begin(),
        danhSachVeThang.end(),
        [&](const DangKyVeThang& ve) {
            return ve.layBienSo() == bienSoChuan && ve.conHieuLuc(thoiDiem);
        });
}

std::optional<DangKyVeThang> BaiDoXe::xemThongTinVeThang(
    const NguoiDung& nguoiDung,
    const std::string& maDangKyHoacBienSo) const {
    if (maDangKyHoacBienSo.empty()) {
        throw LoiDuLieuKhongHopLe("Thong tin tra cuu khong duoc de trong.");
    }

    // 1. Kiem tra neu nguoi dung truyen vao maDangKy
    for (const auto& ve : danhSachVeThang) {
        if (ve.layMaDangKy() == maDangKyHoacBienSo) {
            if (!nguoiDung.duocXemBienSo(ve.layBienSo())) {
                throw LoiKhongDuQuyen("Ban khong co quyen xem thong tin ve thang cua bien so " + ve.layBienSo() + ".");
            }
            return ve;
        }
    }

    // 2. Neu khong phai maDangKy -> xu ly nhu bien so xe
    std::string bienSoChuan = PhuongTien::chuanHoaBienSo(maDangKyHoacBienSo);
    if (bienSoChuan.empty()) {
        throw LoiDuLieuKhongHopLe("Ma dang ky hoac bien so khong hop le.");
    }

    // Kiem tra quyen duocXemBienSo truoc khi tra ve thong tin (tranh do thong tin nguoi khac)
    if (!nguoiDung.duocXemBienSo(bienSoChuan)) {
        throw LoiKhongDuQuyen("Ban khong co quyen xem thong tin ve thang cua bien so " + bienSoChuan + ".");
    }

    const DangKyVeThang* ketQua = nullptr;
    for (const auto& ve : danhSachVeThang) {
        if (ve.layBienSo() == bienSoChuan) {
            if (!ketQua || ve.layNgayHetHan() > ketQua->layNgayHetHan()) {
                ketQua = &ve;
            }
        }
    }
    if (!ketQua) {
        return std::nullopt;
    }
    return *ketQua;
}

std::vector<DangKyVeThang> BaiDoXe::layDanhSachVeSapHetHan(const NguoiDung& nguoiDung,
                                                            MocThoiGian thoiDiem,
                                                            int soNgayCanhBao) const {
    if (soNgayCanhBao < 0) {
        throw LoiDuLieuKhongHopLe("So ngay canh bao khong duoc am.");
    }

    std::vector<DangKyVeThang> ketQua;
    for (const auto& ve : danhSachVeThang) {
        if (ve.sapHetHan(thoiDiem, soNgayCanhBao) && nguoiDung.duocXemBienSo(ve.layBienSo())) {
            ketQua.push_back(ve);
        }
    }
    return ketQua;
}

std::vector<DangKyVeThang> BaiDoXe::layTatCaVeThang(const NguoiDung& nguoiDung) const {
    std::vector<DangKyVeThang> ketQua;
    for (const auto& ve : danhSachVeThang) {
        if (nguoiDung.duocXemBienSo(ve.layBienSo())) {
            ketQua.push_back(ve);
        }
    }
    return ketQua;
}
