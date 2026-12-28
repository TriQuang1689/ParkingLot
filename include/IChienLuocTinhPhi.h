#pragma once

#include "KieuDuLieu.h"

class VeGuiXe;

class IChienLuocTinhPhi {
public:
    virtual ~IChienLuocTinhPhi() = default;
    virtual TienTe tinhPhi(const VeGuiXe& ve, MocThoiGian gioRa) const = 0;
};