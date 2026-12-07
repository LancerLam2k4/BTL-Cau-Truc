
#ifndef HOADON_H
#define HOADON_H

#include "Models.h"
#include "DanhSach.h"

// Nhập và hiển thị
void nhapDanhSachHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<KhachHang>& dsKH,
    DanhSach<DienThoai>& dsDT
);

void inDanhSachHoaDon(DanhSach<HoaDon>& dsHD);

// Thêm, sửa, xóa
void themHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<KhachHang>& dsKH,
    DanhSach<DienThoai>& dsDT
);

void suaHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<DienThoai>& dsDT
);

void xoaHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<DienThoai>& dsDT
);

// Kiểm tra mã hóa đơn
bool kiemTraMaHD(DanhSach<HoaDon>& dsHD, string ma);

// Tìm kiếm
void timHoaDonTheoMa(DanhSach<HoaDon>& dsHD);
void timHoaDonTheoKhachHang(DanhSach<HoaDon>& dsHD);
void timHoaDonTheoDienThoai(DanhSach<HoaDon>& dsHD);

// Sắp xếp
void sapXepHoaDonTheoNgay(DanhSach<HoaDon>& dsHD);
void sapXepHoaDonTheoThanhTien(DanhSach<HoaDon>& dsHD);

// Tìm giá trị lớn nhất, nhỏ nhất
void timHoaDonGiaTriCaoNhat(DanhSach<HoaDon>& dsHD);
void timHoaDonGiaTriThapNhat(DanhSach<HoaDon>& dsHD);

// Thống kê
void tinhTongDoanhThu(DanhSach<HoaDon>& dsHD);
void tinhDoanhThuTrungBinh(DanhSach<HoaDon>& dsHD);
void demSoHoaDon(DanhSach<HoaDon>& dsHD);
void thongKeSoLuongDienThoaiDaBan(DanhSach<HoaDon>& dsHD);
void thongKeHoaDonTheoNgay(DanhSach<HoaDon>& dsHD);

#endif
