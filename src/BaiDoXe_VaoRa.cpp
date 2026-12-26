#include "BaiDoXe.h"
#include "NgoaiLe.h"
#include "NguoiDung.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <utility>

namespace {
    bool laChuoiRong(const std::string& chuoi) {
        return std::all_of(chuoi.begin(), chuoi.end(), [](unsigned char kyTu) {
            return std::isspace(kyTu) != 0;
        });
    }

    std::string taoMaVeMoi(const std::vector<VeGuiXe>& danhSachVe) {
        std::size_t soThuTu = danhSachVe.size() + 1;

        while (true) {
            std::ostringstream oss;
            oss << "VE" << std::setw(4) << std::setfill('0') << soThuTu;
            std::string ungVien = oss.str();

            bool biTrung = std::any_of(danhSachVe.begin(), danhSachVe.end(),
                                       [&ungVien](const VeGuiXe& ve) {
                                           return ve.layMaVe() == ungVien;
                                       });
            if (!biTrung) {
                return ungVien;
            }

            ++soThuTu;
        }
    }
}

BaiDoXe::BaiDoXe(std::unique_ptr<IChienLuocTinhPhi> chienLuoc, std::string duongDanDuLieu)
    : chienLuocTinhPhiGio{std::move(chienLuoc)},
      duongDanDuLieu{std::move(duongDanDuLieu)} {
    if (chienLuocTinhPhiGio == nullptr) {
        throw LoiDuLieuKhongHopLe("Chien luoc tinh phi khong duoc rong");
    }

    if (laChuoiRong(this->duongDanDuLieu)) {
        throw LoiDuLieuKhongHopLe("Duong dan du lieu khong duoc rong");
    }
}

void BaiDoXe::themViTri(const std::string& maViTri, LoaiPhuongTien loaiChoPhep) {
    if (laChuoiRong(maViTri)) {
        throw LoiDuLieuKhongHopLe("Ma vi tri khong duoc rong");
    }

    bool daTonTai = std::any_of(danhSachViTri.begin(), danhSachViTri.end(),
                                [&maViTri](const ViTriDo& viTri) {
                                    return viTri.layMaViTri() == maViTri;
                                });
    if (daTonTai) {
        throw LoiDuLieuKhongHopLe("Ma vi tri da ton tai: " + maViTri);
    }

    danhSachViTri.emplace_back(maViTri, loaiChoPhep);
}

std::string BaiDoXe::tiepNhanXe(const NguoiDung& nguoiThaoTac,
                                std::unique_ptr<PhuongTien> xe,
                                MocThoiGian gioVao) {
    if (!nguoiThaoTac.coQuyenQuanLy()) {
        throw LoiKhongDuQuyen("Chi nhan vien quan ly moi duoc tiep nhan xe");
    }

    if (xe == nullptr) {
        throw LoiDuLieuKhongHopLe("Thong tin phuong tien khong hop le");
    }

    const std::string bienSo = PhuongTien::chuanHoaBienSo(xe->layBienSo());
    if (laChuoiRong(bienSo)) {
        throw LoiDuLieuKhongHopLe("Bien so phuong tien khong hop le");
    }

    if (xeDangGui.find(bienSo) != xeDangGui.end()) {
        throw LoiDuLieuKhongHopLe("Phuong tien bien so " + bienSo + " dang gui trong bai");
    }

    auto viTriIt = std::find_if(danhSachViTri.begin(), danhSachViTri.end(),
                                [&xe](const ViTriDo& viTri) {
                                    return viTri.conTrong() &&
                                           viTri.layLoaiChoPhep() == xe->layLoaiXe();
                                });
    if (viTriIt == danhSachViTri.end()) {
        throw LoiHetCho("Khong con vi tri trong phu hop cho loai xe nay");
    }

    const bool dungVeThang = kiemTraVeThangConHan(bienSo, gioVao);
    const std::string maVe = taoMaVeMoi(danhSachVe);
    VeGuiXe veMoi(maVe, bienSo, xe->layLoaiXe(), viTriIt->layMaViTri(), gioVao,
                  xe->layDonGiaGio(), dungVeThang);

    PhuongTien& thamChieuXe = *xe;
    viTriIt->ganXe(thamChieuXe);
    xeDangGui.emplace(bienSo, std::move(xe));
    danhSachVe.push_back(std::move(veMoi));

    luuDuLieuCSV();
    return maVe;
}

TienTe BaiDoXe::traXe(const NguoiDung& nguoiThaoTac,
                      const std::string& maVe,
                      MocThoiGian gioRa) {
    if (!nguoiThaoTac.coQuyenQuanLy()) {
        throw LoiKhongDuQuyen("Chi nhan vien quan ly moi duoc tra xe");
    }

    auto veIt = std::find_if(danhSachVe.begin(), danhSachVe.end(),
                             [&maVe](const VeGuiXe& ve) {
                                 return ve.layMaVe() == maVe;
                             });
    if (veIt == danhSachVe.end()) {
        throw LoiVeKhongHopLe("Khong tim thay ma ve: " + maVe);
    }

    if (veIt->layTrangThai() != TrangThaiVe::DANG_GUI) {
        throw LoiVeKhongHopLe("Ve " + maVe + " khong o trang thai dang gui");
    }

    TienTe phiThanhToan = 0;
    if (!veIt->coDungVeThang()) {
        if (chienLuocTinhPhiGio == nullptr) {
            throw LoiDuLieuKhongHopLe("Chua thiet lap chien luoc tinh phi");
        }
        phiThanhToan = chienLuocTinhPhiGio->tinhPhi(*veIt, gioRa);
    }

    veIt->dongVe(gioRa, phiThanhToan);

    auto viTriIt = std::find_if(danhSachViTri.begin(), danhSachViTri.end(),
                                [&veIt](const ViTriDo& viTri) {
                                    return viTri.layMaViTri() == veIt->layMaViTri();
                                });
    if (viTriIt != danhSachViTri.end()) {
        viTriIt->giaiPhongXe();
    }

    xeDangGui.erase(veIt->layBienSo());

    luuDuLieuCSV();
    return veIt->layPhiGuiXe();
}

void BaiDoXe::huyVe(const NguoiDung& nguoiThaoTac, const std::string& maVe) {
    if (!nguoiThaoTac.coQuyenQuanLy()) {
        throw LoiKhongDuQuyen("Chi nhan vien quan ly moi duoc huy ve");
    }

    auto veIt = std::find_if(danhSachVe.begin(), danhSachVe.end(),
                             [&maVe](const VeGuiXe& ve) {
                                 return ve.layMaVe() == maVe;
                             });
    if (veIt == danhSachVe.end()) {
        throw LoiVeKhongHopLe("Khong tim thay ma ve: " + maVe);
    }

    if (veIt->layTrangThai() != TrangThaiVe::DANG_GUI) {
        throw LoiVeKhongHopLe("Chi duoc huy ve dang gui: " + maVe);
    }

    veIt->huyVe();

    auto viTriIt = std::find_if(danhSachViTri.begin(), danhSachViTri.end(),
                                [&veIt](const ViTriDo& viTri) {
                                    return viTri.layMaViTri() == veIt->layMaViTri();
                                });
    if (viTriIt != danhSachViTri.end()) {
        viTriIt->giaiPhongXe();
    }

    xeDangGui.erase(veIt->layBienSo());

    luuDuLieuCSV();
}
