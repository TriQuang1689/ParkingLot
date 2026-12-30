#include "XeTai.h"

XeTai::XeTai(const std::string& bienSo)
    : PhuongTien{bienSo}
{
}

LoaiPhuongTien XeTai::layLoaiXe() const
{
    return LoaiPhuongTien::XE_TAI;
}

TienTe XeTai::layDonGiaGio() const
{
    return 40000;
}

TienTe XeTai::layDonGiaThang() const
{
    return 2000000;
}

char XeTai::layKyTuKhuVuc() const
{
    return 'T';
}
