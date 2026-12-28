#include "NguoiDung.h"
#include "NgoaiLe.h"
#include "PhuongTien.h"

#include <algorithm>
#include <utility>

//----------------------NGUOI DUNG---------------------------------------------------------------
NguoiDung::NguoiDung(std::string maNguoiDung, std::string hoTen)
    : maNguoiDung(std::move(maNguoiDung)), hoTen(std::move(hoTen)) {
    if (this->maNguoiDung.empty()) {
        throw LoiDuLieuKhongHopLe("Ma nguoi dung khong duoc de trong !");
    }
    if (this->hoTen.empty()) {
        throw LoiDuLieuKhongHopLe("Ho ten nguoi dung khong duoc de trong !");
    }
}

const std::string& NguoiDung::layMaNguoiDung() const noexcept {
    return maNguoiDung;
}

const std::string& NguoiDung::layHoTen() const noexcept {
    return hoTen;
}

//-------------------------KHACH HANG----------------------------------------------------------
KhachHang::KhachHang(std::string maNguoiDung,
                     std::string hoTen,
                     std::string soDienThoai,
                     std::vector<std::string> danhSachBienSoBanDau)
    : NguoiDung(std::move(maNguoiDung), std::move(hoTen)), soDienThoai(std::move(soDienThoai)) {
    if (this->soDienThoai.empty()) {
        throw LoiDuLieuKhongHopLe("So dien thoai khach hang khong duoc de trong !");
    }

    for (const auto& bs : danhSachBienSoBanDau) {
        themBienSo(bs);
    }
}

void KhachHang::themBienSo(const std::string& bienSo) {
    std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty()) {
        throw LoiDuLieuKhongHopLe("Bien so them vao khong hop le !");
    }
    auto it = std::find(danhSachBienSo.begin(), danhSachBienSo.end(), bienSoChuan);
    if (it == danhSachBienSo.end()) {
        danhSachBienSo.push_back(std::move(bienSoChuan));
    }
}

bool KhachHang::coQuyenQuanLy() const {
    return false;
}

bool KhachHang::duocXemBienSo(const std::string& bienSo) const {
    std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty()) {
        return false;
    }
    return std::find(danhSachBienSo.begin(), danhSachBienSo.end(), bienSoChuan)
        != danhSachBienSo.end();
}

const std::string& KhachHang::laySoDienThoai() const noexcept {
    return soDienThoai;
}

const std::vector<std::string>& KhachHang::layDanhSachBienSo() const noexcept {
    return danhSachBienSo;
}

//--------------------------------NHAN VIEN QUAN LY-----------------------------------------
NhanVienQuanLy::NhanVienQuanLy(std::string maNguoiDung,
                               std::string hoTen,
                               std::string caLamViec)
    : NguoiDung(std::move(maNguoiDung), std::move(hoTen)), caLamViec(std::move(caLamViec)) {
    if (this->caLamViec.empty()) {
        throw LoiDuLieuKhongHopLe("Ca lam viec cua nhan vien khong duoc de trong !");
    }
}

bool NhanVienQuanLy::coQuyenQuanLy() const {
    return true;
}

bool NhanVienQuanLy::duocXemBienSo(const std::string&) const {
    return true;
}

const std::string& NhanVienQuanLy::layCaLamViec() const noexcept {
    return caLamViec;
}
