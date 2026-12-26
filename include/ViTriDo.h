#pragma once 

#include <string>
#include "KieuDuLieu.h"

class PhuongTien;

class ViTriDo {
private:
    std::string maViTri;
    LoaiPhuongTien loaiChoPhep;
    PhuongTien* xeHienTai = nullptr;
public:
    ViTriDo(std::string maViTri, LoaiPhuongTien loaiChoPhep);

    const std::string& layMaViTri() const noexcept { return maViTri; }
    LoaiPhuongTien layLoaiChoPhep() const noexcept { return loaiChoPhep; }
    bool conTrong() const noexcept { return xeHienTai == nullptr; }
    const PhuongTien* layXeHienTai() const noexcept { return xeHienTai; }

    void ganXe(PhuongTien& xe);
    void giaiPhongXe() noexcept;
};
