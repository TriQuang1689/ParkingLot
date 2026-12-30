#include "LuuTruCSV.h"
#include "BaiDoXe.h"
#include "NgoaiLe.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace
{
    constexpr const char* THU_MUC_DU_LIEU = "data";
    constexpr const char* TEP_VI_TRI = "data/vitri.csv";
    constexpr const char* TEP_VE_THANG = "data/vethang.csv";
    constexpr const char* TEP_VE = "data/ve.csv";

    std::string loaiBoCR(std::string dong)
    {
        while (!dong.empty() && (dong.back() == '\r' || dong.back() == '\n'))
        {
            dong.pop_back();
        }
        return dong;
    }

    std::vector<std::string> tachCotCSV(const std::string& dong)
    {
        std::vector<std::string> cot;
        std::stringstream ss{dong};
        std::string phan;

        while (std::getline(ss, phan, ','))
        {
            cot.push_back(phan);
        }

        if (!dong.empty() && dong.back() == ',')
        {
            cot.emplace_back("");
        }

        return cot;
    }

    int loaiXeSangSo(LoaiPhuongTien loai) noexcept
    {
        return static_cast<int>(loai);
    }

    LoaiPhuongTien soSangLoaiXe(const std::string& chuoi)
    {
        const int giaTri = std::stoi(chuoi);
        switch (giaTri)
        {
            case 0:
                return LoaiPhuongTien::O_TO;
            case 1:
                return LoaiPhuongTien::XE_TAI;
            case 2:
                return LoaiPhuongTien::MO_TO;
        }
        throw LoiDuLieuKhongHopLe("Ma loai phuong tien khong hop le trong CSV: " + chuoi);
    }

    MocThoiGian phanTichThoiGian(const std::string& chuoi)
    {
        if (laChuoiRong(chuoi))
        {
            throw LoiDuLieuKhongHopLe("Moc thoi gian trong CSV bi rong");
        }

        int nam = 0;
        unsigned thang = 0;
        unsigned ngay = 0;
        int gio = 0;
        int phut = 0;
        int giay = 0;
        char dau1 = '\0';
        char dau2 = '\0';
        char dau3 = '\0';
        char dau4 = '\0';

        std::istringstream iss{chuoi};
        if (!(iss >> nam >> dau1 >> thang >> dau2 >> ngay >> gio >> dau3 >> phut >> dau4 >> giay) ||
            dau1 != '-' || dau2 != '-' || dau3 != ':' || dau4 != ':')
        {
            throw LoiDuLieuKhongHopLe("Dinh dang thoi gian khong hop le trong CSV: " + chuoi);
        }

        const std::chrono::year_month_day ymd{
            std::chrono::year{nam},
            std::chrono::month{thang},
            std::chrono::day{ngay}
        };
        if (!ymd.ok() || gio < 0 || gio > 23 || phut < 0 || phut > 59 || giay < 0 || giay > 59)
        {
            throw LoiDuLieuKhongHopLe("Gia tri ngay gio khong hop le trong CSV: " + chuoi);
        }

        return std::chrono::local_days{ymd} +
               std::chrono::hours{gio} +
               std::chrono::minutes{phut} +
               std::chrono::seconds{giay};
    }
}

void LuuTruCSV::luuDuLieu(const BaiDoXe& bai)
{
    std::filesystem::create_directories(THU_MUC_DU_LIEU);

    {
        std::ofstream outViTri{TEP_VI_TRI};
        if (!outViTri.is_open())
        {
            throw LoiDuLieuKhongHopLe(std::string{"Khong mo duoc tep de ghi: "} + TEP_VI_TRI);
        }

        outViTri << "maViTri,loaiChoPhep\n";
        for (const auto& viTri : bai.danhSachViTri)
        {
            outViTri << viTri.layMaViTri() << ','
                     << loaiXeSangSo(viTri.layLoaiChoPhep()) << '\n';
        }
    }

    {
        std::ofstream outVeThang{TEP_VE_THANG};
        if (!outVeThang.is_open())
        {
            throw LoiDuLieuKhongHopLe(std::string{"Khong mo duoc tep de ghi: "} + TEP_VE_THANG);
        }

        outVeThang << "bienSo,matKhau,tenKhachHang,loaiXe,ngayBatDau,soThang\n";
        for (const auto& veThang : bai.danhSachVeThang)
        {
            outVeThang << veThang.bienSo << ','
                       << veThang.matKhau << ','
                       << veThang.tenKhachHang << ','
                       << loaiXeSangSo(veThang.loaiXe) << ','
                       << dinhDangThoiGian(veThang.ngayBatDau) << ','
                       << veThang.soThang << '\n';
        }
    }

    {
        std::ofstream outVe{TEP_VE};
        if (!outVe.is_open())
        {
            throw LoiDuLieuKhongHopLe(std::string{"Khong mo duoc tep de ghi: "} + TEP_VE);
        }

        outVe << "maVe,bienSo,loaiXe,maViTri,gioVao,gioRa,donGiaGio,phiGuiXe,dungVeThang\n";
        for (const auto& ve : bai.danhSachVe)
        {
            std::string chuoiGioRa = "";
            if (ve.layGioRa().has_value())
            {
                chuoiGioRa = dinhDangThoiGian(*ve.layGioRa());
            }

            int coVeThang = 0;
            if (ve.coDungVeThang())
            {
                coVeThang = 1;
            }

            outVe << ve.layMaVe() << ','
                  << ve.layBienSo() << ','
                  << loaiXeSangSo(ve.layLoaiXe()) << ','
                  << ve.layMaViTri() << ','
                  << dinhDangThoiGian(ve.layGioVao()) << ','
                  << chuoiGioRa << ','
                  << ve.layDonGiaGio() << ','
                  << ve.layPhiGuiXe() << ','
                  << coVeThang << '\n';
        }
    }
}

void LuuTruCSV::docDuLieu(BaiDoXe& bai)
{
    bai.danhSachViTri.clear();
    bai.xeDangGui.clear();
    bai.danhSachVe.clear();
    bai.danhSachVeThang.clear();

    {
        std::ifstream inViTri{TEP_VI_TRI};
        if (!inViTri.is_open())
        {
            throw LoiDuLieuKhongHopLe(std::string{"Khong mo duoc tep cau hinh: "} + TEP_VI_TRI);
        }

        std::string dong;
        std::getline(inViTri, dong);
        while (std::getline(inViTri, dong))
        {
            dong = loaiBoCR(std::move(dong));
            if (laChuoiRong(dong))
            {
                continue;
            }

            const auto cot = tachCotCSV(dong);
            if (cot.size() != 2)
            {
                throw LoiDuLieuKhongHopLe("Dong vitri.csv khong hop le: " + dong);
            }

            bai.themViTri(cot[0], soSangLoaiXe(cot[1]));
        }
    }

    if (std::filesystem::exists(TEP_VE_THANG))
    {
        std::ifstream inVeThang{TEP_VE_THANG};
        if (!inVeThang.is_open())
        {
            throw LoiDuLieuKhongHopLe(std::string{"Khong mo duoc tep: "} + TEP_VE_THANG);
        }

        std::string dong;
        std::getline(inVeThang, dong);
        while (std::getline(inVeThang, dong))
        {
            dong = loaiBoCR(std::move(dong));
            if (laChuoiRong(dong))
            {
                continue;
            }

            const auto cot = tachCotCSV(dong);
            if (cot.size() != 6)
            {
                throw LoiDuLieuKhongHopLe("Dong vethang.csv khong hop le: " + dong);
            }

            bai.danhSachVeThang.emplace_back(
                cot[0],
                cot[1],
                cot[2],
                soSangLoaiXe(cot[3]),
                phanTichThoiGian(cot[4]),
                std::stoi(cot[5]));
        }
    }

    if (std::filesystem::exists(TEP_VE))
    {
        std::ifstream inVe{TEP_VE};
        if (!inVe.is_open())
        {
            throw LoiDuLieuKhongHopLe(std::string{"Khong mo duoc tep: "} + TEP_VE);
        }

        std::string dong;
        std::getline(inVe, dong);
        while (std::getline(inVe, dong))
        {
            dong = loaiBoCR(std::move(dong));
            if (laChuoiRong(dong))
            {
                continue;
            }

            const auto cot = tachCotCSV(dong);
            if (cot.size() != 9)
            {
                throw LoiDuLieuKhongHopLe("Dong ve.csv khong hop le: " + dong);
            }

            const LoaiPhuongTien loaiXe = soSangLoaiXe(cot[2]);
            const MocThoiGian gioVao = phanTichThoiGian(cot[4]);
            const TienTe donGiaGio = std::stoll(cot[6]);
            const TienTe phiGuiXe = std::stoll(cot[7]);
            const bool dungVeThang = (std::stoi(cot[8]) != 0);

            VeGuiXe ve{cot[0], cot[1], loaiXe, cot[3], gioVao, donGiaGio, dungVeThang};

            if (!laChuoiRong(cot[5]))
            {
                ve.dongVe(phanTichThoiGian(cot[5]), phiGuiXe);
            }
            else
            {
                auto xe = PhuongTien::taoPhuongTien(loaiXe, cot[1]);
                const std::string bienSo = xe->layBienSo();

                ViTriDo* viTriDich = nullptr;
                for (auto& viTri : bai.danhSachViTri)
                {
                    if (viTri.layMaViTri() == cot[3])
                    {
                        viTriDich = &viTri;
                        break;
                    }
                }

                if (viTriDich == nullptr)
                {
                    throw LoiDuLieuKhongHopLe("Khong tim thay vi tri " + cot[3] + " khi khoi phuc ve " + cot[0]);
                }

                viTriDich->ganXe(*xe);
                bai.xeDangGui.emplace(bienSo, std::move(xe));
            }

            bai.danhSachVe.push_back(std::move(ve));
        }
    }
}
