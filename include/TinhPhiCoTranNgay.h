#pragma once

#include "IChienLuocTinhPhi.h"

class TinhPhiCoTranNgay final : public IChienLuocTinhPhi {
private:
    long long soGioTran_ = 10;

public:
    explicit TinhPhiCoTranNgay(long long soGioTran = 10);
    long long laySoGioTran() const noexcept { return soGioTran_; }
    TienTe tinhPhi(const VeGuiXe& ve, MocThoiGian gioRa) const override;
};
