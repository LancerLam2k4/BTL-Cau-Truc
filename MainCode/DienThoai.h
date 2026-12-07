
#ifndef DIENTHOAI_H
#define DIENTHOAI_H

#include "Models.h"
#include "DanhSach.h"

// Nhap va in danh sach
void nhapDanhSach(DanhSach<DienThoai>& ds);
void inDanhSach(DanhSach<DienThoai>& ds);

// CRUD
void themDienThoai(DanhSach<DienThoai>& ds);
void suaDienThoai(DanhSach<DienThoai>& ds);
void xoaDienThoai(
    DanhSach<DienThoai>& ds,
    DanhSach<HoaDon>& dsHoaDon
);

// Tim kiem
void timTheoMa(DanhSach<DienThoai>& ds);
void timTheoTen(DanhSach<DienThoai>& ds);

// Sap xep
void sapXepTheoGiaTang(DanhSach<DienThoai>& ds);
void sapXepTheoGiaGiam(DanhSach<DienThoai>& ds);
void sapXepTheoTonKho(DanhSach<DienThoai>& ds);
void sapXepTheoTen(DanhSach<DienThoai>& ds);

// Tim kiem
void timGiaCaoNhat(DanhSach<DienThoai>& ds);
void timGiaThapNhat(DanhSach<DienThoai>& ds);
void timTonKhoNhieuNhat(DanhSach<DienThoai>& ds);
void timTonKhoItNhat(DanhSach<DienThoai>& ds);

void tinhTongTonKho(DanhSach<DienThoai>& ds);
void tinhGiaTrungBinh(DanhSach<DienThoai>& ds);
void demSoMauDienThoai(DanhSach<DienThoai>& ds);
void tinhGiaTriTonKho(DanhSach<DienThoai>& ds);
void demTheoHang(DanhSach<DienThoai>& ds);

// Thong ke
void thongKeTheoHang(DanhSach<DienThoai>& ds);
void thongKeGiaTren15Trieu(DanhSach<DienThoai>& ds);
void thongKeTonKhoDuoi5(DanhSach<DienThoai>& ds);
void thongKeTonKhoTren10(DanhSach<DienThoai>& ds);
void thongKeTheoKhoangGia(DanhSach<DienThoai>& ds);
// Kiem tra trung ma
bool kiemTraMa(DanhSach<DienThoai>& ds, string ma);

#endif
