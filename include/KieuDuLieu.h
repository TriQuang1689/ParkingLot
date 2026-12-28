#pragma once

#include <chrono>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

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
    return std::chrono::floor<std::chrono::seconds>(
        std::chrono::system_clock::now());
}

inline std::string loaiPhuongTienToString(LoaiPhuongTien loai) {
    switch (loai) {
        case LoaiPhuongTien::O_TO:   return "O_TO";
        case LoaiPhuongTien::XE_TAI: return "XE_TAI";
        case LoaiPhuongTien::MO_TO:  return "MO_TO";
    }
    return "O_TO";
}

inline LoaiPhuongTien stringToLoaiPhuongTien(const std::string& str) {
    if (str == "O_TO")   return LoaiPhuongTien::O_TO;
    if (str == "XE_TAI") return LoaiPhuongTien::XE_TAI;
    if (str == "MO_TO")  return LoaiPhuongTien::MO_TO;
    throw std::invalid_argument("Loai phuong tien khong hop le: " + str);
}

inline std::string loaiPhuongTienHienThi(LoaiPhuongTien loai) {
    switch (loai) {
        case LoaiPhuongTien::O_TO:   return "O to";
        case LoaiPhuongTien::XE_TAI: return "Xe tai";
        case LoaiPhuongTien::MO_TO:  return "Mo to";
    }
    return "Khong xac dinh";
}

inline MocThoiGian taoMocThoiGian(int nam, int thang, int ngay,
                                  int gio = 0, int phut = 0, int giay = 0) {
    std::chrono::year_month_day ymd{
        std::chrono::year{nam},
        std::chrono::month{static_cast<unsigned>(thang)},
        std::chrono::day{static_cast<unsigned>(ngay)}
    };
    if (!ymd.ok()) {
        throw std::invalid_argument("Ngay thang nam khong hop le.");
    }
    if (gio < 0 || gio > 23 || phut < 0 || phut > 59 || giay < 0 || giay > 59) {
        throw std::invalid_argument("Gio phut giay khong hop le.");
    }
    return std::chrono::sys_days{ymd}
         + std::chrono::hours{gio}
         + std::chrono::minutes{phut}
         + std::chrono::seconds{giay};
}

inline std::string formatMocThoiGian(MocThoiGian moc) {
    auto ngay = std::chrono::floor<std::chrono::days>(moc);
    std::chrono::year_month_day ymd{ngay};
    std::chrono::hh_mm_ss<std::chrono::seconds> hms{moc - ngay};

    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(4) << int(ymd.year()) << '-'
        << std::setw(2) << unsigned(ymd.month()) << '-'
        << std::setw(2) << unsigned(ymd.day()) << ' '
        << std::setw(2) << hms.hours().count() << ':'
        << std::setw(2) << hms.minutes().count() << ':'
        << std::setw(2) << hms.seconds().count();
    return oss.str();
}