#pragma once

#include "IChienLuocTinhPhi.h"

class TinhPhiTheoGio final : public IChienLuocTinhPhi
{
public:
    TienTe tinhPhi(const VeGuiXe &ve, MocThoiGian gioRa) const override;
};