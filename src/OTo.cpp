#include "OTo.h"

OTo::OTo(const std::string& bienSo)
    : PhuongTien{bienSo}
{
}

LoaiPhuongTien OTo::layLoaiXe() const
{
    return LoaiPhuongTien::O_TO;
}

TienTe OTo::layDonGiaGio() const
{
    return 20000;
}

TienTe OTo::layDonGiaThang() const
{
    return 1200000;
}

char OTo::layKyTuKhuVuc() const
{
    return 'O';
}
