#include "PhuongTien.h"
#include "NgoaiLe.h"

#include <cctype>
#include <utility>

PhuongTien::PhuongTien(std::string bienSo, std::string tenChuXe)
    : bienSo(chuanHoaBienSo(bienSo)), tenChuXe(std::move(tenChuXe)) {
    if (this->bienSo.empty()) {
        throw LoiDuLieuKhongHopLe("Bien so phuong tien khong duoc de trong.");
    }
    if (this->tenChuXe.empty()) {
        throw LoiDuLieuKhongHopLe("Ten chu xe khong duoc de trong.");
    }
}

std::string PhuongTien::chuanHoaBienSo(const std::string& bienSo) {
    std::string ketQua;
    ketQua.reserve(bienSo.size());
    for (unsigned char ch : bienSo) {
        if (std::isalnum(ch)) {
            ketQua.push_back(static_cast<char>(std::toupper(ch)));
        }
    }
    return ketQua;
}

TienTe PhuongTien::layDonGiaThangTheoLoai(LoaiPhuongTien loai) {
    switch (loai) {
        case LoaiPhuongTien::MO_TO:  return 100'000;
        case LoaiPhuongTien::O_TO:   return 1'200'000;
        case LoaiPhuongTien::XE_TAI: return 2'000'000;
    }
    return 1'200'000;
}

const std::string& PhuongTien::layBienSo() const noexcept {
    return bienSo;
}

const std::string& PhuongTien::layTenChuXe() const noexcept {
    return tenChuXe;
}

OTo::OTo(std::string bienSo, std::string tenChuXe)
    : PhuongTien(std::move(bienSo), std::move(tenChuXe)) {}

LoaiPhuongTien OTo::layLoaiXe() const {
    return LoaiPhuongTien::O_TO;
}

TienTe OTo::layDonGiaGio() const {
    return 20'000;
}

TienTe OTo::layDonGiaThang() const {
    return layDonGiaThangTheoLoai(LoaiPhuongTien::O_TO);
}

XeTai::XeTai(std::string bienSo, std::string tenChuXe)
    : PhuongTien(std::move(bienSo), std::move(tenChuXe)) {}

LoaiPhuongTien XeTai::layLoaiXe() const {
    return LoaiPhuongTien::XE_TAI;
}

TienTe XeTai::layDonGiaGio() const {
    return 40'000;
}

TienTe XeTai::layDonGiaThang() const {
    return layDonGiaThangTheoLoai(LoaiPhuongTien::XE_TAI);
}

MoTo::MoTo(std::string bienSo, std::string tenChuXe)
    : PhuongTien(std::move(bienSo), std::move(tenChuXe)) {}

LoaiPhuongTien MoTo::layLoaiXe() const {
    return LoaiPhuongTien::MO_TO;
}

TienTe MoTo::layDonGiaGio() const {
    return 5'000;
}

TienTe MoTo::layDonGiaThang() const {
    return layDonGiaThangTheoLoai(LoaiPhuongTien::MO_TO);
}
