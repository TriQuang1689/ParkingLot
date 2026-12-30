#include "BaiDoXe.h"
#include "LuuTruCSV.h"
#include "NgoaiLe.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace
{
    constexpr const char* MA_PIN_NHAN_VIEN = "1234";

    void xoaManHinh()
    {
#ifdef _WIN32
        const int ketQua = std::system("cls");
#else
        const int ketQua = std::system("clear");
#endif
        (void)ketQua;
    }

    void tamDung()
    {
        std::cout << "\nNhan Enter de tiep tuc...";
        std::string tam;
        std::getline(std::cin, tam);
    }

    int nhapSoNguyen(const std::string& loiNhac, int nhoNhat, int lonNhat)
    {
        std::string duLieu;
        while (true)
        {
            std::cout << loiNhac;
            if (!std::getline(std::cin, duLieu))
            {
                return nhoNhat;
            }

            try
            {
                std::size_t viTriDung = 0;
                const int giaTri = std::stoi(duLieu, &viTriDung);
                if (viTriDung == duLieu.size() && giaTri >= nhoNhat && giaTri <= lonNhat)
                {
                    return giaTri;
                }
            }
            catch (const std::exception&)
            {
            }

            std::cout << "Gia tri khong hop le. Vui long nhap so tu "
                      << nhoNhat << " den " << lonNhat << ".\n";
        }
    }

    std::string nhapChuoi(const std::string& loiNhac)
    {
        std::string duLieu;
        while (true)
        {
            std::cout << loiNhac;
            if (!std::getline(std::cin, duLieu))
            {
                return "";
            }

            if (!laChuoiRong(duLieu))
            {
                return duLieu;
            }

            std::cout << "Khong duoc de trong. Vui long nhap lai.\n";
        }
    }

    std::string tenLoaiXe(LoaiPhuongTien loai)
    {
        switch (loai)
        {
            case LoaiPhuongTien::O_TO:
                return "O to";
            case LoaiPhuongTien::XE_TAI:
                return "Xe tai";
            case LoaiPhuongTien::MO_TO:
                return "Mo to";
        }
        return "Khong xac dinh";
    }

    LoaiPhuongTien nhapLoaiXe()
    {
        std::cout << "Chon loai phuong tien (0: O to, 1: Xe tai, 2: Mo to)\n";
        const int luaChon = nhapSoNguyen("Loai xe: ", 0, 2);
        return static_cast<LoaiPhuongTien>(luaChon);
    }

    void inDanhSachViTri(const std::vector<ViTriDo>& danhSach,
                         const std::string& tieuDe,
                         bool hienBienSo)
    {
        std::cout << "\n--- " << tieuDe << " ---\n";
        if (danhSach.empty())
        {
            std::cout << "Khong co vi tri nao phu hop.\n";
            return;
        }

        std::cout << std::left << std::setw(8) << "ViTri"
                  << std::setw(12) << "LoaiXe"
                  << std::setw(12) << "TrangThai";
        if (hienBienSo)
        {
            std::cout << "BienSo";
        }
        std::cout << '\n';

        int soTrong = 0;
        for (const auto& viTri : danhSach)
        {
            const bool trong = viTri.conTrong();
            std::string chuoiTrangThai = "DA DO";
            if (trong)
            {
                ++soTrong;
                chuoiTrangThai = "TRONG";
            }

            std::cout << std::left << std::setw(8) << viTri.layMaViTri()
                      << std::setw(12) << tenLoaiXe(viTri.layLoaiChoPhep())
                      << std::setw(12) << chuoiTrangThai;
            if (hienBienSo)
            {
                if (trong)
                {
                    std::cout << "-";
                }
                else
                {
                    std::cout << viTri.layXeHienTai()->layBienSo();
                }
            }
            std::cout << '\n';
        }

        std::cout << "Tong so o trong: " << soTrong << "/" << danhSach.size() << '\n';
    }

    void inThongTinVeThang(const DangKyVeThang& veThang, MocThoiGian mocHienTai)
    {
        std::string tinhTrang = "HET HAN";
        if (veThang.conHieuLuc(mocHienTai))
        {
            tinhTrang = "CON HIEU LUC";
        }

        std::cout << "\n--- THONG TIN VE THANG ---\n"
                  << "Bien so      : " << veThang.layBienSo() << '\n'
                  << "Khach hang   : " << veThang.layTenKhachHang() << '\n'
                  << "Loai xe      : " << tenLoaiXe(veThang.layLoaiXe()) << '\n'
                  << "Ngay bat dau : " << dinhDangThoiGian(veThang.layNgayBatDau()) << '\n'
                  << "So thang     : " << veThang.laySoThang() << '\n'
                  << "Ngay het han : " << dinhDangThoiGian(veThang.layNgayHetHan()) << '\n'
                  << "Phi thang    : " << veThang.layPhiThang() << " VND\n"
                  << "Tinh trang   : " << tinhTrang << '\n';
    }

    void inDanhSachVe(const std::vector<VeGuiXe>& danhSach, const std::string& tieuDe)
    {
        std::cout << "\n--- " << tieuDe << " ---\n";
        if (danhSach.empty())
        {
            std::cout << "Khong co du lieu ve gui xe.\n";
            return;
        }

        for (const auto& ve : danhSach)
        {
            std::cout << ve << " | Vao: " << dinhDangThoiGian(ve.layGioVao());
            if (ve.layGioRa().has_value())
            {
                std::cout << " | Ra: " << dinhDangThoiGian(*ve.layGioRa());
            }
            std::cout << '\n';
        }
    }

    void chayMenuNhanVien(BaiDoXe& bai)
    {
        while (true)
        {
            xoaManHinh();
            std::cout << "==================== MENU NHAN VIEN ====================\n"
                      << "1. Xem toan bo so do vi tri bai do\n"
                      << "2. Loc vi tri do theo loai phuong tien\n"
                      << "3. Xu ly tra xe mat ve theo bien so\n"
                      << "4. Tra cuu ve thang & lich su xe\n"
                      << "5. Loc danh sach ve theo loai phuong tien\n"
                      << "6. Thong ke doanh thu (Ngay / Thang / Nam)\n"
                      << "0. Dang xuat\n";

            const int chon = nhapSoNguyen("Chon chuc nang: ", 0, 6);
            if (chon == 0)
            {
                break;
            }

            try
            {
                switch (chon)
                {
                    case 1:
                        inDanhSachViTri(bai.layDanhSachViTri(), "SO DO VI TRI BAI DO XE", true);
                        break;
                    case 2:
                    {
                        const LoaiPhuongTien loai = nhapLoaiXe();
                        const auto ketQua = bai.locViTriTheoLoai(loai);
                        inDanhSachViTri(ketQua, "VI TRI KHU " + tenLoaiXe(loai), true);
                        break;
                    }
                    case 3:
                    {
                        const std::string bienSo = nhapChuoi("Nhap bien so xe mat ve: ");
                        const TienTe phi = bai.traXeMatVe(bienSo);
                        std::cout << "Tra xe mat ve thanh cong (gom 50000 VND phat): " << phi << " VND\n";
                        break;
                    }
                    case 4:
                    {
                        const std::string bienSo = nhapChuoi("Nhap bien so xe: ");
                        const auto veThang = bai.xemThongTinVeThang(bienSo);
                        if (veThang.has_value())
                        {
                            inThongTinVeThang(*veThang, layThoiGianHienTai());
                        }
                        else
                        {
                            std::cout << "Xe nay chua dang ky ve thang.\n";
                        }
                        inDanhSachVe(bai.xemLichSuXe(bienSo), "LICH SU GUI XE");
                        break;
                    }
                    case 5:
                    {
                        const LoaiPhuongTien loai = nhapLoaiXe();
                        const auto ketQua = bai.locVeTheoLoai(loai);
                        inDanhSachVe(ketQua, "DANH SACH VE - " + tenLoaiXe(loai));
                        break;
                    }
                    case 6:
                    {
                        std::cout << "Chon ky (0: Theo ngay, 1: Theo thang, 2: Theo nam)\n";
                        const int loaiKy = nhapSoNguyen("Ky thong ke: ", 0, 2);
                        const KyThongKe ky = static_cast<KyThongKe>(loaiKy);
                        const TienTe tong = bai.thongKeDoanhThu(ky);
                        std::cout << "Tong doanh thu: " << tong << " VND\n";
                        break;
                    }
                }
            }
            catch (const std::exception& ex)
            {
                std::cout << "[LOI] " << ex.what() << '\n';
            }

            tamDung();
        }
    }

    void chayMenuKhachVangLai(BaiDoXe& bai)
    {
        while (true)
        {
            xoaManHinh();
            std::cout << "================ MENU KHACH VANG LAI ================\n"
                      << "1. Xem so do vi tri trong\n"
                      << "2. Loc vi tri trong theo loai phuong tien\n"
                      << "3. Gui xe vao bai\n"
                      << "4. Lay xe theo ma ve\n"
                      << "5. Dang ky mua ve thang moi\n"
                      << "0. Quay lai\n";

            const int chon = nhapSoNguyen("Chon chuc nang: ", 0, 5);
            if (chon == 0)
            {
                break;
            }

            try
            {
                switch (chon)
                {
                    case 1:
                        inDanhSachViTri(bai.layDanhSachViTri(), "SO DO VI TRI BAI DO", false);
                        break;
                    case 2:
                    {
                        const LoaiPhuongTien loai = nhapLoaiXe();
                        const auto ketQua = bai.locViTriTheoLoai(loai);
                        inDanhSachViTri(ketQua, "VI TRI KHU " + tenLoaiXe(loai), false);
                        break;
                    }
                    case 3:
                    {
                        const LoaiPhuongTien loai = nhapLoaiXe();
                        const std::string bienSo = nhapChuoi("Nhap bien so xe: ");
                        auto xe = PhuongTien::taoPhuongTien(loai, bienSo);
                        const std::string maVe = bai.tiepNhanXe(std::move(xe));
                        std::cout << "Gui xe thanh cong. Ma ve cua ban: " << maVe << '\n';
                        break;
                    }
                    case 4:
                    {
                        const std::string maVe = nhapChuoi("Nhap ma ve: ");
                        const TienTe phi = bai.traXe(maVe);
                        std::cout << "Lay xe thanh cong. So tien thanh toan: " << phi << " VND\n";
                        break;
                    }
                    case 5:
                    {
                        const LoaiPhuongTien loai = nhapLoaiXe();
                        const std::string bienSo = nhapChuoi("Nhap bien so xe: ");
                        const std::string tenKH = nhapChuoi("Nhap ten khach hang (khong dau phay): ");
                        const std::string matKhau = nhapChuoi("Dat mat khau ve thang (khong dau phay): ");
                        const int soThang = nhapSoNguyen("Nhap so thang dang ky (1-24): ", 1, 24);
                        const TienTe phiThang = bai.dangKyVeThang(bienSo, matKhau, tenKH, loai, soThang);
                        std::cout << "Dang ky thanh cong! Phi goi thang: " << phiThang << " VND\n";
                        break;
                    }
                }
            }
            catch (const std::exception& ex)
            {
                std::cout << "[LOI] " << ex.what() << '\n';
            }

            tamDung();
        }
    }

    void chayMenuKhachVeThang(BaiDoXe& bai, const std::string& bienSoPhien)
    {
        while (true)
        {
            xoaManHinh();
            const auto veThangOpt = bai.xemThongTinVeThang(bienSoPhien);
            if (!veThangOpt.has_value())
            {
                std::cout << "[LOI] Khong tim thay thong tin phien ve thang.\n";
                tamDung();
                break;
            }

            std::cout << "================ MENU KHACH VE THANG ================\n"
                      << "Phien: " << veThangOpt->layTenKhachHang()
                      << " | Bien so: " << veThangOpt->layBienSo() << '\n'
                      << "1. Gui xe da dang ky vao bai\n"
                      << "2. Lay xe theo ma ve\n"
                      << "3. Xem thong tin & thoi han ve thang\n"
                      << "4. Gia han ve thang\n"
                      << "5. Xem lich su gui xe cua toi\n"
                      << "0. Dang xuat\n";

            const int chon = nhapSoNguyen("Chon chuc nang: ", 0, 5);
            if (chon == 0)
            {
                break;
            }

            try
            {
                switch (chon)
                {
                    case 1:
                    {
                        auto xe = PhuongTien::taoPhuongTien(veThangOpt->layLoaiXe(),
                                                            veThangOpt->layBienSo());
                        const std::string maVe = bai.tiepNhanXe(std::move(xe));
                        std::cout << "Gui xe thanh cong. Ma ve: " << maVe << '\n';
                        break;
                    }
                    case 2:
                    {
                        const std::string maVe = nhapChuoi("Nhap ma ve cua xe ban: ");
                        const auto lichSu = bai.xemLichSuXe(veThangOpt->layBienSo());
                        bool thuocXeNay = false;
                        for (const auto& ve : lichSu)
                        {
                            if (ve.layMaVe() == maVe)
                            {
                                thuocXeNay = true;
                                break;
                            }
                        }
                        if (!thuocXeNay)
                        {
                            throw LoiDuLieuKhongHopLe("Ma ve khong thuoc phuong tien trong phien dang nhap");
                        }

                        const TienTe phi = bai.traXe(maVe);
                        std::cout << "Lay xe thanh cong. So tien thanh toan: " << phi << " VND\n";
                        break;
                    }
                    case 3:
                        inThongTinVeThang(*veThangOpt, layThoiGianHienTai());
                        break;
                    case 4:
                    {
                        const int soThang = nhapSoNguyen("Nhap so thang gia han (1-24): ", 1, 24);
                        const TienTe phi = bai.giaHanVeThang(bienSoPhien, soThang);
                        std::cout << "Gia han thanh cong. Phi thu them: " << phi << " VND\n";
                        break;
                    }
                    case 5:
                        inDanhSachVe(bai.xemLichSuXe(veThangOpt->layBienSo()), "LICH SU GUI XE CUA TOI");
                        break;
                }
            }
            catch (const std::exception& ex)
            {
                std::cout << "[LOI] " << ex.what() << '\n';
            }

            tamDung();
        }
    }
}

int main()
{
    BaiDoXe bai;

    try
    {
        LuuTruCSV::docDuLieu(bai);
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Loi khoi tao du lieu tu CSV: " << ex.what() << '\n';
        tamDung();
        return 1;
    }

    while (true)
    {
        xoaManHinh();
        std::cout << "Da nap du lieu bai do xe (" << bai.layDanhSachViTri().size() << " vi tri).\n"
                  << "\n==================== HE THONG BAI DO XE ====================\n"
                  << "1. Cong Nhan vien\n"
                  << "2. Cong Khach hang\n"
                  << "0. Thoat chuong trinh\n";

        const int cong = nhapSoNguyen("Chon cong truy cap: ", 0, 2);
        if (cong == 0)
        {
            std::cout << "Da thoat chuong trinh.\n";
            break;
        }

        try
        {
            if (cong == 1)
            {
                const std::string pin = nhapChuoi("Nhap ma PIN nhan vien: ");
                if (pin != MA_PIN_NHAN_VIEN)
                {
                    throw LoiDuLieuKhongHopLe("Ma PIN nhan vien khong chinh xac");
                }
                chayMenuNhanVien(bai);
            }
            else
            {
                xoaManHinh();
                std::cout << "--- XAC NHAN VE THANG ---\n"
                          << "1. Chua co ve thang (Khach vang lai)\n"
                          << "2. Da co ve thang (Dang nhap)\n"
                          << "0. Quay lai\n";

                const int luaChon = nhapSoNguyen("Lua chon: ", 0, 2);
                if (luaChon == 1)
                {
                    chayMenuKhachVangLai(bai);
                }
                else if (luaChon == 2)
                {
                    const std::string bienSo = nhapChuoi("Nhap bien so xe: ");
                    const std::string matKhau = nhapChuoi("Nhap mat khau ve thang: ");
                    const DangKyVeThang phien = bai.dangNhapVeThang(bienSo, matKhau);
                    chayMenuKhachVeThang(bai, phien.layBienSo());
                }
            }
        }
        catch (const std::exception& ex)
        {
            std::cout << "[LOI] " << ex.what() << '\n';
            tamDung();
        }
    }

    return 0;
}
