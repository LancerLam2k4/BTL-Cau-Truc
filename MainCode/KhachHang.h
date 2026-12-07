
#ifndef KHACHHANG_H
#define KHACHHANG_H

#include "Models.h"
#include "DanhSach.h"

// Nhập và hiển thị
void nhapDanhSachKhachHang(DanhSach<KhachHang>& ds);
void inDanhSachKhachHang(DanhSach<KhachHang>& ds);

// Thêm, sửa, xóa
void themKhachHang(DanhSach<KhachHang>& ds);
void suaKhachHang(DanhSach<KhachHang>& ds);
void xoaKhachHang(
    DanhSach<KhachHang>& ds,
    DanhSach<HoaDon>& dsHoaDon
);

// Kiểm tra mã khách hàng
bool kiemTraMaKH(DanhSach<KhachHang>& ds, string ma);

// Tìm kiếm
void timKhachHangTheoMa(DanhSach<KhachHang>& ds);
void timKhachHangTheoTen(DanhSach<KhachHang>& ds);
void timKhachHangTheoSDT(DanhSach<KhachHang>& ds);

// Sắp xếp
void sapXepKhachHangTheoTen(DanhSach<KhachHang>& ds);
void sapXepKhachHangTheoMa(DanhSach<KhachHang>& ds);

// Thống kê
void demSoKhachHang(DanhSach<KhachHang>& ds);
void thongKeKhachHangTheoDiaChi(DanhSach<KhachHang>& ds);

#endif
