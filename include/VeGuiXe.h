#pragma once

#include "KieuDuLieu.h"
#include <ostream>
#include <optional>
#include <string>

class VeGuiXe {
private:
    std::string maVe;
    std::string bienSo;
    LoaiPhuongTien loaiXe;
    std::string maViTri;
    MocThoiGian gioVao;
    std::optional<MocThoiGian> gioRa{std::nullopt};
    TienTe donGiaGio{0};
    TienTe phiGuiXe{0};
    bool dungVeThang{false};
    TrangThaiVe trangThai{TrangThaiVe::DANG_GUI};
public:
    VeGuiXe( const std::string& maVe, const std::string& bienSo, LoaiPhuongTien loaiXe, const std::string& maViTri, MocThoiGian gioVao, TienTe donGiaGio, bool dungVeThang = false);
    void dongVe(MocThoiGian thoiDiemRa, TienTe phiThanhToan);
    void huyVe();

    const std::string& layMaVe() const noexcept;
    const std::string& layBienSo() const noexcept;
    LoaiPhuongTien layLoaiXe() const noexcept;
    const std::string& layMaViTri() const noexcept;
    MocThoiGian layGioVao() const noexcept;
    const std::optional<MocThoiGian>& layGioRa() const noexcept;
    TienTe layDonGiaGio() const noexcept;
    TienTe layPhiGuiXe() const noexcept;
    bool coDungVeThang() const noexcept;
    TrangThaiVe layTrangThai() const noexcept;

    bool operator==(const VeGuiXe& khac) const noexcept;
    friend std::ostream& operator<<(std::ostream& os, 
                                    const VeGuiXe& ve);
};
