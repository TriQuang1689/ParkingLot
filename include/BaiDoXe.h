#pragma once

#include "DangKyVeThang.h"
#include "IChienLuocTinhPhi.h"
#include "KieuDuLieu.h"
#include "PhuongTien.h"
#include "VeGuiXe.h"
#include "ViTriDo.h"
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

class KhachHang;
class NguoiDung;

class BaiDoXe {
private:
    std::vector<ViTriDo> danhSachViTri;
    std::unordered_map<std::string, std::unique_ptr<PhuongTien>> xeDangGui;
    std::vector<VeGuiXe> danhSachVe;
    std::vector<DangKyVeThang> danhSachVeThang;
    std::unique_ptr<IChienLuocTinhPhi> chienLuocTinhPhiGio;
    std::string duongDanDuLieu;

    std::string taoMaVeThangMoi() const;
    DangKyVeThang* timVeThangTheoMaHoacBienSo(const std::string& maHoacBienSo);
    const DangKyVeThang* timVeThangTheoMaHoacBienSo(const std::string& maHoacBienSo) const;

public:
    BaiDoXe(std::unique_ptr<IChienLuocTinhPhi> chienLuoc, std::string duongDanDuLieu);
    BaiDoXe(const BaiDoXe&) = delete;
    BaiDoXe& operator=(const BaiDoXe&) = delete;
    BaiDoXe(BaiDoXe&&) noexcept = default;
    BaiDoXe& operator=(BaiDoXe&&) noexcept = default;
    ~BaiDoXe() = default;

    void datChienLuocTinhPhiGio(std::unique_ptr<IChienLuocTinhPhi> chienLuocMoi);
    void themViTri(const std::string& maViTri, LoaiPhuongTien loaiChoPhep);
    std::string tiepNhanXe(const NguoiDung& nguoiThaoTac,
                           std::unique_ptr<PhuongTien> xe,
                           MocThoiGian gioVao = layThoiGianHienTai());
    TienTe traXe(const NguoiDung& nguoiThaoTac,
                 const std::string& maVe,
                 MocThoiGian gioRa = layThoiGianHienTai());
    TienTe traXeMatVe(const NguoiDung& nguoiThaoTac,
                      const std::string& bienSo,
                      MocThoiGian gioRa = layThoiGianHienTai());
    void huyVe(const NguoiDung& nguoiThaoTac, const std::string& maVe);

    std::string dangKyVeThang(const NguoiDung& nguoiThaoTac,
                              KhachHang& khachHang,
                              const PhuongTien& xe,
                              int soThang,
                              MocThoiGian ngayBatDau = layThoiGianHienTai());
    TienTe giaHanVeThang(const NguoiDung& nguoiThaoTac,
                         const std::string& maDangKy,
                         int soThang);
    [[nodiscard]] bool kiemTraVeThangConHan(const std::string& bienSo,
                                            MocThoiGian thoiDiem = layThoiGianHienTai()) const;
    [[nodiscard]] std::optional<DangKyVeThang> xemThongTinVeThang(const NguoiDung& nguoiThaoTac,
                                                                  const std::string& bienSo) const;
    [[nodiscard]] std::vector<DangKyVeThang> layDanhSachVeSapHetHan(const NguoiDung& nguoiThaoTac,
                                                                    MocThoiGian thoiDiem = layThoiGianHienTai(),
                                                                    int soNgayCanhBao = 3) const;
    [[nodiscard]] std::vector<DangKyVeThang> layTatCaVeThang(const NguoiDung& nguoiThaoTac) const;

    [[nodiscard]] std::vector<VeGuiXe> xemLichSuXe(const NguoiDung& nguoiThaoTac,
                                                   const std::string& bienSo) const;
    [[nodiscard]] TienTe thongKeDoanhThu(const NguoiDung& nguoiThaoTac,
                                         KyThongKe kyThongKe,
                                         MocThoiGian mocThamChieu = layThoiGianHienTai()) const;
    void luuDuLieuCSV() const;
    void docDuLieuCSV();
};
