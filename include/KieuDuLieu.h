#pragma once

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>

using TienTe = long long;
using MocThoiGian = std::chrono::local_seconds;

enum class LoaiPhuongTien
{
    O_TO,
    XE_TAI,
    MO_TO
};

enum class KyThongKe
{
    THEO_NGAY,
    THEO_THANG,
    THEO_NAM
};

inline MocThoiGian layThoiGianHienTai()
{
    const auto utc = std::chrono::floor<std::chrono::seconds>(
        std::chrono::system_clock::now());
    return std::chrono::local_seconds{utc.time_since_epoch()} + std::chrono::hours{7};
}

inline bool laChuoiRong(const std::string& chuoi)
{
    return std::all_of(chuoi.begin(), chuoi.end(), [](unsigned char kyTu)
    {
        return std::isspace(kyTu) != 0;
    });
}

inline std::string dinhDangThoiGian(MocThoiGian moc)
{
    const auto ngay = std::chrono::floor<std::chrono::days>(moc);
    const std::chrono::year_month_day ymd{ngay};
    const std::chrono::hh_mm_ss<std::chrono::seconds> hms{moc - ngay};

    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(4) << static_cast<int>(ymd.year()) << '-'
        << std::setw(2) << static_cast<unsigned>(ymd.month()) << '-'
        << std::setw(2) << static_cast<unsigned>(ymd.day()) << ' '
        << std::setw(2) << hms.hours().count() << ':'
        << std::setw(2) << hms.minutes().count() << ':'
        << std::setw(2) << hms.seconds().count();
    return oss.str();
}
