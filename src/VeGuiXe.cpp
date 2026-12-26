#include "VeGuiXe.h"
#include "NgoaiLe.h"
#include <algorithm>
#include <cctype>

namespace {
    bool laChuoiRong(const std::string& chuoi) {
        return std::all_of(chuoi.begin(), chuoi.end(), [](unsigned char kyTu) {
            return std::isspace(kyTu) != 0;
        });
    }

    const char* tenLoaiPhuongTien(LoaiPhuongTien loai) noexcept {
        switch (loai) {
            case LoaiPhuongTien::O_TO:
                return "OTo";
            case LoaiPhuongTien::XE_TAI:
                return "XeTai";
            case LoaiPhuongTien::MO_TO:
                return "MoTo";
        }
        return "KhongXacDinh";
    }

    const char* tenTrangThaiVe(TrangThaiVe trangThai) noexcept {
        switch (trangThai) {
            case TrangThaiVe::DANG_GUI:
                return "DANG_GUI";
            case TrangThaiVe::DA_THANH_TOAN:
                return "DA_THANH_TOAN";
            case TrangThaiVe::DA_HUY:
                return "DA_HUY";
        }
        return "KHONG_XAC_DINH";
    }
}

VeGuiXe::VeGuiXe(const std::string& maVe,
                 const std::string& bienSo,
                 LoaiPhuongTien loaiXe,
                 const std::string& maViTri,
                 MocThoiGian gioVao,
                 TienTe donGiaGio,
                 bool dungVeThang)
    : maVe{maVe},
      bienSo{bienSo},
      loaiXe{loaiXe},
      maViTri{maViTri},
      gioVao{gioVao},
      gioRa{std::nullopt},
      donGiaGio{donGiaGio},
      phiGuiXe{0},
      dungVeThang{dungVeThang},
      trangThai{TrangThaiVe::DANG_GUI} {
    if (laChuoiRong(this->maVe)) {
        throw LoiDuLieuKhongHopLe("Ma ve khong duoc rong");
    }

    if (laChuoiRong(this->bienSo)) {
        throw LoiDuLieuKhongHopLe("Bien so khong duoc rong");
    }

    if (laChuoiRong(this->maViTri)) {
        throw LoiDuLieuKhongHopLe("Ma vi tri khong duoc rong");
    }

    if (this->donGiaGio < 0) {
        throw LoiDuLieuKhongHopLe("Don gia gio khong duoc am");
    }
}

void VeGuiXe::dongVe(MocThoiGian thoiDiemRa, TienTe phiThanhToan) {
    if (trangThai != TrangThaiVe::DANG_GUI) {
        throw LoiVeKhongHopLe("Ve " + maVe + " khong o trang thai dang gui");
    }

    if (phiThanhToan < 0) {
        throw LoiDuLieuKhongHopLe("Phi thanh toan khong duoc am");
    }

    gioRa = thoiDiemRa;
    phiGuiXe = dungVeThang ? 0 : phiThanhToan;
    trangThai = TrangThaiVe::DA_THANH_TOAN;
}

void VeGuiXe::huyVe() {
    if (trangThai != TrangThaiVe::DANG_GUI) {
        throw LoiVeKhongHopLe("Chi duoc huy ve o trang thai dang gui");
    }

    gioRa = std::nullopt;
    phiGuiXe = 0;
    trangThai = TrangThaiVe::DA_HUY;
}

const std::string& VeGuiXe::layMaVe() const noexcept { return maVe; }
const std::string& VeGuiXe::layBienSo() const noexcept { return bienSo; }
LoaiPhuongTien VeGuiXe::layLoaiXe() const noexcept { return loaiXe; }
const std::string& VeGuiXe::layMaViTri() const noexcept { return maViTri; }
MocThoiGian VeGuiXe::layGioVao() const noexcept { return gioVao; }
const std::optional<MocThoiGian>& VeGuiXe::layGioRa() const noexcept { return gioRa; }
TienTe VeGuiXe::layDonGiaGio() const noexcept { return donGiaGio; }
TienTe VeGuiXe::layPhiGuiXe() const noexcept { return phiGuiXe; }
bool VeGuiXe::coDungVeThang() const noexcept { return dungVeThang; }
TrangThaiVe VeGuiXe::layTrangThai() const noexcept { return trangThai; }

bool VeGuiXe::operator==(const VeGuiXe& khac) const noexcept {
    return maVe == khac.maVe;
}

std::ostream& operator<<(std::ostream& os, const VeGuiXe& ve) {
    os << "Ve[" << ve.maVe << "]"
       << " | BienSo: " << ve.bienSo
       << " | Loai: " << tenLoaiPhuongTien(ve.loaiXe)
       << " | ViTri: " << ve.maViTri
       << " | TrangThai: " << tenTrangThaiVe(ve.trangThai)
       << " | VeThang: " << (ve.dungVeThang ? "Co" : "Khong")
       << " | Phi: " << ve.phiGuiXe << " VND";
    return os;
}
