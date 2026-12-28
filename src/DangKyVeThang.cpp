#include "DangKyVeThang.h"
#include "NgoaiLe.h"
#include "PhuongTien.h"

#include <utility>

DangKyVeThang::DangKyVeThang(std::string maDangKy,
                             std::string bienSo,
                             std::string maKhachHang,
                             LoaiPhuongTien loaiXe,
                             MocThoiGian ngayBatDau,
                             MocThoiGian ngayHetHan,
                             TienTe phiThang)
    : maDangKy(std::move(maDangKy)),
      bienSo(PhuongTien::chuanHoaBienSo(bienSo)),
      maKhachHang(std::move(maKhachHang)),
      loaiXe(loaiXe),
      ngayBatDau(ngayBatDau),
      ngayHetHan(ngayHetHan),
      phiThang(phiThang) {
    if (this->maDangKy.empty()) {
        throw LoiDuLieuKhongHopLe("Ma dang ky ve thang khong duoc de trong.");
    }
    if (this->bienSo.empty()) {
        throw LoiDuLieuKhongHopLe("Bien so dang ky ve thang khong duoc de trong.");
    }
    if (this->maKhachHang.empty()) {
        throw LoiDuLieuKhongHopLe("Ma khach hang dang ky ve thang khong duoc de trong.");
    }
    if (this->ngayHetHan <= this->ngayBatDau) {
        throw LoiDuLieuKhongHopLe("Ngay het han phai lon hon ngay bat dau.");
    }
    if (this->phiThang < 0) {
        throw LoiDuLieuKhongHopLe("Phi ve thang khong duoc am.");
    }
}

bool DangKyVeThang::conHieuLuc(MocThoiGian thoiDiem) const {
    return thoiDiem >= ngayBatDau && thoiDiem <= ngayHetHan;
}

bool DangKyVeThang::sapHetHan(MocThoiGian thoiDiem, int soNgayCanhBao) const {
    if (soNgayCanhBao < 0) {
        throw LoiDuLieuKhongHopLe("So ngay canh bao khong duoc am.");
    }
    if (!conHieuLuc(thoiDiem)) {
        return false;
    }
    auto thoiGianConLai = ngayHetHan - thoiDiem;
    return thoiGianConLai <= std::chrono::days{soNgayCanhBao};
}

void DangKyVeThang::giaHan(int soThang, TienTe phiThem) {
    if (soThang <= 0) {
        throw LoiDuLieuKhongHopLe("So thang gia han phai lon hon 0.");
    }
    if (phiThem < 0) {
        throw LoiDuLieuKhongHopLe("Phi gia han khong duoc am.");
    }
    // Quy uoc 1 thang = 30 ngay theo MocThoiGian (sys_seconds)
    ngayHetHan += std::chrono::days{30LL * soThang};
    phiThang += phiThem;
}

const std::string& DangKyVeThang::layMaDangKy() const noexcept {
    return maDangKy;
}

const std::string& DangKyVeThang::layBienSo() const noexcept {
    return bienSo;
}

const std::string& DangKyVeThang::layMaKhachHang() const noexcept {
    return maKhachHang;
}

LoaiPhuongTien DangKyVeThang::layLoaiXe() const noexcept {
    return loaiXe;
}

MocThoiGian DangKyVeThang::layNgayBatDau() const noexcept {
    return ngayBatDau;
}

MocThoiGian DangKyVeThang::layNgayHetHan() const noexcept {
    return ngayHetHan;
}

TienTe DangKyVeThang::layPhiThang() const noexcept {
    return phiThang;
}
