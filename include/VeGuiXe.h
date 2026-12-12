#pragma once

#include "KieuDuLieu.h"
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
    VeGuiXe(const std::string& maVe,
            const std::string& bienSo,
            LoaiPhuongTien loaiXe,
            const std::string& maViTri,
            MocThoiGian gioVao,
            TienTe donGiaGio,
            bool dungVeThang = false);

    void dongVe(MocThoiGian thoiDiemRa, TienTe phiThanhToan);
    void huyVe();

    [[nodiscard]] const std::string& layMaVe() const noexcept;
    [[nodiscard]] const std::string& layBienSo() const noexcept;
    [[nodiscard]] LoaiPhuongTien layLoaiXe() const noexcept;
    [[nodiscard]] const std::string& layMaViTri() const noexcept;
    [[nodiscard]] MocThoiGian layGioVao() const noexcept;
    [[nodiscard]] const std::optional<MocThoiGian>& layGioRa() const noexcept;
    [[nodiscard]] TienTe layDonGiaGio() const noexcept;
    [[nodiscard]] TienTe layPhiGuiXe() const noexcept;
    [[nodiscard]] bool coDungVeThang() const noexcept;
    [[nodiscard]] TrangThaiVe layTrangThai() const noexcept;
};