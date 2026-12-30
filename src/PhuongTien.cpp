#include "PhuongTien.h"
#include "MoTo.h"
#include "NgoaiLe.h"
#include "OTo.h"
#include "XeTai.h"
#include <cctype>

PhuongTien::PhuongTien(const std::string& bienSo)
    : bienSo{chuanHoaBienSo(bienSo)}
{
    if (this->bienSo.empty())
    {
        throw LoiDuLieuKhongHopLe("Bien so phuong tien khong duoc rong");
    }
}

const std::string& PhuongTien::layBienSo() const noexcept
{
    return bienSo;
}

std::string PhuongTien::chuanHoaBienSo(const std::string& bienSo)
{
    std::string ketQua;
    ketQua.reserve(bienSo.size());

    for (std::size_t i = 0; i < bienSo.size(); ++i)
    {
        unsigned char kyTu = static_cast<unsigned char>(bienSo[i]);
        if (std::isalnum(kyTu) != 0)
        {
            char kyTuHoa = static_cast<char>(std::toupper(kyTu));
            ketQua.push_back(kyTuHoa);
        }
    }

    return ketQua;
}

std::unique_ptr<PhuongTien> PhuongTien::taoPhuongTien(LoaiPhuongTien loai,
                                                      const std::string& bienSo)
{
    switch (loai)
    {
        case LoaiPhuongTien::O_TO:
            return std::make_unique<OTo>(bienSo);
        case LoaiPhuongTien::XE_TAI:
            return std::make_unique<XeTai>(bienSo);
        case LoaiPhuongTien::MO_TO:
            return std::make_unique<MoTo>(bienSo);
    }

    throw LoiDuLieuKhongHopLe("Loai phuong tien khong hop le");
}
