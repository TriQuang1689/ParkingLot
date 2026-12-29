#include "BaiDoXe.h"
#include "NgoaiLe.h"
#include "NguoiDung.h"
#include <algorithm>
#include <utility>

void BaiDoXe::datChienLuocTinhPhiGio(std::unique_ptr<IChienLuocTinhPhi> chienLuocMoi)
{
    if (chienLuocMoi == nullptr)
    {
        throw LoiDuLieuKhongHopLe("Chien luoc khong duoc de trong!!");
    }

    chienLuocTinhPhiGio = std::move(chienLuocMoi);
}

TienTe BaiDoXe::traXeMatVe(const NguoiDung &nguoiThaoTac, const std::string &bienSo, MocThoiGian gioRa)
{
    if (!nguoiThaoTac.coQuyenQuanLy())
    {
        throw LoiKhongDuQuyen("Ban khong co quyen truy cap!!");
    }

    const std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);

    if (bienSoChuan == nullptr)
    {
        throw LoiDuLieuKhongHopLe("Bien so khong duoc rong!!");
    }
    VeGuiXe *veCanDong = nullptr;
    for (auto &x : danhSachVe)
    {
        if (x.layBienSo() == bienSoChuan && x.layTrangThai() == TrangThaiVe::DANG_GUI)
        {
            veCanDong = &x;
            break;
        }
    }
    if (veCanDong == nullptr)
    {
        throw LoiVeKhongHopLe("Khong tim thay ve dang gui!!");
    }
    constexpr TienTe PHI_PHAT_MAT_VE = 50000;
    TienTe phiGui = 0;
    if (!veCanDong->coDungVeThang())
    {
        if (chienLuocTinhPhiGio == nullptr)
        {
            throw LoiDuLieuKhongHopLe("Chua thiet lap chien luoc tinh phi!!");
        }
        phiGui = chienLuocTinhPhiGio->tinhPhi(*veCanDong, gioRa);
    }
    TienTe tongPhi = phiGui + PHI_PHAT_MAT_VE;
    veCanDong->dongVe(gioRa, tongPhi);
    for(auto& vitri: danhSachViTri){
        if(vitri.layMaViTri() == veCanDong->layMaViTri()){
            vitri.giaiPhongXe();
            break;
        }
    }


    xeDangGui.erase(bienSoChuan);
    luuDuLieuCSV();
    return veCanDong->layPhiGuiXe();
}