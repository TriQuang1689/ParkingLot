#include "TinhPhiTheoGio.h"
#include "VeGuiXe.h"
#include <stdexcept>

TienTe TinhPhiTheoGio::tinhPhi(const VeGuiXe &ve, MocThoiGian gioRa) const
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

    long long tongGiay = (gioRa - vao).count();
    long long giayMotGio = 3600;

    long long soGio = 1; // mac dinh toi thieu 1 gioi
    if (tongGiay > 0)
    {
        soGio = tongGiay / giayMotGio;
        if (tongGiay % giayMotGio != 0)
        {
            soGio = soGio + 1; // co giay le thi cong them 1 gio
        }
    }

    return soGio * ve.layDonGiaGio();
}
