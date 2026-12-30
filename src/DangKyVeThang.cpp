#include "DangKyVeThang.h"
#include "NgoaiLe.h"
#include "PhuongTien.h"
#include <cctype>
#include <chrono>
#include <memory>

namespace
{
    std::string catKhoangTrang(const std::string& chuoi)
    {
        std::size_t dau = 0;
        while (dau < chuoi.size() && std::isspace(static_cast<unsigned char>(chuoi[dau])) != 0)
        {
            ++dau;
        }

        std::size_t cuoi = chuoi.size();
        while (cuoi > dau && std::isspace(static_cast<unsigned char>(chuoi[cuoi - 1])) != 0)
        {
            --cuoi;
        }

        std::string ketQua = chuoi.substr(dau, cuoi - dau);
        return ketQua;
    }

    TienTe layDonGiaThangDaHinh(LoaiPhuongTien loaiXe, const std::string& bienSo)
    {
        std::unique_ptr<PhuongTien> xeMau = PhuongTien::taoPhuongTien(loaiXe, bienSo);
        TienTe donGia = xeMau->layDonGiaThang();
        return donGia;
    }
}

DangKyVeThang::DangKyVeThang(std::string bienSo,
                             std::string matKhau,
                             std::string tenKhachHang,
                             LoaiPhuongTien loaiXe,
                             MocThoiGian ngayBatDau,
                             int soThang)
    : bienSo{PhuongTien::chuanHoaBienSo(bienSo)},
      matKhau{catKhoangTrang(matKhau)},
      tenKhachHang{catKhoangTrang(tenKhachHang)},
      loaiXe{loaiXe},
      ngayBatDau{ngayBatDau},
      soThang{soThang},
      phiThang{0}
{
    if (this->bienSo.empty())
    {
        throw LoiDuLieuKhongHopLe("Bien so dang ky ve thang khong duoc rong");
    }

    if (this->matKhau.empty())
    {
        throw LoiDuLieuKhongHopLe("Mat khau ve thang khong duoc rong");
    }

    if (this->matKhau.find(',') != std::string::npos)
    {
        throw LoiDuLieuKhongHopLe("Mat khau ve thang khong duoc chua dau phay");
    }

    if (this->tenKhachHang.empty())
    {
        throw LoiDuLieuKhongHopLe("Ten khach hang khong duoc rong");
    }

    if (this->tenKhachHang.find(',') != std::string::npos)
    {
        throw LoiDuLieuKhongHopLe("Ten khach hang khong duoc chua dau phay");
    }

    if (this->soThang <= 0)
    {
        throw LoiDuLieuKhongHopLe("So thang dang ky phai lon hon 0");
    }

    const TienTe donGiaThang = layDonGiaThangDaHinh(this->loaiXe, this->bienSo);
    this->phiThang = static_cast<TienTe>(this->soThang) * donGiaThang;
}

bool DangKyVeThang::xacThucDangNhap(const std::string& bienSoNhap,
                                    const std::string& matKhauNhap) const
{
    const std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSoNhap);
    const std::string matKhauChuan = catKhoangTrang(matKhauNhap);

    if (bienSoChuan.empty() || matKhauChuan.empty())
    {
        return false;
    }

    if (bienSoChuan == bienSo && matKhauChuan == matKhau)
    {
        return true;
    }

    return false;
}

bool DangKyVeThang::conHieuLuc(MocThoiGian thoiDiem) const noexcept
{
    const MocThoiGian ngayHetHan = layNgayHetHan();
    if (thoiDiem >= ngayBatDau && thoiDiem <= ngayHetHan)
    {
        return true;
    }

    return false;
}

TienTe DangKyVeThang::giaHan(int soThangThem, MocThoiGian thoiDiemGiaHan)
{
    if (soThangThem <= 0)
    {
        throw LoiDuLieuKhongHopLe("So thang gia han phai lon hon 0");
    }

    const TienTe donGiaThang = layDonGiaThangDaHinh(loaiXe, bienSo);
    const TienTe phiThem = static_cast<TienTe>(soThangThem) * donGiaThang;

    if (conHieuLuc(thoiDiemGiaHan))
    {
        soThang = soThang + soThangThem;
        phiThang = static_cast<TienTe>(soThang) * donGiaThang;
    }
    else
    {
        ngayBatDau = thoiDiemGiaHan;
        soThang = soThangThem;
        phiThang = phiThem;
    }

    return phiThem;
}

const std::string& DangKyVeThang::layBienSo() const noexcept
{
    return bienSo;
}

const std::string& DangKyVeThang::layTenKhachHang() const noexcept
{
    return tenKhachHang;
}

LoaiPhuongTien DangKyVeThang::layLoaiXe() const noexcept
{
    return loaiXe;
}

MocThoiGian DangKyVeThang::layNgayBatDau() const noexcept
{
    return ngayBatDau;
}

int DangKyVeThang::laySoThang() const noexcept
{
    return soThang;
}

MocThoiGian DangKyVeThang::layNgayHetHan() const noexcept
{
    const MocThoiGian ngayHetHan = ngayBatDau + std::chrono::days{30LL * soThang};
    return ngayHetHan;
}

TienTe DangKyVeThang::layPhiThang() const noexcept
{
    return phiThang;
}
