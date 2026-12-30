#pragma once

#include "KieuDuLieu.h"
#include <optional>
#include <ostream>
#include <string>

class VeGuiXe
{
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

public:
    VeGuiXe(const std::string& maVe,
            const std::string& bienSo,
            LoaiPhuongTien loaiXe,
            const std::string& maViTri,
            MocThoiGian gioVao,
            TienTe donGiaGio,
            bool dungVeThang = false);

    TienTe tinhPhi(MocThoiGian thoiDiemRa) const noexcept;
    void dongVe(MocThoiGian thoiDiemRa, TienTe phiThanhToan);

    const std::string& layMaVe() const noexcept;
    const std::string& layBienSo() const noexcept;
    LoaiPhuongTien layLoaiXe() const noexcept;
    const std::string& layMaViTri() const noexcept;
    MocThoiGian layGioVao() const noexcept;
    const std::optional<MocThoiGian>& layGioRa() const noexcept;
    TienTe layDonGiaGio() const noexcept;
    TienTe layPhiGuiXe() const noexcept;
    bool coDungVeThang() const noexcept;
    bool dangGui() const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const VeGuiXe& ve);
};
