#include "BaiDoXe.h"
#include "LuuTruCSV.h"
#include "NgoaiLe.h"
#include <iomanip>
#include <sstream>
#include <utility>

namespace
{
    std::string taoMaVeMoi(const std::vector<VeGuiXe>& danhSachVe)
    {
        const std::size_t soThuTu = danhSachVe.size() + 1;
        std::ostringstream oss;
        oss << "VE" << std::setw(4) << std::setfill('0') << soThuTu;
        return oss.str();
    }

    void giaiPhongViTriVaXe(std::vector<ViTriDo>& danhSachViTri,
                            std::unordered_map<std::string, std::unique_ptr<PhuongTien>>& xeDangGui,
                            const std::string& maViTri,
                            const std::string& bienSo)
    {
        for (ViTriDo& viTri : danhSachViTri)
        {
            if (viTri.layMaViTri() == maViTri)
            {
                viTri.giaiPhongXe();
                break;
            }
        }

        xeDangGui.erase(bienSo);
    }
}

void BaiDoXe::themViTri(const std::string& maViTri, LoaiPhuongTien loaiChoPhep)
{
    if (laChuoiRong(maViTri))
    {
        throw LoiDuLieuKhongHopLe("Ma vi tri khong duoc rong");
    }

    for (const ViTriDo& viTri : danhSachViTri)
    {
        if (viTri.layMaViTri() == maViTri)
        {
            throw LoiDuLieuKhongHopLe("Ma vi tri da ton tai: " + maViTri);
        }
    }

    danhSachViTri.emplace_back(maViTri, loaiChoPhep);
}

const std::vector<ViTriDo>& BaiDoXe::layDanhSachViTri() const noexcept
{
    return danhSachViTri;
}

std::string BaiDoXe::tiepNhanXe(std::unique_ptr<PhuongTien> xe, MocThoiGian gioVao)
{
    if (xe == nullptr)
    {
        throw LoiDuLieuKhongHopLe("Thong tin phuong tien khong hop le");
    }

    const std::string bienSo = PhuongTien::chuanHoaBienSo(xe->layBienSo());
    if (laChuoiRong(bienSo))
    {
        throw LoiDuLieuKhongHopLe("Bien so phuong tien khong hop le");
    }

    if (xeDangGui.find(bienSo) != xeDangGui.end())
    {
        throw LoiDuLieuKhongHopLe("Phuong tien bien so " + bienSo + " dang gui trong bai");
    }

    bool dungVeThang = false;
    const std::optional<DangKyVeThang> veThangOpt = xemThongTinVeThang(bienSo);
    if (veThangOpt.has_value() && veThangOpt->conHieuLuc(gioVao))
    {
        if (veThangOpt->layLoaiXe() != xe->layLoaiXe())
        {
            throw LoiDuLieuKhongHopLe("Loai xe khong khop voi dang ky ve thang cua bien so " + bienSo);
        }
        dungVeThang = true;
    }

    ViTriDo* viTriTrong = nullptr;
    for (ViTriDo& viTri : danhSachViTri)
    {
        if (viTri.conTrong() && viTri.layLoaiChoPhep() == xe->layLoaiXe())
        {
            viTriTrong = &viTri;
            break;
        }
    }

    if (viTriTrong == nullptr)
    {
        throw LoiHetCho("Khong con vi tri trong phu hop cho loai xe nay");
    }

    const std::string maVe = taoMaVeMoi(danhSachVe);
    VeGuiXe veMoi{maVe, bienSo, xe->layLoaiXe(), viTriTrong->layMaViTri(),
                  gioVao, xe->layDonGiaGio(), dungVeThang};

    PhuongTien& thamChieuXe = *xe;
    viTriTrong->ganXe(thamChieuXe);
    xeDangGui.emplace(bienSo, std::move(xe));
    danhSachVe.push_back(std::move(veMoi));

    LuuTruCSV::luuDuLieu(*this);
    return maVe;
}

TienTe BaiDoXe::traXe(const std::string& maVe, MocThoiGian gioRa)
{
    VeGuiXe* veCanTra = nullptr;
    for (VeGuiXe& ve : danhSachVe)
    {
        if (ve.layMaVe() == maVe)
        {
            veCanTra = &ve;
            break;
        }
    }

    if (veCanTra == nullptr)
    {
        throw LoiVeKhongHopLe("Khong tim thay ma ve: " + maVe);
    }

    if (!veCanTra->dangGui())
    {
        throw LoiVeKhongHopLe("Ve " + maVe + " da thanh toan truoc do");
    }

    const TienTe phiThanhToan = veCanTra->tinhPhi(gioRa);
    veCanTra->dongVe(gioRa, phiThanhToan);

    giaiPhongViTriVaXe(danhSachViTri, xeDangGui, veCanTra->layMaViTri(), veCanTra->layBienSo());

    LuuTruCSV::luuDuLieu(*this);
    return veCanTra->layPhiGuiXe();
}

TienTe BaiDoXe::traXeMatVe(const std::string& bienSo, MocThoiGian gioRa)
{
    const std::string bienSoChuan = PhuongTien::chuanHoaBienSo(bienSo);
    if (bienSoChuan.empty())
    {
        throw LoiDuLieuKhongHopLe("Bien so phuong tien khong duoc rong");
    }

    VeGuiXe* veCanTra = nullptr;
    for (VeGuiXe& ve : danhSachVe)
    {
        if (ve.layBienSo() == bienSoChuan && ve.dangGui())
        {
            veCanTra = &ve;
            break;
        }
    }

    if (veCanTra == nullptr)
    {
        throw LoiVeKhongHopLe("Khong tim thay ve dang gui cho bien so: " + bienSoChuan);
    }

    constexpr TienTe PHI_PHAT_MAT_VE = 50000;
    const TienTe tongPhi = veCanTra->tinhPhi(gioRa) + PHI_PHAT_MAT_VE;
    veCanTra->dongVe(gioRa, tongPhi);

    giaiPhongViTriVaXe(danhSachViTri, xeDangGui, veCanTra->layMaViTri(), bienSoChuan);

    LuuTruCSV::luuDuLieu(*this);
    return veCanTra->layPhiGuiXe();
}

std::vector<ViTriDo> BaiDoXe::locViTriTheoLoai(LoaiPhuongTien loaiXe) const
{
    std::vector<ViTriDo> ketQua;

    for (const ViTriDo& viTri : danhSachViTri)
    {
        if (viTri.layLoaiChoPhep() == loaiXe)
        {
            ketQua.push_back(viTri);
        }
    }

    return ketQua;
}
