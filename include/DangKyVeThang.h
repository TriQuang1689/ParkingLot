#pragma once

#include "KieuDuLieu.h"
#include <string>

class LuuTruCSV;

class DangKyVeThang
{
    friend class LuuTruCSV;

private:
    std::string bienSo;
    std::string matKhau;
    std::string tenKhachHang;
    LoaiPhuongTien loaiXe;
    MocThoiGian ngayBatDau;
    int soThang{0};
    TienTe phiThang{0};

public:
    DangKyVeThang(std::string bienSo,
                  std::string matKhau,
                  std::string tenKhachHang,
                  LoaiPhuongTien loaiXe,
                  MocThoiGian ngayBatDau,
                  int soThang);

    bool xacThucDangNhap(const std::string& bienSoNhap, const std::string& matKhauNhap) const;
    bool conHieuLuc(MocThoiGian thoiDiem) const noexcept;
    TienTe giaHan(int soThangThem, MocThoiGian thoiDiemGiaHan);

    const std::string& layBienSo() const noexcept;
    const std::string& layTenKhachHang() const noexcept;
    LoaiPhuongTien layLoaiXe() const noexcept;
    MocThoiGian layNgayBatDau() const noexcept;
    int laySoThang() const noexcept;
    MocThoiGian layNgayHetHan() const noexcept;
    TienTe layPhiThang() const noexcept;
};
