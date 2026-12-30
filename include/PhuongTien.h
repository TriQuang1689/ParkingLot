#pragma once

#include "KieuDuLieu.h"
#include <memory>
#include <string>

class PhuongTien
{
private:
    std::string bienSo;

public:
    explicit PhuongTien(const std::string& bienSo);
    virtual ~PhuongTien() = default;

    const std::string& layBienSo() const noexcept;
    virtual LoaiPhuongTien layLoaiXe() const = 0;
    virtual TienTe layDonGiaGio() const = 0;
    virtual TienTe layDonGiaThang() const = 0;
    virtual char layKyTuKhuVuc() const = 0;

    static std::string chuanHoaBienSo(const std::string& bienSo);
    static std::unique_ptr<PhuongTien> taoPhuongTien(LoaiPhuongTien loai,
                                                     const std::string& bienSo);
};
