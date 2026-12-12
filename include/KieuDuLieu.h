#pragma once

#include <chrono>

using TienTe = long long;
using MocThoiGian = std::chrono::sys_seconds;

enum class LoaiPhuongTien{
    O_TO,
    XE_TAI,
    MO_TO
};

enum class KyThongKe{
    THEO_NGAY,
    THEO_THANG,
    THEO_NAM
};

enum class TrangThaiVe {
    DANG_GUI,
    DA_THANH_TOAN,
    DA_HUY
};

inline MocThoiGian layThoiGianHienTai() {
    return std::chrono::floor<std::chrono::seconds> (
        std::chrono::system_clock::now());
}