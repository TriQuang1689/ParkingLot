#include "BaiDoXe.h"
#include "NgoaiLe.h"
#include <algorithm>
#include <chrono>
#include <iterator>
#include <numeric>

namespace
{
    bool cungKyThongKe(MocThoiGian moc, MocThoiGian thamChieu, KyThongKe ky) noexcept
    {
        const std::chrono::year_month_day ymdMoc{std::chrono::floor<std::chrono::days>(moc)};
        const std::chrono::year_month_day ymdRef{std::chrono::floor<std::chrono::days>(thamChieu)};

        switch (ky)
        {
            case KyThongKe::THEO_NGAY:
                return ymdMoc.year() == ymdRef.year() &&
                       ymdMoc.month() == ymdRef.month() &&
                       ymdMoc.day() == ymdRef.day();
            case KyThongKe::THEO_THANG:
                return ymdMoc.year() == ymdRef.year() &&
                       ymdMoc.month() == ymdRef.month();
            case KyThongKe::THEO_NAM:
                return ymdMoc.year() == ymdRef.year();
        }
        return false;
    }
}

std::vector<VeGuiXe> BaiDoXe::xemLichSuXe(const std::string& bienSo) const
{
    const std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty())
    {
        throw LoiDuLieuKhongHopLe("Bien so tra cuu khong duoc rong");
    }

    std::vector<VeGuiXe> ketQua;
    std::copy_if(danhSachVe.begin(), danhSachVe.end(), std::back_inserter(ketQua),
                 [&bienSoChuan](const VeGuiXe& ve)
    {
        return ve.layBienSo() == bienSoChuan;
    });
    return ketQua;
}

std::vector<VeGuiXe> BaiDoXe::locVeTheoLoai(LoaiPhuongTien loaiXe) const
{
    std::vector<VeGuiXe> ketQua;
    std::copy_if(danhSachVe.begin(), danhSachVe.end(), std::back_inserter(ketQua),
                 [loaiXe](const VeGuiXe& ve)
    {
        return ve.layLoaiXe() == loaiXe;
    });
    return ketQua;
}

TienTe BaiDoXe::thongKeDoanhThu(KyThongKe kyThongKe, MocThoiGian mocThamChieu) const
{
    const TienTe doanhThuVeLuot = std::accumulate(
        danhSachVe.begin(), danhSachVe.end(), TienTe{0},
        [kyThongKe, mocThamChieu](TienTe tong, const VeGuiXe& ve)
    {
        if (!ve.dangGui() &&
            ve.layGioRa().has_value() &&
            cungKyThongKe(*ve.layGioRa(), mocThamChieu, kyThongKe))
        {
            return tong + ve.layPhiGuiXe();
        }
        return tong;
    });

    if (kyThongKe == KyThongKe::THEO_NGAY)
    {
        return doanhThuVeLuot;
    }

    const TienTe doanhThuVeThang = std::accumulate(
        danhSachVeThang.begin(), danhSachVeThang.end(), TienTe{0},
        [kyThongKe, mocThamChieu](TienTe tong, const DangKyVeThang& veThang)
    {
        if (cungKyThongKe(veThang.layNgayBatDau(), mocThamChieu, kyThongKe))
        {
            return tong + veThang.layPhiThang();
        }
        return tong;
    });

    return doanhThuVeLuot + doanhThuVeThang;
}
