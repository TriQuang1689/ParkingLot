#include "BaiDoXe.h"
#include "NgoaiLe.h"
#include "NguoiDung.h"
#include "DangKyVeThang.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <utility>
#include <chrono>

namespace {
    LoaiPhuongTien docLoaiPT(const std::string& loai) {
        if (loai == "OTo")
            return LoaiPhuongTien::O_TO;
        else if (loai == "MoTo")
            return LoaiPhuongTien::MO_TO;
        else if (loai == "XeTai")  
            return LoaiPhuongTien::XE_TAI;
        else
            throw LoiDuLieuKhongHopLe("Loai phuong tien khong hop le: " + loai);    
    }

    std::optional<MocThoiGian> docTgian(const std::string& tgian) {
        if (tgian.empty()) 
            return std::nullopt;
        std::istringstream sstream(tgian);
        MocThoiGian time;
        sstream >> std::chrono::parse("%Y-%m-%d %H:%M:%S", time);
        if (sstream.fail())
            return std::nullopt;
        sstream >> std::ws; //bỏ qua khoảng trắng trong stringstream
        if (!sstream.eof())
            return std::nullopt;
        return time;
    }

    const char* tenLoaiPhuongTien(LoaiPhuongTien loai) noexcept {
        switch (loai) {
            case LoaiPhuongTien::O_TO:
                return "OTo";
            case LoaiPhuongTien::XE_TAI:
                return "XeTai";
            case LoaiPhuongTien::MO_TO:
                return "MoTo";
        }
        return "KhongXacDinh";
    }

    const char* tenTrangThaiVe(TrangThaiVe trangThai) noexcept {
        switch (trangThai) {
            case TrangThaiVe::DANG_GUI:
                return "DANG_GUI";
            case TrangThaiVe::DA_THANH_TOAN:
                return "DA_THANH_TOAN";
            case TrangThaiVe::DA_HUY:
                return "DA_HUY";
        }
        return "KHONG_XAC_DINH";
    }
}
void BaiDoXe::docDuLieuCSV() {
    //khởi tạo lại danh sách vị trí (mã+loại phương tiện)
    std::ifstream fileViTri("ViTri.csv");
    if (! fileViTri.is_open()) {
        std::cerr << "Khong doc duoc ViTri.csv";
        return;
    }
    std::string ttinh, ve;
    std::vector<std::string> data;
    std::istringstream ttinve;
    
    int oto, moto, xetai, mavt=1;
    char champhay;
    std::getline(fileViTri, ve); //đọc dòng tiêu đề
    fileViTri >> oto >> champhay >> moto >> champhay >> xetai;
    
    for (mavt=1; mavt < oto+1; mavt++) {
        std::ostringstream ss;
        ss << "O" << std::setw(4) << std::setfill('0') << mavt;
        ttinh = ss.str();
        danhSachViTri.emplace_back(ttinh, LoaiPhuongTien::O_TO);
    }
    for (mavt=1; mavt < moto+1; mavt++) {
        std::ostringstream ss;
        ss << "M" << std::setw(4) << std::setfill('0') << mavt;
        ttinh = ss.str();
        danhSachViTri.emplace_back(ttinh, LoaiPhuongTien::MO_TO);
    }
    for (mavt=1; mavt < xetai+1; mavt++) {
        std::ostringstream ss;
        ss << "T" << std::setw(4) << std::setfill('0') << mavt;
        ttinh = ss.str();
        danhSachViTri.emplace_back(ttinh, LoaiPhuongTien::XE_TAI);
    }
    //đọc danh sách vé (lịch sử vé)
    std::ifstream fileVe("VeGui.csv");
    if (! fileVe.is_open()) {
        std::cerr << "Khong doc duoc VeGui.csv";
        return;
    }
    //đọc tiêu đề
    std::getline(fileVe, ve);
    int i=1;
    while (std::getline(fileVe, ve)) {
        data.clear();
        i++;
        ttinve.clear();
        ttinve.str(ve);
        while (std::getline(ttinve, ttinh, ';')) {
            data.push_back(ttinh);
        }
        if (data.size() != 10){
            std::cerr << "Dong " << i << ": Khong du truong du lieu!\n";
            continue;
        }
        const auto gioVao=docTgian(data[4]);
        const auto gioRa=docTgian(data[5]);
        if (!gioVao.has_value()) {
            std::cerr << "Dong " << i << ": Gio vao khong hop le!\n";
            continue;
        }
        VeGuiXe vexe{data[0], data[1]
            , docLoaiPT(data[2]), data[3], gioVao.value()
            , std::stoll(data[6])
            , data[8] == "1"}; //tạo vé trong danhSachVe = dữ liệu từ file

        if (data[9] == "DA_HUY") {
            vexe.huyVe();
        }

        else if (data[9] == "DA_THANH_TOAN") {
            if (!gioRa.has_value()) {
                std::cerr << "Dong " << i << ": Gio ra khong hop le!\n";
                continue;
            }
            vexe.dongVe(gioRa.value(), std::stoll(data[7]));
        }
        else if (data[9] != "DANG_GUI") {
            std::cerr << "Dong " << i << ": Trang thai khong hop le!\n";
            continue;
        }
        //xong vé
        
        if (vexe.layTrangThai() == TrangThaiVe::DANG_GUI){
            //thêm xe vào xe đang gửi
            std::unique_ptr<PhuongTien> xe;
            switch (vexe.layLoaiXe()) {
                case LoaiPhuongTien::O_TO:
                    xe = std::make_unique<OTo>(data[1]);
                    break;
                case LoaiPhuongTien::MO_TO:
                    xe = std::make_unique<MoTo>(data[1]);
                    break;
                case LoaiPhuongTien::XE_TAI:
                    xe = std::make_unique<XeTai>(data[1]);
                    break;
            }
            //thêm xe vào vị trí có mã vị trí của vé mà xe đang gửi
            auto it = std::find_if(danhSachViTri.begin(), danhSachViTri.end()
                , [&vexe](const ViTriDo& vitri) {
                    return (vitri.layMaViTri() == vexe.layMaViTri()) 
                    && vitri.conTrong() 
                    && (vitri.layLoaiChoPhep() == vexe.layLoaiXe());
                }
            );
            if (it == danhSachViTri.end()) {
                std::cerr << "Dong " << i << ": Khong tim thay vi tri " << vexe.layMaViTri() << '\n';
                continue;
            }
            xeDangGui.push_back(std::move(xe));
            it->ganXe(*xeDangGui.back());
        }
        
        danhSachVe.push_back(vexe);
        
    }

    //đọc vé tháng
    std::ifstream fileVeThang("VeThang.csv");
    if (!fileVeThang.is_open()) {
        std::cerr << "Khong mo duoc VeThang.csv";
        return;
    }
    std::getline(fileVeThang, ve);  //đọc tiêu đề file
    i=1;
    while (std::getline(fileVeThang, ve)) {
        data.clear();
        i++;
        ttinve.clear();
        ttinve.str(ve);
        while (std::getline(ttinve, ttinh, ';')) {
            data.push_back(ttinh);
        }
        if (data.size() != 7){
            std::cerr << "Dong " << i << ": Khong du truong du lieu!\n";
            continue;
        }
        
        const auto batDau=docTgian(data[4]);
        const auto ketThuc=docTgian(data[5]);
        if (!batDau.has_value()) {
            std::cerr << "Dong " << i << ": Ngay bat dau khong hop le!\n";
            continue;
        }
        if (!ketThuc.has_value()) {
            std::cerr << "Dong " << i << ": Ngay ket thuc khong hop le!\n";
            continue;
        }
        DangKyVeThang veth{data[0], data[1], data[2], docLoaiPT(data[3]), batDau.value(), ketThuc.value()}; //nhớ sửa chỗ hàm tạo cho phí của vé tháng là cố định
        danhSachVeThang.push_back(veth);
    }

}

void BaiDoXe::luuDuLieuCSV() const {
    //ghi ra ViTri.csv
    std::ofstream fileViTri("ViTri.csv");
    if (! fileViTri.is_open())
        throw LoiDuLieuKhongHopLe("Khong mo duoc file ViTri.csv");
    fileViTri << "OTo;MoTo;XeTai\n";
    int oto, moto, xetai;
    LoaiPhuongTien loai;
    oto=moto=xetai=0;
    for (const auto& obj : danhSachViTri) {
        loai=obj.layLoaiChoPhep();
        if (loai == LoaiPhuongTien::O_TO)       
            oto++;
        else if (loai == LoaiPhuongTien::MO_TO) 
            moto++;
        else
            xetai++;
    }
    fileViTri << oto << ';' << moto << ';' << xetai;
    //ghi ra VeGui.csv
    std::ofstream fileVe("VeGui.csv");
    if (! fileVe.is_open()) {
        throw LoiDuLieuKhongHopLe("Khong mo duoc file VeGui.csv!");
    }
    fileVe << "maVe;bienSo;loaiXe;maViTri;gioVao;gioRa;donGiaGio;phiGuiXe;dungVeThang;trangThai\n";
    for (const auto& obj : danhSachVe) {
        fileVe << obj.layMaVe() << ';' << obj.layBienSo() << ';' << tenLoaiPhuongTien(obj.layLoaiXe()) << ';'
             << obj.layMaViTri() << ';' << obj.layGioVao() << ';';
        if (obj.layGioRa().has_value())
            fileVe << obj.layGioRa().value(); 
        fileVe << ';' << obj.layDonGiaGio() << ';' << obj.layPhiGuiXe() << ';' << obj.coDungVeThang() << ';'
             << tenTrangThaiVe(obj.layTrangThai()) << '\n';
    }
    //ghi ra VeThang.csv
    std::ofstream fileVeThang("VeThang.csv");
    if (! fileVeThang.is_open()) {
        throw LoiDuLieuKhongHopLe("Khong mo duoc file VeThang.csv!");
    }
    fileVeThang << "maDangKy;bienSo;tenKhachHang;loaiXe;ngayBatDau;ngayHetHan;phiThang\n";
    for (const auto& obj : danhSachVeThang) {
        fileVeThang << obj.layMaDangKy() << ';' 
                    << obj.layBienSo() << ';' 
                    << obj.layTenKhachHang() << ';'
                    << tenLoaiPhuongTien(obj.layLoaiXe()) << ';' 
                    << obj.layNgayBatDau() << ';' 
                    << obj.layNgayHetHan() << ';' 
                    << obj.layPhiThang() << '\n';
    }
    //kiểm tra ghi
    fileViTri.close();
    fileVe.close();
    fileVeThang.close();

    if (!fileViTri || !fileVe || !fileVeThang) {
        throw LoiDuLieuKhongHopLe(
            "Khong the ghi day du du lieu CSV!"
        );
    }
}

std::vector<VeGuiXe> BaiDoXe::xemLichSuXe(const NguoiDung& nguoiThaoTac, const std::string& bienSo) const {
    const auto bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (!nguoiThaoTac.duocXemBienSo(bienSoChuan))
        throw LoiKhongDuQuyen("Khong co quyen xem bien so");
    std::vector<VeGuiXe> kq;
    for (const auto& ve : danhSachVe) {
        if (ve.layBienSo() == bienSoChuan)
            kq.push_back(ve);
    }
    return kq;
}

TienTe BaiDoXe::thongKeDoanhThu(const NguoiDung& nguoiThaoTac, KyThongKe kyThongKe, MocThoiGian mocThamChieu) const {
    if (! nguoiThaoTac.coQuyenQuanLy())
        throw LoiKhongDuQuyen("Ban khong co quyen xem doanh thu!");
    std::chrono::year_month_day ymd{std::chrono::floor<std::chrono::days>(mocThamChieu)};
    MocThoiGian mocBatDau, mocKetThuc;
    switch (kyThongKe) {
        case KyThongKe::THEO_NGAY:
            mocBatDau = std::chrono::sys_days{ymd.year() / ymd.month() / ymd.day()};
            mocKetThuc = mocBatDau + std::chrono::days{1};
            break;
        case KyThongKe::THEO_THANG:
            mocBatDau = std::chrono::sys_days{ymd.year() / ymd.month() / 1};
            mocKetThuc = std::chrono::sys_days{(ymd.year() / ymd.month() + std::chrono::months{1}) / 1}; //lấy tháng năm của mốc bắt đầu rồi mới cộng 1 tháng vào
            break;
        case KyThongKe::THEO_NAM:
            mocBatDau = std::chrono::sys_days{ymd.year() / 1 / 1};
            mocKetThuc = std::chrono::sys_days{(ymd.year() + std::chrono::years{1}) / 1 / 1}; //lấy năm của mốc bắt đầu rồi mới cộng 1 năm vào
            break;
        default:
            throw LoiDuLieuKhongHopLe("Ky thong ke khong hop le!");
    }
    TienTe doanhThu=0;
    for (const auto& ve: danhSachVe) {
        if (ve.layTrangThai() != TrangThaiVe::DA_THANH_TOAN)
            continue;

        const auto& gioRa = ve.layGioRa();
        if (gioRa && *gioRa >= mocBatDau && *gioRa < mocKetThuc) {
            doanhThu += ve.layPhiGuiXe();
        }
    }
    if (kyThongKe != KyThongKe::THEO_NGAY) {
    for (const auto& veThang : danhSachVeThang) {
        auto batDau = std::max(mocBatDau, veThang.layNgayBatDau());
        auto ketThuc = std::min(mocKetThuc, veThang.layNgayHetHan());

        if (batDau >= ketThuc)
            continue;
        
        std::chrono::year_month_day dau{std::chrono::floor<std::chrono::days>(batDau)};
        std::chrono::year_month_day cuoi{std::chrono::floor<std::chrono::days>(ketThuc)};
        auto soThang = ((cuoi.year() / cuoi.month()) - (dau.year() / dau.month())).count();

        doanhThu += veThang.layPhiThang() * soThang;
    }
}
    return doanhThu;
}