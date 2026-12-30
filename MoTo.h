#pragma once

#include "PhuongTien.h"
#include <string>

class MoTo : public PhuongTien
{
public:
    explicit MoTo(const std::string& bienSo);

    LoaiPhuongTien layLoaiXe() const override;
    TienTe layDonGiaGio() const override;
    TienTe layDonGiaThang() const override;
    char layKyTuKhuVuc() const override;
};
