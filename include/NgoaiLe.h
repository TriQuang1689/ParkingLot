#pragma once

#include <stdexcept>

class LoiHetCho : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;     
};

class LoiVeKhongHopLe : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class LoiKhongDuQuyen : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class LoiDuLieuKhongHopLe : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};