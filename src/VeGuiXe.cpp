#include "VeGuiXe.h"
#include "NgoaiLe.h"
#include <algorithm>

namespace
{
    const char* tenLoaiPhuongTien(LoaiPhuongTien loai) noexcept
    {
        switch (loai)
        {
            case LoaiPhuongTien::O_TO:
                return "OTo";
            case LoaiPhuongTien::XE_TAI:
                return "XeTai";
            case LoaiPhuongTien::MO_TO:
                return "MoTo";
        }
        return "KhongXacDinh";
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
      dungVeThang{dungVeThang}
{
    if (laChuoiRong(this->maVe))
    {
        throw LoiDuLieuKhongHopLe("Ma ve khong duoc rong");
    }

    if (laChuoiRong(this->bienSo))
    {
        throw LoiDuLieuKhongHopLe("Bien so khong duoc rong");
    }

    if (laChuoiRong(this->maViTri))
    {
        throw LoiDuLieuKhongHopLe("Ma vi tri khong duoc rong");
    }

    if (this->donGiaGio < 0)
    {
        throw LoiDuLieuKhongHopLe("Don gia gio khong duoc am");
    }
}

TienTe VeGuiXe::tinhPhi(MocThoiGian thoiDiemRa) const noexcept
{
    constexpr long long GIAY_MOT_GIO = 3600;
    const long long tongGiay = (thoiDiemRa - gioVao).count();

    if (tongGiay <= 0)
    {
        return donGiaGio;
    }

    if (!dungVeThang)
    {
        const long long soGio = (tongGiay + GIAY_MOT_GIO - 1) / GIAY_MOT_GIO;
        return soGio * donGiaGio;
    }

    constexpr long long SO_GIO_TRAN_NGAY = 10;
    constexpr long long GIAY_MOT_NGAY = 86400;
    const long long soNgayNguyen = tongGiay / GIAY_MOT_NGAY;
    const long long duGiay = tongGiay % GIAY_MOT_NGAY;
    long long gioHieuDung = soNgayNguyen * SO_GIO_TRAN_NGAY;

    if (duGiay > 0)
    {
        const long long gioLe = (duGiay + GIAY_MOT_GIO - 1) / GIAY_MOT_GIO;
        gioHieuDung += std::min(SO_GIO_TRAN_NGAY, gioLe);
    }

    return gioHieuDung * donGiaGio;
}

void VeGuiXe::dongVe(MocThoiGian thoiDiemRa, TienTe phiThanhToan)
{
    if (!dangGui())
    {
        throw LoiVeKhongHopLe("Ve " + maVe + " da thanh toan truoc do");
    }

    if (phiThanhToan < 0)
    {
        throw LoiDuLieuKhongHopLe("Phi thanh toan khong duoc am");
    }

    gioRa = thoiDiemRa;
    phiGuiXe = phiThanhToan;
}

const std::string& VeGuiXe::layMaVe() const noexcept
{
    return maVe;
}

const std::string& VeGuiXe::layBienSo() const noexcept
{
    return bienSo;
}

LoaiPhuongTien VeGuiXe::layLoaiXe() const noexcept
{
    return loaiXe;
}

const std::string& VeGuiXe::layMaViTri() const noexcept
{
    return maViTri;
}

MocThoiGian VeGuiXe::layGioVao() const noexcept
{
    return gioVao;
}

const std::optional<MocThoiGian>& VeGuiXe::layGioRa() const noexcept
{
    return gioRa;
}

TienTe VeGuiXe::layDonGiaGio() const noexcept
{
    return donGiaGio;
}

TienTe VeGuiXe::layPhiGuiXe() const noexcept
{
    return phiGuiXe;
}

bool VeGuiXe::coDungVeThang() const noexcept
{
    return dungVeThang;
}

bool VeGuiXe::dangGui() const noexcept
{
    return !gioRa.has_value();
}

std::ostream& operator<<(std::ostream& os, const VeGuiXe& ve)
{
    std::string chuoiTrangThai = "DA_THANH_TOAN";
    if (ve.dangGui())
    {
        chuoiTrangThai = "DANG_GUI";
    }

    std::string chuoiVeThang = "Khong";
    if (ve.dungVeThang)
    {
        chuoiVeThang = "Co";
    }

    os << "Ve[" << ve.maVe << "]"
       << " | BienSo: " << ve.bienSo
       << " | Loai: " << tenLoaiPhuongTien(ve.loaiXe)
       << " | ViTri: " << ve.maViTri
       << " | TrangThai: " << chuoiTrangThai
       << " | VeThang: " << chuoiVeThang
       << " | Phi: " << ve.phiGuiXe << " VND";
    return os;
}
