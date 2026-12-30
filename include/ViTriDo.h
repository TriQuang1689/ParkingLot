#pragma once

#include "KieuDuLieu.h"
#include <string>

class PhuongTien;

class ViTriDo
{
private:
    std::string maViTri;
    LoaiPhuongTien loaiChoPhep;
    PhuongTien* xeHienTai{nullptr};

public:
    ViTriDo(std::string maViTri, LoaiPhuongTien loaiChoPhep);

    const std::string& layMaViTri() const noexcept;
    LoaiPhuongTien layLoaiChoPhep() const noexcept;
    bool conTrong() const noexcept;
    const PhuongTien* layXeHienTai() const noexcept;

    void ganXe(PhuongTien& xe);
    void giaiPhongXe() noexcept;
};
