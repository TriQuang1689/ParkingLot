#include "ViTriDo.h"
#include "NgoaiLe.h"
#include "PhuongTien.h"
#include <cctype>
#include <memory>
#include <utility>

namespace
{
    bool laMaViTriHopLe(const std::string& maViTri, LoaiPhuongTien loai)
    {
        if (maViTri.size() < 2)
        {
            return false;
        }

        const std::unique_ptr<PhuongTien> xeMau = PhuongTien::taoPhuongTien(loai, "X");
        const char kyTuDung = xeMau->layKyTuKhuVuc();
        if (maViTri[0] != kyTuDung)
        {
            return false;
        }

        bool coChuSoKhacKhong = false;
        for (std::size_t i = 1; i < maViTri.size(); ++i)
        {
            const unsigned char kyTu = static_cast<unsigned char>(maViTri[i]);
            if (std::isdigit(kyTu) == 0)
            {
                return false;
            }
            if (maViTri[i] != '0')
            {
                coChuSoKhacKhong = true;
            }
        }

        return coChuSoKhacKhong;
    }
}

ViTriDo::ViTriDo(std::string maViTri, LoaiPhuongTien loaiChoPhep)
    : maViTri{std::move(maViTri)}, loaiChoPhep{loaiChoPhep}
{
    if (laChuoiRong(this->maViTri))
    {
        throw LoiDuLieuKhongHopLe("Ma vi tri khong duoc rong");
    }

    if (!laMaViTriHopLe(this->maViTri, this->loaiChoPhep))
    {
        throw LoiDuLieuKhongHopLe("Ma vi tri khong dung quy cach O/M/T kem so thu tu: " + this->maViTri);
    }
}

const std::string& ViTriDo::layMaViTri() const noexcept
{
    return maViTri;
}

LoaiPhuongTien ViTriDo::layLoaiChoPhep() const noexcept
{
    return loaiChoPhep;
}

bool ViTriDo::conTrong() const noexcept
{
    return xeHienTai == nullptr;
}

const PhuongTien* ViTriDo::layXeHienTai() const noexcept
{
    return xeHienTai;
}

void ViTriDo::ganXe(PhuongTien& xe)
{
    if (!conTrong())
    {
        throw LoiHetCho("Vi tri " + maViTri + " da co xe do");
    }

    if (xe.layLoaiXe() != loaiChoPhep)
    {
        throw LoiDuLieuKhongHopLe("Loai xe khong phu hop voi vi tri " + maViTri);
    }

    xeHienTai = &xe;
}

void ViTriDo::giaiPhongXe() noexcept
{
    xeHienTai = nullptr;
}
