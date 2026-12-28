#pragma once

#include <string>
#include <vector>

class NguoiDung {
private:
    std::string maNguoiDung;
    std::string hoTen;

public:
    NguoiDung(std::string maNguoiDung, std::string hoTen);
    virtual ~NguoiDung() = default;

    virtual bool coQuyenQuanLy() const = 0;
    virtual bool duocXemBienSo(const std::string& bienSo) const = 0;

    const std::string& layMaNguoiDung() const noexcept;
    const std::string& layHoTen() const noexcept;
};

class KhachHang : public NguoiDung {
private:
    std::string soDienThoai;
    std::vector<std::string> danhSachBienSo;

public:
    KhachHang(std::string maNguoiDung,
              std::string hoTen,
              std::string soDienThoai,
              std::vector<std::string> danhSachBienSo = {});

    void themBienSo(const std::string& bienSo);
    bool coQuyenQuanLy() const override;
    bool duocXemBienSo(const std::string& bienSo) const override;

    const std::string& laySoDienThoai() const noexcept;
    const std::vector<std::string>& layDanhSachBienSo() const noexcept;
};

class NhanVienQuanLy : public NguoiDung {
private:
    std::string caLamViec;

public:
    NhanVienQuanLy(std::string maNguoiDung,
                   std::string hoTen,
                   std::string caLamViec);

    bool coQuyenQuanLy() const override;
    bool duocXemBienSo(const std::string& bienSo) const override;

    const std::string& layCaLamViec() const noexcept;
};
