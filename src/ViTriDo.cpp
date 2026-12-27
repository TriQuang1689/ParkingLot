#include "ViTriDo.h"
#include "NgoaiLe.h"
#include "PhuongTien.h"
#include <algorithm>
#include <cctype>
#include <utility>

namespace {
    bool laChuoiRong(const std::string& chuoi) {
        return std::all_of(chuoi.begin(), chuoi.end(), [](unsigned char kyTu) {
            return std::isspace(kyTu) != 0;
        });
    }
}

ViTriDo::ViTriDo(std::string maViTri, LoaiPhuongTien loaiChoPhep)
    : maViTri{std::move(maViTri)}, loaiChoPhep{loaiChoPhep} {
    if (laChuoiRong(this->maViTri)) {
        throw LoiDuLieuKhongHopLe("Ma vi tri khong duoc rong");
    }
}

void ViTriDo::ganXe(PhuongTien& xe) {
    if (!conTrong()) {
        throw LoiHetCho("Vi tri " + maViTri + " da co xe do");
    }

    if (xe.layLoaiXe() != loaiChoPhep) {
        throw LoiDuLieuKhongHopLe("Loai xe khong phu hop voi vi tri " + maViTri);
    }

    xeHienTai = &xe;
}

void ViTriDo::giaiPhongXe() noexcept {
    xeHienTai = nullptr;
}
