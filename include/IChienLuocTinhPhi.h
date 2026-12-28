#pragma once

#include "KieuDuLieu.h"

class VeGuiXe;

class IChienLuocTinhPhi {
public:
    virtual ~IChienLuocTinhPhi() = default;
    virtual TienTe tinhPhi(const VeGuiXe& ve, MocThoiGian gioRa) const = 0;
};

class TinhPhiTheoGio : public IChienLuocTinhPhi {
public:
    TienTe tinhPhi(const VeGuiXe& ve, MocThoiGian gioRa) const override;
};

class TinhPhiCoTranNgay : public IChienLuocTinhPhi {
private:
    long long soGioTran = 10;

public:
    explicit TinhPhiCoTranNgay(long long soGioTran = 10);
    TienTe tinhPhi(const VeGuiXe& ve, MocThoiGian gioRa) const override;
};
