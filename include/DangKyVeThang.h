#pragma once

#include "KieuDuLieu.h"
#include <string>

class DangKyVeThang {
private:
    std::string maDangKy;
    std::string bienSo;
    std::string maKhachHang;
    LoaiPhuongTien loaiXe;
    MocThoiGian ngayBatDau;
    MocThoiGian ngayHetHan;
    TienTe phiThang;

public:
    DangKyVeThang(std::string maDangKy,
                  std::string bienSo,
                  std::string maKhachHang,
                  LoaiPhuongTien loaiXe,
                  MocThoiGian ngayBatDau,
                  MocThoiGian ngayHetHan,
                  TienTe phiThang);

    bool conHieuLuc(MocThoiGian thoiDiem) const;
    bool sapHetHan(MocThoiGian thoiDiem, int soNgayCanhBao = 3) const;
    void giaHan(int soThang, TienTe phiThem);

    // Getters phục vụ truy xuất, hiển thị và lưu CSV
    const std::string& layMaDangKy() const noexcept;
    const std::string& layBienSo() const noexcept;
    const std::string& layMaKhachHang() const noexcept;
    LoaiPhuongTien layLoaiXe() const noexcept;
    MocThoiGian layNgayBatDau() const noexcept;
    MocThoiGian layNgayHetHan() const noexcept;
    TienTe layPhiThang() const noexcept;
};
