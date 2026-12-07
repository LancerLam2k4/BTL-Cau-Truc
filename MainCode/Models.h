
#ifndef MODELS_H
#define MODELS_H

#include <iostream>
#include <string>

using namespace std;

// ==================================
struct DienThoai {
    string maDT;
    string tenDT;
    string hangSX;
    long long giaBan;
    int soLuong;
    string dungLuong;
};

// ==================================
struct KhachHang {
    string maKH;
    string hoTen;
    string soDienThoai;
    string diaChi;
};

// ==================================
struct HoaDon {
    string maHD;
    string maKH;
    string maDT;
    int soLuongMua;
    long long donGia;
    string ngayBan;
    
    long long thanhTien() const {
        return soLuongMua * donGia;
    }
};

#endif
