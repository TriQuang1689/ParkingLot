#pragma once

#include "DangKyVeThang.h"
#include "KieuDuLieu.h"
#include "PhuongTien.h"
#include "VeGuiXe.h"
#include "ViTriDo.h"
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class LuuTruCSV;

class BaiDoXe
{
    friend class LuuTruCSV;

private:
    std::unordered_map<std::string, std::unique_ptr<PhuongTien>> xeDangGui;
    std::vector<ViTriDo> danhSachViTri;
    std::vector<VeGuiXe> danhSachVe;
    std::vector<DangKyVeThang> danhSachVeThang;

public:
    BaiDoXe() = default;
    BaiDoXe(const BaiDoXe&) = delete;
    BaiDoXe& operator=(const BaiDoXe&) = delete;
    BaiDoXe(BaiDoXe&&) noexcept = default;
    BaiDoXe& operator=(BaiDoXe&&) noexcept = default;
    ~BaiDoXe() = default;

    void themViTri(const std::string& maViTri, LoaiPhuongTien loaiChoPhep);
    const std::vector<ViTriDo>& layDanhSachViTri() const noexcept;

    std::string tiepNhanXe(std::unique_ptr<PhuongTien> xe,
                           MocThoiGian gioVao = layThoiGianHienTai());
    TienTe traXe(const std::string& maVe,
                 MocThoiGian gioRa = layThoiGianHienTai());
    TienTe traXeMatVe(const std::string& bienSo,
                      MocThoiGian gioRa = layThoiGianHienTai());

    TienTe dangKyVeThang(const std::string& bienSo,
                         const std::string& matKhau,
                         const std::string& tenKhachHang,
                         LoaiPhuongTien loaiXe,
                         int soThang,
                         MocThoiGian ngayBatDau = layThoiGianHienTai());
    DangKyVeThang dangNhapVeThang(const std::string& bienSo,
                                  const std::string& matKhau) const;
    TienTe giaHanVeThang(const std::string& bienSo,
                         int soThang,
                         MocThoiGian thoiDiemGiaHan = layThoiGianHienTai());
    std::optional<DangKyVeThang> xemThongTinVeThang(const std::string& bienSo) const;

    std::vector<VeGuiXe> xemLichSuXe(const std::string& bienSo) const;
    std::vector<ViTriDo> locViTriTheoLoai(LoaiPhuongTien loaiXe) const;
    std::vector<VeGuiXe> locVeTheoLoai(LoaiPhuongTien loaiXe) const;
    TienTe thongKeDoanhThu(KyThongKe kyThongKe,
                           MocThoiGian mocThamChieu = layThoiGianHienTai()) const;
};
