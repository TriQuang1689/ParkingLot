#pragma once

#include "PhuongTien.h"
#include <string>

class OTo : public PhuongTien
{
public:
    explicit OTo(const std::string& bienSo);

    LoaiPhuongTien layLoaiXe() const override;
    TienTe layDonGiaGio() const override;
    TienTe layDonGiaThang() const override;
    char layKyTuKhuVuc() const override;
};
