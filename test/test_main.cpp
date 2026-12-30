#include "BaiDoXe.h"
#include "LuuTruCSV.h"
#include "NgoaiLe.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
    struct BanSaoTep
    {
        std::string duongDan;
        bool tonTai{false};
        std::string noiDung;
    };

    class SaoLuuDuLieu
    {
    private:
        std::vector<BanSaoTep> danhSach;

    public:
        explicit SaoLuuDuLieu(const std::vector<std::string>& duongDanList)
        {
            for (const auto& duongDan : duongDanList)
            {
                BanSaoTep ban;
                ban.duongDan = duongDan;
                if (std::filesystem::exists(duongDan))
                {
                    ban.tonTai = true;
                    std::ifstream in{duongDan, std::ios::binary};
                    std::ostringstream ss;
                    ss << in.rdbuf();
                    ban.noiDung = ss.str();
                }
                danhSach.push_back(std::move(ban));
            }
        }

        ~SaoLuuDuLieu()
        {
            for (const auto& ban : danhSach)
            {
                if (ban.tonTai)
                {
                    std::ofstream out{ban.duongDan, std::ios::binary | std::ios::trunc};
                    out << ban.noiDung;
                }
                else if (std::filesystem::exists(ban.duongDan))
                {
                    std::filesystem::remove(ban.duongDan);
                }
            }
        }
    };

    MocThoiGian taoMoc(int nam, unsigned thang, unsigned ngay, int gio, int phut = 0)
    {
        const std::chrono::year_month_day ymd{
            std::chrono::year{nam},
            std::chrono::month{thang},
            std::chrono::day{ngay}
        };
        return std::chrono::local_days{ymd} +
               std::chrono::hours{gio} +
               std::chrono::minutes{phut};
    }

    void inTieuDeKichBan(int stt,
                         int tongSo,
                         const std::string& tieuDe,
                         const std::string& tinhHuong,
                         const std::string& kyVong)
    {
        std::cout << "\n----------------------------------------------------------------------\n";
        std::cout << "[Kich ban ";
        if (stt < 10)
        {
            std::cout << '0';
        }
        std::cout << stt << '/' << tongSo << "] " << tieuDe << '\n';
        std::cout << "  Tinh huong : " << tinhHuong << '\n';
        std::cout << "  Ky vong    : " << kyVong << '\n';
    }

    template <typename Ham>
    void chayKichBan(int& stt,
                     int tongSo,
                     int& soDat,
                     int& soLoi,
                     const std::string& tieuDe,
                     const std::string& tinhHuong,
                     const std::string& kyVong,
                     Ham hamKiemThu)
    {
        ++stt;
        inTieuDeKichBan(stt, tongSo, tieuDe, tinhHuong, kyVong);
        try
        {
            const std::string thucTe = hamKiemThu();
            std::cout << "  Thuc te    : " << thucTe << '\n';
            std::cout << "  Ket qua    : [ DAT ]\n";
            ++soDat;
        }
        catch (const std::exception& ex)
        {
            std::cout << "  Thuc te    : LOI -> " << ex.what() << '\n';
            std::cout << "  Ket qua    : [ KHONG DAT ]\n";
            ++soLoi;
        }
    }
}

int main()
{
    SaoLuuDuLieu saoLuu{{"data/vitri.csv", "data/vethang.csv", "data/ve.csv"}};

    constexpr int TONG_KICH_BAN = 11;
    int stt = 0;
    int soDat = 0;
    int soLoi = 0;

    std::cout << "======================================================================\n";
    std::cout << "     KIEM THU TU DONG HE THONG QUAN LY BAI DO XE (C++20 OOP)\n";
    std::cout << "     Du lieu goc data/*.csv duoc tu dong sao luu & khoi phuc (RAII)\n";
    std::cout << "======================================================================\n";

    BaiDoXe bai;
    const MocThoiGian mocVao = taoMoc(2026, 12, 20, 8, 0);

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Kiem tra quy cach ma o do O/M/T",
        "Them O01/M01/T01 hop le; thu them sai quy cach A01, O00 va O02 cho Mo to.",
        "Nap dung 3 o hop le; ca 3 truong hop sai deu nem LoiDuLieuKhongHopLe.",
        [&bai]() -> std::string
        {
            bai.themViTri("O01", LoaiPhuongTien::O_TO);
            bai.themViTri("M01", LoaiPhuongTien::MO_TO);
            bai.themViTri("T01", LoaiPhuongTien::XE_TAI);

            bool nemA01 = false;
            try
            {
                bai.themViTri("A01", LoaiPhuongTien::O_TO);
            }
            catch (const LoiDuLieuKhongHopLe&)
            {
                nemA01 = true;
            }

            bool nemO00 = false;
            try
            {
                bai.themViTri("O00", LoaiPhuongTien::O_TO);
            }
            catch (const LoiDuLieuKhongHopLe&)
            {
                nemO00 = true;
            }

            bool nemLech = false;
            try
            {
                bai.themViTri("O02", LoaiPhuongTien::MO_TO);
            }
            catch (const LoiDuLieuKhongHopLe&)
            {
                nemLech = true;
            }

            if (bai.layDanhSachViTri().size() != 3 || !nemA01 || !nemO00 || !nemLech)
            {
                throw std::runtime_error("Kiem tra quy cach ma o do khong chinh xac");
            }

            return "Nap dung 3 o (O01, M01, T01); da chan du 3 ma sai (A01, O00, O02-MO_TO).";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Static Factory va 4 ham thuan ao OCP tren PhuongTien",
        "Tao OTo/XeTai/MoTo qua PhuongTien::taoPhuongTien voi bien so chu thuong va dau gach.",
        "Chuan hoa bien so in hoa; tra dung gia gio, gia thang va ky tu khu vuc O/T/M.",
        []() -> std::string
        {
            auto xeOto = PhuongTien::taoPhuongTien(LoaiPhuongTien::O_TO, "30a-111.11");
            auto xeTai = PhuongTien::taoPhuongTien(LoaiPhuongTien::XE_TAI, "51c 22222");
            auto xeMoto = PhuongTien::taoPhuongTien(LoaiPhuongTien::MO_TO, "29b-333.33");

            if (xeOto->layBienSo() != "30A11111" ||
                xeOto->layDonGiaGio() != 20000 ||
                xeOto->layDonGiaThang() != 1200000 ||
                xeOto->layKyTuKhuVuc() != 'O' ||
                xeTai->layBienSo() != "51C22222" ||
                xeTai->layDonGiaGio() != 40000 ||
                xeTai->layDonGiaThang() != 2000000 ||
                xeTai->layKyTuKhuVuc() != 'T' ||
                xeMoto->layBienSo() != "29B33333" ||
                xeMoto->layDonGiaGio() != 5000 ||
                xeMoto->layDonGiaThang() != 100000 ||
                xeMoto->layKyTuKhuVuc() != 'M')
            {
                throw std::runtime_error("Thong tin da hinh hoac chuan hoa bien so sai");
            }

            return "30A11111 (O, 20000/h, 1200000/th) | 51C22222 (T, 40000/h, 2000000/th) | 29B33333 (M, 5000/h, 100000/th).";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Tinh phi ve thuong khong gioi han tran gio",
        "Tiep nhan o to vang lai 30A-111.11 luc 08:00, tra xe sau 15 gio.",
        "Tinh dung 15 x 20000 = 300000 VND va giai phong o O01.",
        [&bai, mocVao]() -> std::string
        {
            auto xeOto = PhuongTien::taoPhuongTien(LoaiPhuongTien::O_TO, "30a-111.11");
            const std::string maVe = bai.tiepNhanXe(std::move(xeOto), mocVao);
            const TienTe phi = bai.traXe(maVe, mocVao + std::chrono::hours{15});

            if (phi != 300000 || !bai.layDanhSachViTri()[0].conTrong())
            {
                throw std::runtime_error("Phi ve thuong sai hoac chua giai phong O01");
            }

            return "Ma ve " + maVe + ", phi 15 gio = " + std::to_string(phi) + " VND, o O01 da TRONG.";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Dang ky ve thang 1-1 theo bien so, tra ve TienTe va chan dau phay",
        "Thu nhap ten chua dau phay; dang ky hop le cho 30A-999.99; thu dang ky trung lan 2.",
        "Chan dau phay (LoiDuLieuKhongHopLe); lan hop le thu 1200000 VND; lan trung nem LoiVeKhongHopLe.",
        [&bai, mocVao]() -> std::string
        {
            bool nemDauPhay = false;
            try
            {
                bai.dangKyVeThang("30A-999.99", "pass123", "Nguyen Van A, P102", LoaiPhuongTien::O_TO, 1, mocVao);
            }
            catch (const LoiDuLieuKhongHopLe&)
            {
                nemDauPhay = true;
            }

            const TienTe phiDK = bai.dangKyVeThang("30A-999.99", "pass123", "Nguyen Van A", LoaiPhuongTien::O_TO, 1, mocVao);

            bool nemTrung = false;
            try
            {
                bai.dangKyVeThang("30a99999", "khac999", "Nguyen Van B", LoaiPhuongTien::O_TO, 1, mocVao);
            }
            catch (const LoiVeKhongHopLe&)
            {
                nemTrung = true;
            }

            if (!nemDauPhay || phiDK != 1200000 || !nemTrung)
            {
                throw std::runtime_error("Rang buoc dang ky ve thang khong dung");
            }

            return "Chan dau phay = OK | Phi goi 1 thang = " + std::to_string(phiDK) + " VND | Chan trung 1-1 = OK.";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Xac thuc dangNhapVeThang bang bien so va mat khau",
        "Dang nhap voi bien so chua chuan hoa '30a 999.99' / 'pass123', sau do thu sai mat khau.",
        "Thong tin dung tra ve phien 30A99999; sai mat khau nem LoiDuLieuKhongHopLe.",
        [&bai]() -> std::string
        {
            const DangKyVeThang phien = bai.dangNhapVeThang("30a 999.99", "pass123");

            bool nemSaiMK = false;
            try
            {
                (void)bai.dangNhapVeThang("30A99999", "sai_mk");
            }
            catch (const LoiDuLieuKhongHopLe&)
            {
                nemSaiMK = true;
            }

            if (phien.layBienSo() != "30A99999" || !nemSaiMK)
            {
                throw std::runtime_error("Xac thuc dang nhap ve thang khong dung");
            }

            return "Dung mat khau mo dung phien " + phien.layBienSo() + " | Sai mat khau bi chan an toan.";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Ve thang tran 10h/24h, chan gio am toi thieu 1h va chan lech loai xe",
        "Gui o to ve thang 30A-999.99 voi moc 15h, 30h, -5h; thu dung bien do de gui Mo to.",
        "15h = 200000 VND; 30h = 320000 VND; -5h = 20000 VND; lech loai xe nem LoiDuLieuKhongHopLe.",
        [&bai, mocVao]() -> std::string
        {
            const std::string ve15 = bai.tiepNhanXe(PhuongTien::taoPhuongTien(LoaiPhuongTien::O_TO, "30A-999.99"), mocVao);
            const TienTe phi15 = bai.traXe(ve15, mocVao + std::chrono::hours{15});

            const std::string ve30 = bai.tiepNhanXe(PhuongTien::taoPhuongTien(LoaiPhuongTien::O_TO, "30A-999.99"), mocVao);
            const TienTe phi30 = bai.traXe(ve30, mocVao + std::chrono::hours{30});

            const std::string veAm = bai.tiepNhanXe(PhuongTien::taoPhuongTien(LoaiPhuongTien::O_TO, "30A-999.99"), mocVao);
            const TienTe phiAm = bai.traXe(veAm, mocVao - std::chrono::hours{5});

            bool nemLechLoai = false;
            try
            {
                bai.tiepNhanXe(PhuongTien::taoPhuongTien(LoaiPhuongTien::MO_TO, "30A-999.99"), mocVao);
            }
            catch (const LoiDuLieuKhongHopLe&)
            {
                nemLechLoai = true;
            }

            if (phi15 != 200000 || phi30 != 320000 || phiAm != 20000 || !nemLechLoai)
            {
                throw std::runtime_error("Tinh phi ve thang hoac chan lech loai xe bi sai");
            }

            return "15h = " + std::to_string(phi15) + " | 30h = " + std::to_string(phi30) +
                   " | -5h = " + std::to_string(phiAm) + " VND | Chan lech loai xe = OK.";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Tra xe bao mat ve theo bien so (+50000 VND phat)",
        "Tiep nhan xe tai 51C-222.22, bao mat ve sau 2 gio.",
        "Thu 2 x 40000 + 50000 = 130000 VND va giai phong o T01.",
        [&bai, mocVao]() -> std::string
        {
            const std::string maVe = bai.tiepNhanXe(PhuongTien::taoPhuongTien(LoaiPhuongTien::XE_TAI, "51c 22222"), mocVao);
            const TienTe phiMat = bai.traXeMatVe("51C-222.22", mocVao + std::chrono::hours{2});

            if (maVe.empty() || phiMat != 130000 || !bai.layDanhSachViTri()[2].conTrong())
            {
                throw std::runtime_error("Phi mat ve sai hoac chua giai phong o T01");
            }

            return "Ma ve " + maVe + ", tong phi mat ve (2h + phat) = " + std::to_string(phiMat) + " VND, o T01 da TRONG.";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "An toan ngoai le LoiHetCho khi khu vuc da day",
        "Lap day o M01 bang 29B-333.33, sau do thu gui them mo to 29B-555.55.",
        "Nem LoiHetCho, xe 29B-333.33 van giu nguyen o M01 khong bi hong trang thai.",
        [&bai, mocVao]() -> std::string
        {
            const std::string maVe = bai.tiepNhanXe(PhuongTien::taoPhuongTien(LoaiPhuongTien::MO_TO, "29b-333.33"), mocVao);

            bool nemHetCho = false;
            try
            {
                bai.tiepNhanXe(PhuongTien::taoPhuongTien(LoaiPhuongTien::MO_TO, "29B-555.55"), mocVao);
            }
            catch (const LoiHetCho&)
            {
                nemHetCho = true;
            }

            const ViTriDo& oMoto = bai.layDanhSachViTri()[1];
            const bool giuNguyen = !oMoto.conTrong() && oMoto.layXeHienTai()->layBienSo() == "29B33333";

            if (!nemHetCho || maVe.empty() || !giuNguyen)
            {
                throw std::runtime_error("Ngoai le LoiHetCho lam sai trang thai o M01");
            }

            return "Nem dung LoiHetCho; o M01 van giu nguyen xe 29B33333 (ve " + maVe + ").";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Loc STL theo loai xe, thong ke doanh thu tach ky va gia han ve thang",
        "Loc o/ve O to; tinh doanh thu ngay va thang; gia han them 1 thang cho 30A-999.99.",
        "1 o O to, 4 ve O to; ngay = 650000, thang = 2170000, sau gia han = 3370000 VND.",
        [&bai, mocVao]() -> std::string
        {
            const auto viTriOto = bai.locViTriTheoLoai(LoaiPhuongTien::O_TO);
            const auto veOto = bai.locVeTheoLoai(LoaiPhuongTien::O_TO);
            const TienTe doanhThuNgay = bai.thongKeDoanhThu(KyThongKe::THEO_NGAY, mocVao);
            const TienTe doanhThuThang = bai.thongKeDoanhThu(KyThongKe::THEO_THANG, mocVao);
            const TienTe phiGiaHan = bai.giaHanVeThang("30A-999.99", 1, mocVao + std::chrono::days{10});
            const TienTe doanhThuSau = bai.thongKeDoanhThu(KyThongKe::THEO_THANG, mocVao);

            if (viTriOto.size() != 1 ||
                veOto.size() != 4 ||
                doanhThuNgay != 650000 ||
                doanhThuThang != 2170000 ||
                phiGiaHan != 1200000 ||
                doanhThuSau != 3370000)
            {
                throw std::runtime_error("Ket qua loc hoac thong ke doanh thu khong dung");
            }

            return "Loc: " + std::to_string(viTriOto.size()) + " o / " + std::to_string(veOto.size()) +
                   " ve O to | Ngay = " + std::to_string(doanhThuNgay) +
                   " | Thang = " + std::to_string(doanhThuThang) +
                   " | Sau gia han = " + std::to_string(doanhThuSau) + " VND.";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Luu va dung thang 3 tep CSV len RAM khong dung std::swap",
        "Tao doi tuong BaiDoXe moi va goi LuuTruCSV::docDuLieu tu data/*.csv.",
        "Phuc hoi 3 o do, ve thang 30A99999 (2 thang), 3 luot lich su va xe 29B33333 o M01.",
        []() -> std::string
        {
            BaiDoXe baiKhoiPhuc;
            LuuTruCSV::docDuLieu(baiKhoiPhuc);

            const auto kqVeThang = baiKhoiPhuc.xemThongTinVeThang("30a99999");
            const auto lichSu30A = baiKhoiPhuc.xemLichSuXe("30A-999.99");
            const bool dungXeDangDo = !baiKhoiPhuc.layDanhSachViTri()[1].conTrong() &&
                                      baiKhoiPhuc.layDanhSachViTri()[1].layXeHienTai()->layBienSo() == "29B33333";

            if (baiKhoiPhuc.layDanhSachViTri().size() != 3 ||
                !kqVeThang.has_value() ||
                kqVeThang->laySoThang() != 2 ||
                lichSu30A.size() != 3 ||
                !dungXeDangDo ||
                !baiKhoiPhuc.layDanhSachViTri()[0].conTrong())
            {
                throw std::runtime_error("Du lieu khoi phuc tu CSV khong khop");
            }

            return "Khoi phuc 3 o (O01 TRONG, M01 = 29B33333), ve thang 2 thang, 3 luot lich su 30A99999.";
        });

    chayKichBan(
        stt, TONG_KICH_BAN, soDat, soLoi,
        "Kiem tra bat loi tep CSV hong dinh dang / thieu cot",
        "Ghi tam dong sai 'O01_THIEU_COT' vao data/vitri.csv va goi LuuTruCSV::docDuLieu.",
        "Khong crash chuong trinh, chu dong nem ngoai le LoiDuLieuKhongHopLe.",
        []() -> std::string
        {
            {
                std::ofstream out{"data/vitri.csv", std::ios::trunc};
                out << "maViTri,loaiChoPhep\n";
                out << "O01_THIEU_COT\n";
            }

            bool nemLoiCSV = false;
            std::string thongBao;
            try
            {
                BaiDoXe baiLoi;
                LuuTruCSV::docDuLieu(baiLoi);
            }
            catch (const LoiDuLieuKhongHopLe& ex)
            {
                nemLoiCSV = true;
                thongBao = ex.what();
            }

            if (!nemLoiCSV)
            {
                throw std::runtime_error("Khong phat hien dong CSV sai dinh dang");
            }

            return "Da bat an toan LoiDuLieuKhongHopLe: \"" + thongBao + "\".";
        });

    const int phanTram = (soDat * 100) / TONG_KICH_BAN;
    std::string trangThai = "CO KICH BAN CHUA DAT";
    if (soLoi == 0)
    {
        trangThai = "HE THONG HOAT DONG CHINH XAC";
    }

    std::cout << "\n======================================================================\n";
    std::cout << "  TONG KET KIEM THU : " << soDat << '/' << TONG_KICH_BAN
              << " KICH BAN DAT (" << phanTram << "%)\n";
    std::cout << "  TRANG THAI        : " << trangThai << '\n';
    std::cout << "======================================================================\n";

    if (soLoi == 0)
    {
        return 0;
    }

    return 1;
}
