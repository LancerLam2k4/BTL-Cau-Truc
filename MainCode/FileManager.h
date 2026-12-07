
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Models.h"
#include "DanhSach.h"

// Doc du lieu tu ba file TXT
bool docTatCaDuLieu(
    DanhSach<DienThoai>& dsDT,
    DanhSach<KhachHang>& dsKH,
    DanhSach<HoaDon>& dsHD
);

// Luu du lieu vao ba file TXT
bool luuTatCaDuLieu(
    DanhSach<DienThoai>& dsDT,
    DanhSach<KhachHang>& dsKH,
    DanhSach<HoaDon>& dsHD
);

#endif
