#include "MoTo.h"

MoTo::MoTo(const std::string& bienSo)
    : PhuongTien{bienSo}
{
}

LoaiPhuongTien MoTo::layLoaiXe() const
{
    return LoaiPhuongTien::MO_TO;
}

TienTe MoTo::layDonGiaGio() const
{
    return 5000;
}

TienTe MoTo::layDonGiaThang() const
{
    return 100000;
}

char MoTo::layKyTuKhuVuc() const
{
    return 'M';
}
