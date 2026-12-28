#include "BaiDoXe.h"
#include "NgoaiLe.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <utility>

TienTe TinhPhiTheoGio::tinhPhi(const VeGuiXe&, MocThoiGian) const {
    return 0;
}

TinhPhiCoTranNgay::TinhPhiCoTranNgay(long long soGioTran)
    : soGioTran(soGioTran) {}

TienTe TinhPhiCoTranNgay::tinhPhi(const VeGuiXe&, MocThoiGian) const {
    return 0;
}

ViTriDo::ViTriDo(std::string maViTri, LoaiPhuongTien loaiChoPhep)
    : maViTri(std::move(maViTri)), loaiChoPhep(loaiChoPhep) {}

void ViTriDo::ganXe(PhuongTien& xe) {
    xeHienTai = &xe;
}

void ViTriDo::giaiPhongXe() noexcept {
    xeHienTai = nullptr;
}

VeGuiXe::VeGuiXe(const std::string& maVe,
                 const std::string& bienSo,
                 LoaiPhuongTien loaiXe,
                 const std::string& maViTri,
                 MocThoiGian gioVao,
                 TienTe donGiaGio,
                 bool dungVeThang)
    : maVe(maVe),
      bienSo(bienSo),
      loaiXe(loaiXe),
      maViTri(maViTri),
      gioVao(gioVao),
      donGiaGio(donGiaGio),
      dungVeThang(dungVeThang) {}

void VeGuiXe::dongVe(MocThoiGian thoiDiemRa, TienTe phi) {
    gioRa = thoiDiemRa;
    phiGuiXe = phi;
    trangThai = TrangThaiVe::DA_THANH_TOAN;
}

void VeGuiXe::huyVe() {
    trangThai = TrangThaiVe::DA_HUY;
}

const std::string& VeGuiXe::layMaVe() const noexcept { return maVe; }

const std::string& VeGuiXe::layBienSo() const noexcept { return bienSo; }

LoaiPhuongTien VeGuiXe::layLoaiXe() const noexcept { return loaiXe; }

const std::string& VeGuiXe::layMaViTri() const noexcept { return maViTri; }

MocThoiGian VeGuiXe::layGioVao() const noexcept { return gioVao; }

const std::optional<MocThoiGian>& VeGuiXe::layGioRa() const noexcept { return gioRa; }

TienTe VeGuiXe::layDonGiaGio() const noexcept { return donGiaGio; }

TienTe VeGuiXe::layPhiGuiXe() const noexcept { return phiGuiXe; }

bool VeGuiXe::coDungVeThang() const noexcept { return dungVeThang; }

TrangThaiVe VeGuiXe::layTrangThai() const noexcept { return trangThai; }

BaiDoXe::BaiDoXe(std::unique_ptr<IChienLuocTinhPhi> chienLuoc, std::string duongDanDuLieu)
    : chienLuocTinhPhiGio(std::move(chienLuoc)),
      duongDanDuLieu(std::move(duongDanDuLieu)) {}

void BaiDoXe::datChienLuocTinhPhiGio(std::unique_ptr<IChienLuocTinhPhi> chienLuoc) {
    chienLuocTinhPhiGio = std::move(chienLuoc);
}

void BaiDoXe::themViTri(const std::string& maViTri, LoaiPhuongTien loaiChoPhep) {
    danhSachViTri.emplace_back(maViTri, loaiChoPhep);
}

std::string BaiDoXe::tiepNhanXe(const NguoiDung& /*nguoiDung*/,
                                std::unique_ptr<PhuongTien> /*phuongTien*/,
                                MocThoiGian /*gioVao*/) {
    throw std::runtime_error("Chua ghep module tiepNhanXe (TV1).");
}

TienTe BaiDoXe::traXe(const NguoiDung& /*nguoiDung*/,
                      const std::string& /*maVe*/,
                      MocThoiGian /*gioRa*/) {
    throw std::runtime_error("Chua ghep module traXe (TV1).");
}

TienTe BaiDoXe::traXeMatVe(const NguoiDung& /*nguoiDung*/,
                           const std::string& /*bienSo*/,
                           MocThoiGian /*gioRa*/) {
    throw std::runtime_error("Chua ghep module traXeMatVe (TV1/TV2).");
}

void BaiDoXe::huyVe(const NguoiDung& /*nguoiDung*/, const std::string& /*maVe*/) {
    throw std::runtime_error("Chua ghep module huyVe (TV1).");
}

std::vector<VeGuiXe> BaiDoXe::xemLichSuXe(const NguoiDung& /*nguoiDung*/,
                                          const std::string& /*bienSo*/) const {
    return {};
}

TienTe BaiDoXe::thongKeDoanhThu(const NguoiDung& /*nguoiDung*/,
                                KyThongKe /*ky*/,
                                MocThoiGian /*moc*/) const {
    return 0;
}

void BaiDoXe::luuDuLieuCSV() const {
    if (duongDanDuLieu.empty()) {
        return;
    }
    std::filesystem::path thuMuc(duongDanDuLieu);
    std::filesystem::create_directories(thuMuc);

    std::ofstream out(thuMuc / "ve_thang.csv", std::ios::trunc);
    if (!out.is_open()) {
        return;
    }

    out << "maDangKy,bienSo,maKhachHang,loaiXe,ngayBatDauEpoch,ngayHetHanEpoch,phiThang\n";
    for (const auto& ve : danhSachVeThang) {
        out << ve.layMaDangKy() << ','
            << ve.layBienSo() << ','
            << ve.layMaKhachHang() << ','
            << loaiPhuongTienToString(ve.layLoaiXe()) << ','
            << ve.layNgayBatDau().time_since_epoch().count() << ','
            << ve.layNgayHetHan().time_since_epoch().count() << ','
            << ve.layPhiThang() << '\n';
    }
}

void BaiDoXe::docDuLieuCSV() {
    if (duongDanDuLieu.empty()) {
        return;
    }
    std::filesystem::path filePath = std::filesystem::path(duongDanDuLieu) / "ve_thang.csv";
    if (!std::filesystem::exists(filePath)) {
        return;
    }

    std::ifstream in(filePath);
    if (!in.is_open()) {
        return;
    }

    danhSachVeThang.clear();
    std::string dong;
    std::getline(in, dong); // Bo qua dong tieu de

    while (std::getline(in, dong)) {
        if (dong.empty()) {
            continue;
        }
        std::stringstream ss(dong);
        std::string maDangKy, bienSo, maKH, loaiStr, batDauStr, hetHanStr, phiStr;

        if (!std::getline(ss, maDangKy, ',')) continue;
        if (!std::getline(ss, bienSo, ',')) continue;
        if (!std::getline(ss, maKH, ',')) continue;
        if (!std::getline(ss, loaiStr, ',')) continue;
        if (!std::getline(ss, batDauStr, ',')) continue;
        if (!std::getline(ss, hetHanStr, ',')) continue;
        if (!std::getline(ss, phiStr, ',')) continue;

        MocThoiGian ngayBatDau{std::chrono::seconds{std::stoll(batDauStr)}};
        MocThoiGian ngayHetHan{std::chrono::seconds{std::stoll(hetHanStr)}};
        TienTe phiThang = std::stoll(phiStr);

        danhSachVeThang.emplace_back(
            maDangKy,
            bienSo,
            maKH,
            stringToLoaiPhuongTien(loaiStr),
            ngayBatDau,
            ngayHetHan,
            phiThang);
    }
}