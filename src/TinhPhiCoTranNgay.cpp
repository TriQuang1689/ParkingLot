#include "TinhPhiCoTranNgay.h"
#include "VeGuiXe.h"
#include <algorithm>
#include <chrono>
#include <stdexcept>

TinhPhiCoTranNgay::TinhPhiCoTranNgay(long long soGioTran) : soGioTran_(soGioTran)
{
    if (soGioTran_ <= 0)
    {
        throw std::invalid_argument("soGioTran phai lon hon 0");
    }
}
TienTe TinhPhiCoTranNgay::tinhPhi(const VeGuiXe &ve, MocThoiGian gioRa) const
{
    if (ve.coDungVeThang())
    {
        return 0;
    }

    MocThoiGian vao = ve.layGioVao();
    if (gioRa < vao)
    {
        throw std::invalid_argument("Gio ra khong duoc nho hon gio vao!!");
    }

    // MocThoiGian là kiểu theo giâu nên trừ ra được số giây trực tiếp
    long long tongGiay = (gioRa - vao).count();
    long long giayMotNgay = 86400;
    long long giayMotGio = 3600;

    long long soNgayNguyen = tongGiay / giayMotNgay;
    long long duGiay = tongGiay % giayMotNgay;

    long long gioHieuDung = soNgayNguyen * soGioTran_;

    if (tongGiay == 0)
    {
        gioHieuDung = 1;
    }
    else if (duGiay > 0)
    {
        long long gioLe = (duGiay + giayMotGio - 1) / giayMotGio;
        if(gioLe > soGioTran_){
            gioLe = soGioTran_;
        }
        gioHieuDung += gioLe;
    }

    return gioHieuDung + ve.layDonGiaGio();
}
