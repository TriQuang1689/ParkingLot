#include "BaiDoXe.h"
#include "LuuTruCSV.h"
#include "NgoaiLe.h"

TienTe BaiDoXe::dangKyVeThang(const std::string& bienSo,
                              const std::string& matKhau,
                              const std::string& tenKhachHang,
                              LoaiPhuongTien loaiXe,
                              int soThang,
                              MocThoiGian ngayBatDau)
{
    const std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty())
    {
        throw LoiDuLieuKhongHopLe("Bien so phuong tien khong hop le");
    }

    if (soThang <= 0)
    {
        throw LoiDuLieuKhongHopLe("So thang dang ky phai lon hon 0");
    }

    for (std::size_t i = 0; i < danhSachVeThang.size(); ++i)
    {
        if (danhSachVeThang[i].layBienSo() == bienSoChuan)
        {
            throw LoiVeKhongHopLe("Bien so " + bienSoChuan + " da co ve thang, vui long su dung gia han");
        }
    }

    DangKyVeThang veMoi{bienSoChuan, matKhau, tenKhachHang, loaiXe, ngayBatDau, soThang};
    const TienTe phiPhaiThu = veMoi.layPhiThang();
    danhSachVeThang.push_back(veMoi);

    LuuTruCSV::luuDuLieu(*this);
    return phiPhaiThu;
}

DangKyVeThang BaiDoXe::dangNhapVeThang(const std::string& bienSo,
                                       const std::string& matKhau) const
{
    if (laChuoiRong(bienSo) || laChuoiRong(matKhau))
    {
        throw LoiDuLieuKhongHopLe("Bien so va mat khau khong duoc rong");
    }

    for (std::size_t i = 0; i < danhSachVeThang.size(); ++i)
    {
        if (danhSachVeThang[i].xacThucDangNhap(bienSo, matKhau))
        {
            return danhSachVeThang[i];
        }
    }

    throw LoiDuLieuKhongHopLe("Sai bien so hoac mat khau ve thang");
}

TienTe BaiDoXe::giaHanVeThang(const std::string& bienSo,
                              int soThang,
                              MocThoiGian thoiDiemGiaHan)
{
    const std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty())
    {
        throw LoiDuLieuKhongHopLe("Bien so phuong tien khong duoc rong");
    }

    if (soThang <= 0)
    {
        throw LoiDuLieuKhongHopLe("So thang gia han phai lon hon 0");
    }

    int viTriTimThay = -1;
    for (std::size_t i = 0; i < danhSachVeThang.size(); ++i)
    {
        if (danhSachVeThang[i].layBienSo() == bienSoChuan)
        {
            viTriTimThay = static_cast<int>(i);
            break;
        }
    }

    if (viTriTimThay == -1)
    {
        throw LoiVeKhongHopLe("Khong tim thay ve thang cho bien so: " + bienSoChuan);
    }

    const TienTe phiThem = danhSachVeThang[static_cast<std::size_t>(viTriTimThay)].giaHan(
        soThang, thoiDiemGiaHan);

    LuuTruCSV::luuDuLieu(*this);
    return phiThem;
}

std::optional<DangKyVeThang> BaiDoXe::xemThongTinVeThang(const std::string& bienSo) const
{
    const std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty())
    {
        return std::nullopt;
    }

    for (std::size_t i = 0; i < danhSachVeThang.size(); ++i)
    {
        if (danhSachVeThang[i].layBienSo() == bienSoChuan)
        {
            return danhSachVeThang[i];
        }
    }

    return std::nullopt;
}
