#pragma once

#include "PhuongTien.h"
#include <string>

class XeTai : public PhuongTien
{
public:
    explicit XeTai(const std::string& bienSo);

    LoaiPhuongTien layLoaiXe() const override;
    TienTe layDonGiaGio() const override;
    TienTe layDonGiaThang() const override;
    char layKyTuKhuVuc() const override;
};
