#pragma once

#include "KieuDuLieu.h"
#include <string>

class PhuongTien {
private:
    std::string bienSo;
    std::string tenChuXe;

public:
    PhuongTien(std::string bienSo, std::string tenChuXe);
    virtual ~PhuongTien() = default;

    virtual LoaiPhuongTien layLoaiXe() const = 0;
    virtual TienTe layDonGiaGio() const = 0;
    virtual TienTe layDonGiaThang() const = 0;

    static std::string chuanHoaBienSo(const std::string& bienSo);
    static TienTe layDonGiaThangTheoLoai(LoaiPhuongTien loai);

    const std::string& layBienSo() const noexcept;
    const std::string& layTenChuXe() const noexcept;
};

class OTo : public PhuongTien {
public:
    OTo(std::string bienSo, std::string tenChuXe);
    LoaiPhuongTien layLoaiXe() const override;
    TienTe layDonGiaGio() const override;
    TienTe layDonGiaThang() const override;
};

class XeTai : public PhuongTien {
public:
    XeTai(std::string bienSo, std::string tenChuXe);
    LoaiPhuongTien layLoaiXe() const override;
    TienTe layDonGiaGio() const override;
    TienTe layDonGiaThang() const override;
};

class MoTo : public PhuongTien {
public:
    MoTo(std::string bienSo, std::string tenChuXe);
    LoaiPhuongTien layLoaiXe() const override;
    TienTe layDonGiaGio() const override;
    TienTe layDonGiaThang() const override;
};
