
#include "HoaDon.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

// =====================================================
// CAC HAM HO TRO
// =====================================================

// Nhap chuoi khong rong
static string nhapChuoiHD(string thongBao) {
    string s;

    do {
        cout << thongBao;
        getline(cin, s);

        if (s.empty()) {
            cout << "Du lieu khong duoc de trong!\n";
        }
    } while (s.empty());

    return s;
}

// Nhap so nguyen
static int nhapSoNguyenHD(string thongBao) {
    int n;

    cout << thongBao;

    while (!(cin >> n)) {
        cout << "Du lieu khong hop le. Nhap lai: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return n;
}

// Tim khach hang theo ma
static KhachHang* layKhachHang(
    DanhSach<KhachHang>& dsKH,
    string ma
) {
    return dsKH.timKiem([&](KhachHang& kh) {
        return kh.maKH == ma;
    });
}

// Tim dien thoai theo ma
static DienThoai* layDienThoai(
    DanhSach<DienThoai>& dsDT,
    string ma
) {
    return dsDT.timKiem([&](DienThoai& dt) {
        return dt.maDT == ma;
    });
}

// In mot hoa don
static void inMotHoaDon(HoaDon& hd) {
    cout << "Ma hoa don: " << hd.maHD << '\n';
    cout << "Ma khach hang: " << hd.maKH << '\n';
    cout << "Ma dien thoai: " << hd.maDT << '\n';
    cout << "So luong mua: " << hd.soLuongMua << '\n';

    cout << "Don gia: "
         << fixed << setprecision(0)
         << hd.donGia << " VND\n";

    cout << "Ngay ban: " << hd.ngayBan << '\n';

    cout << "Thanh tien: "
         << hd.thanhTien() << " VND\n";
}

// =====================================================
// KIEM TRA MA HOA DON
// =====================================================

bool kiemTraMaHD(DanhSach<HoaDon>& dsHD, string ma) {
    return dsHD.timKiem([&](HoaDon& hd) {
        return hd.maHD == ma;
    }) != nullptr;
}

// =====================================================
// THEM HOA DON
// =====================================================

void themHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<KhachHang>& dsKH,
    DanhSach<DienThoai>& dsDT
) {
    if (dsKH.rong()) {
        cout << "Chua co khach hang. Khong the lap hoa don!\n";
        return;
    }

    if (dsDT.rong()) {
        cout << "Chua co dien thoai. Khong the lap hoa don!\n";
        return;
    }

    HoaDon hd;

    cout << "\n========== LAP HOA DON ==========\n";

    // Nhap ma hoa don
    do {
        hd.maHD = nhapChuoiHD("Nhap ma hoa don: ");

        if (kiemTraMaHD(dsHD, hd.maHD)) {
            cout << "Ma hoa don da ton tai!\n";
        }
    } while (kiemTraMaHD(dsHD, hd.maHD));

    // Kiem tra khach hang
    do {
        hd.maKH = nhapChuoiHD("Nhap ma khach hang: ");

        if (layKhachHang(dsKH, hd.maKH) == nullptr) {
            cout << "Khong ton tai khach hang nay!\n";
        }
    } while (layKhachHang(dsKH, hd.maKH) == nullptr);

    // Kiem tra dien thoai
    DienThoai* dt = nullptr;

    do {
        hd.maDT = nhapChuoiHD("Nhap ma dien thoai: ");

        dt = layDienThoai(dsDT, hd.maDT);

        if (dt == nullptr) {
            cout << "Khong ton tai dien thoai nay!\n";
        }
        else if (dt->soLuong <= 0) {
            cout << "Dien thoai nay da het hang!\n";
            dt = nullptr;
        }

    } while (dt == nullptr);

    cout << "Ten dien thoai: " << dt->tenDT << '\n';
    cout << "Gia ban hien tai: " << dt->giaBan << " VND\n";
    cout << "So luong ton kho: " << dt->soLuong << '\n';

    // Nhap so luong mua
    do {
        hd.soLuongMua = nhapSoNguyenHD("Nhap so luong mua: ");

        if (hd.soLuongMua <= 0) {
            cout << "So luong mua phai lon hon 0!\n";
        }
        else if (hd.soLuongMua > dt->soLuong) {
            cout << "Khong du hang trong kho!\n";
            cout << "So luong hien co: " << dt->soLuong << '\n';
        }

    } while (hd.soLuongMua <= 0 ||
             hd.soLuongMua > dt->soLuong);

    // Luu gia tai thoi diem lap hoa don
    hd.donGia = dt->giaBan;

    hd.ngayBan = nhapChuoiHD(
        "Nhap ngay ban (YYYY-MM-DD): "
    );

    // Cap nhat ton kho
    dt->soLuong -= hd.soLuongMua;

    // Them hoa don vao danh sach
    dsHD.themCuoi(hd);

    cout << "\nLap hoa don thanh cong!\n";
    cout << "Thanh tien: " << hd.thanhTien() << " VND\n";
    cout << "Ton kho con lai: " << dt->soLuong << '\n';
}

// =====================================================
// NHAP DANH SACH HOA DON
// =====================================================

void nhapDanhSachHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<KhachHang>& dsKH,
    DanhSach<DienThoai>& dsDT
) {
    int n = nhapSoNguyenHD(
        "\nNhap so hoa don muon lap: "
    );

    if (n <= 0) {
        cout << "So luong hoa don phai lon hon 0!\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "\n========== HOA DON "
             << i + 1 << "/" << n << " ==========\n";

        themHoaDon(dsHD, dsKH, dsDT);
    }
}

// =====================================================
// IN DANH SACH HOA DON
// =====================================================

void inDanhSachHoaDon(DanhSach<HoaDon>& dsHD) {
    if (dsHD.rong()) {
        cout << "\nDanh sach hoa don rong!\n";
        return;
    }

    cout << "\n================ DANH SACH HOA DON ================\n";

    cout << left
         << setw(12) << "Ma HD"
         << setw(12) << "Ma KH"
         << setw(12) << "Ma DT"
         << setw(10) << "So luong"
         << setw(18) << "Don gia"
         << setw(15) << "Ngay ban"
         << setw(18) << "Thanh tien"
         << '\n';

    cout << string(97, '-') << '\n';

    dsHD.duyet([](HoaDon& hd) {
        cout << left
             << setw(12) << hd.maHD
             << setw(12) << hd.maKH
             << setw(12) << hd.maDT
             << setw(10) << hd.soLuongMua
             << setw(18) << hd.donGia
             << setw(15) << hd.ngayBan
             << setw(18) << hd.thanhTien()
             << '\n';
    });

    cout << string(97, '-') << '\n';
    cout << "Tong so hoa don: " << dsHD.kichThuoc() << '\n';
}

// =====================================================
// SUA HOA DON
// =====================================================

void suaHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<DienThoai>& dsDT
) {
    if (dsHD.rong()) {
        cout << "\nDanh sach hoa don rong!\n";
        return;
    }

    string ma = nhapChuoiHD(
        "\nNhap ma hoa don can sua: "
    );

    HoaDon* hd = dsHD.timKiem([&](HoaDon& x) {
        return x.maHD == ma;
    });

    if (hd == nullptr) {
        cout << "Khong tim thay hoa don!\n";
        return;
    }

    DienThoai* dt = layDienThoai(dsDT, hd->maDT);

    if (dt == nullptr) {
        cout << "Khong tim thay dien thoai lien quan!\n";
        cout << "Khong the cap nhat hoa don!\n";
        return;
    }

    cout << "\nThong tin hoa don hien tai:\n";
    inMotHoaDon(*hd);

    cout << "\nChi cho phep sua so luong mua va ngay ban.\n";

    int soLuongMoi;

    do {
        soLuongMoi = nhapSoNguyenHD(
            "Nhap so luong mua moi: "
        );

        if (soLuongMoi <= 0) {
            cout << "So luong phai lon hon 0!\n";
        }
        else {
            int tonKhoCoTheDung =
                dt->soLuong + hd->soLuongMua;

            if (soLuongMoi > tonKhoCoTheDung) {
                cout << "Khong du hang trong kho!\n";
                cout << "So luong co the mua toi da: "
                     << tonKhoCoTheDung << '\n';
            }
        }

    } while (
        soLuongMoi <= 0 ||
        soLuongMoi > dt->soLuong + hd->soLuongMua
    );

    string ngayMoi = nhapChuoiHD(
        "Nhap ngay ban moi (YYYY-MM-DD): "
    );

    // Dieu chinh ton kho theo chenh lech so luong
    dt->soLuong += hd->soLuongMua - soLuongMoi;

    hd->soLuongMua = soLuongMoi;
    hd->ngayBan = ngayMoi;

    cout << "\nCap nhat hoa don thanh cong!\n";
    cout << "Thanh tien moi: "
         << hd->thanhTien() << " VND\n";
    cout << "Ton kho hien tai: " << dt->soLuong << '\n';
}

// =====================================================
// XOA HOA DON
// =====================================================

void xoaHoaDon(
    DanhSach<HoaDon>& dsHD,
    DanhSach<DienThoai>& dsDT
) {
    if (dsHD.rong()) {
        cout << "\nDanh sach hoa don rong!\n";
        return;
    }

    string ma = nhapChuoiHD(
        "\nNhap ma hoa don can xoa: "
    );

    HoaDon* hd = dsHD.timKiem([&](HoaDon& x) {
        return x.maHD == ma;
    });

    if (hd == nullptr) {
        cout << "Khong tim thay hoa don!\n";
        return;
    }

    DienThoai* dt = layDienThoai(dsDT, hd->maDT);

    if (dt == nullptr) {
        cout << "Khong tim thay dien thoai lien quan.\n";
        cout << "Khong the hoan lai ton kho!\n";
        cout << "Huy thao tac xoa de tranh sai lech du lieu.\n";
        return;
    }

    cout << "\nThong tin hoa don se xoa:\n";
    inMotHoaDon(*hd);

    cout << "\nBan co chac chan muon xoa? (1: Co, 0: Khong): ";

    int xacNhan;

    while (!(cin >> xacNhan) ||
           (xacNhan != 0 && xacNhan != 1)) {
        cout << "Chi nhap 0 hoac 1: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (xacNhan == 0) {
        cout << "Da huy thao tac xoa!\n";
        return;
    }

    int soLuongHoanLai = hd->soLuongMua;

    bool daXoa = dsHD.xoaNeu([&](HoaDon& x) {
        return x.maHD == ma;
    });

    if (daXoa) {
        dt->soLuong += soLuongHoanLai;

        cout << "Xoa hoa don thanh cong!\n";
        cout << "Da hoan lai " << soLuongHoanLai
             << " dien thoai vao kho.\n";
        cout << "Ton kho hien tai: " << dt->soLuong << '\n';
    }
}

// =====================================================
// TIM KIEM HOA DON
// =====================================================

void timHoaDonTheoMa(DanhSach<HoaDon>& dsHD) {
    string ma = nhapChuoiHD(
        "\nNhap ma hoa don can tim: "
    );

    HoaDon* hd = dsHD.timKiem([&](HoaDon& x) {
        return x.maHD == ma;
    });

    if (hd == nullptr) {
        cout << "Khong tim thay hoa don!\n";
        return;
    }

    cout << "\nKet qua tim kiem:\n";
    inMotHoaDon(*hd);
}

void timHoaDonTheoKhachHang(DanhSach<HoaDon>& dsHD) {
    string maKH = nhapChuoiHD(
        "\nNhap ma khach hang can tim hoa don: "
    );

    int dem = 0;

    dsHD.duyet([&](HoaDon& hd) {
        if (hd.maKH == maKH) {
            cout << "\n";
            inMotHoaDon(hd);
            dem++;
        }
    });

    if (dem == 0) {
        cout << "Khong tim thay hoa don cua khach hang nay!\n";
    }
}

void timHoaDonTheoDienThoai(DanhSach<HoaDon>& dsHD) {
    string maDT = nhapChuoiHD(
        "\nNhap ma dien thoai can tim hoa don: "
    );

    int dem = 0;

    dsHD.duyet([&](HoaDon& hd) {
        if (hd.maDT == maDT) {
            cout << "\n";
            inMotHoaDon(hd);
            dem++;
        }
    });

    if (dem == 0) {
        cout << "Khong tim thay hoa don cua dien thoai nay!\n";
    }
}

// =====================================================
// SAP XEP HOA DON
// =====================================================

void sapXepHoaDonTheoNgay(DanhSach<HoaDon>& dsHD) {
    // Ngay phai nhap theo YYYY-MM-DD de sap xep dung
    dsHD.sapXep([](HoaDon& a, HoaDon& b) {
        return a.ngayBan > b.ngayBan;
    });

    cout << "Da sap xep hoa don theo ngay tang dan!\n";
}

void sapXepHoaDonTheoThanhTien(DanhSach<HoaDon>& dsHD) {
    dsHD.sapXep([](HoaDon& a, HoaDon& b) {
        return a.thanhTien() > b.thanhTien();
    });

    cout << "Da sap xep hoa don theo thanh tien giam dan!\n";
}

// =====================================================
// TIM HOA DON CO GIA TRI CAO NHAT
// =====================================================

void timHoaDonGiaTriCaoNhat(DanhSach<HoaDon>& dsHD) {
    if (dsHD.rong()) {
        cout << "Danh sach hoa don rong!\n";
        return;
    }

    HoaDon* ketQua = nullptr;

    dsHD.duyet([&](HoaDon& hd) {
        if (ketQua == nullptr ||
            hd.thanhTien() > ketQua->thanhTien()) {
            ketQua = &hd;
        }
    });

    cout << "\nHoa don co gia tri cao nhat:\n";
    inMotHoaDon(*ketQua);
}

// =====================================================
// TIM HOA DON CO GIA TRI THAP NHAT
// =====================================================

void timHoaDonGiaTriThapNhat(DanhSach<HoaDon>& dsHD) {
    if (dsHD.rong()) {
        cout << "Danh sach hoa don rong!\n";
        return;
    }

    HoaDon* ketQua = nullptr;

    dsHD.duyet([&](HoaDon& hd) {
        if (ketQua == nullptr ||
            hd.thanhTien() < ketQua->thanhTien()) {
            ketQua = &hd;
        }
    });

    cout << "\nHoa don co gia tri thap nhat:\n";
    inMotHoaDon(*ketQua);
}

// =====================================================
// THONG KE
// =====================================================

void tinhTongDoanhThu(DanhSach<HoaDon>& dsHD) {
    long long tong = 0;

    dsHD.duyet([&](HoaDon& hd) {
        tong += hd.thanhTien();
    });

    cout << "\nTong doanh thu: " << tong << " VND\n";
}

void tinhDoanhThuTrungBinh(DanhSach<HoaDon>& dsHD) {
    if (dsHD.rong()) {
        cout << "Chua co hoa don!\n";
        return;
    }

    long long tong = 0;

    dsHD.duyet([&](HoaDon& hd) {
        tong += hd.thanhTien();
    });

    double trungBinh =
        static_cast<double>(tong) / dsHD.kichThuoc();

    cout << "\nDoanh thu trung binh moi hoa don: "
         << fixed << setprecision(2)
         << trungBinh << " VND\n";
}

void demSoHoaDon(DanhSach<HoaDon>& dsHD) {
    cout << "\nTong so hoa don: "
         << dsHD.kichThuoc() << '\n';
}

void thongKeSoLuongDienThoaiDaBan(DanhSach<HoaDon>& dsHD) {
    long long tongSoLuong = 0;

    dsHD.duyet([&](HoaDon& hd) {
        tongSoLuong += hd.soLuongMua;
    });

    cout << "\nTong so dien thoai da ban: "
         << tongSoLuong << '\n';
}

void thongKeHoaDonTheoNgay(DanhSach<HoaDon>& dsHD) {
    string ngay = nhapChuoiHD(
        "\nNhap ngay can thong ke (YYYY-MM-DD): "
    );

    int dem = 0;
    long long doanhThu = 0;

    dsHD.duyet([&](HoaDon& hd) {
        if (hd.ngayBan == ngay) {
            dem++;
            doanhThu += hd.thanhTien();
        }
    });

    cout << "\nThong ke ngay " << ngay << ":\n";
    cout << "So hoa don: " << dem << '\n';
    cout << "Doanh thu: " << doanhThu << " VND\n";
}
