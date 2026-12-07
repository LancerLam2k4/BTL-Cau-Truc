
#include "DienThoai.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

// ========================================
// HAM KIEM TRA MA DIEN THOAI DA TON TAI
// ========================================

bool kiemTraMa(DanhSach<DienThoai>& ds, string ma) {
    return ds.timKiem([&](DienThoai& dt) {
        return dt.maDT == ma;
    }) != nullptr;
}

// ========================================
// HAM NHAP DANH SACH DIEN THOAI
// ========================================

void nhapDanhSach(DanhSach<DienThoai>& ds) {
    int n;

    cout << "\nNhap so luong dien thoai: ";
    cin >> n;

    if (cin.fail() || n <= 0) {
        cout << "So luong khong hop le!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; i++) {
        DienThoai dt;

        cout << "\n--- Dien thoai thu " << i + 1 << " ---\n";

        do {
            cout << "Ma dien thoai: ";
            getline(cin, dt.maDT);

            if (dt.maDT.empty()) {
                cout << "Ma khong duoc de trong!\n";
            }
            else if (kiemTraMa(ds, dt.maDT)) {
                cout << "Ma da ton tai! Nhap lai.\n";
            }

        } while (dt.maDT.empty() || kiemTraMa(ds, dt.maDT));

        cout << "Ten dien thoai: ";
        getline(cin, dt.tenDT);

        cout << "Hang san xuat: ";
        getline(cin, dt.hangSX);

        cout << "Dung luong: ";
        getline(cin, dt.dungLuong);

        cout << "Gia ban: ";
        cin >> dt.giaBan;

        cout << "So luong ton kho: ";
        cin >> dt.soLuong;

        if (cin.fail() || dt.giaBan <= 0 || dt.soLuong < 0) {
            cout << "Du lieu khong hop le! Vui long nhap lai dien thoai nay.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            i--;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        ds.themCuoi(dt);
    }

    cout << "\nDa nhap danh sach thanh cong!\n";
}

// ========================================
// HAM IN DANH SACH DIEN THOAI
// ========================================

void inDanhSach(DanhSach<DienThoai>& ds) {
    if (ds.rong()) {
        cout << "\nDanh sach dien thoai rong!\n";
        return;
    }

    cout << "\n";
    cout << "================ DANH SACH DIEN THOAI ================\n";

    cout << left
         << setw(12) << "Ma DT"
         << setw(22) << "Ten dien thoai"
         << setw(15) << "Hang"
         << setw(18) << "Gia ban"
         << setw(12) << "Ton kho"
         << setw(12) << "Dung luong"
         << endl;

    cout << string(91, '-') << endl;

    ds.duyet([](DienThoai& dt) {
        cout << left
             << setw(12) << dt.maDT
             << setw(22) << dt.tenDT
             << setw(15) << dt.hangSX
             << setw(18) << dt.giaBan
             << setw(12) << dt.soLuong
             << setw(12) << dt.dungLuong
             << endl;
    });

    cout << string(91, '-') << endl;
    cout << "Tong so mau dien thoai: " << ds.kichThuoc() << endl;
}

// ========================================
// HAM THEM DIEN THOAI
// ========================================

void themDienThoai(DanhSach<DienThoai>& ds) {
    DienThoai dt;

    cout << "\n===== THEM DIEN THOAI =====\n";

    do {
        cout << "Ma dien thoai: ";
        getline(cin, dt.maDT);

        if (dt.maDT.empty()) {
            cout << "Ma khong duoc de trong!\n";
        }
        else if (kiemTraMa(ds, dt.maDT)) {
            cout << "Ma da ton tai! Vui long nhap lai.\n";
        }

    } while (dt.maDT.empty() || kiemTraMa(ds, dt.maDT));

    cout << "Ten dien thoai: ";
    getline(cin, dt.tenDT);

    cout << "Hang san xuat: ";
    getline(cin, dt.hangSX);

    cout << "Dung luong: ";
    getline(cin, dt.dungLuong);

    cout << "Gia ban: ";
    cin >> dt.giaBan;

    cout << "So luong: ";
    cin >> dt.soLuong;

    if (cin.fail() || dt.giaBan <= 0 || dt.soLuong < 0) {
        cout << "Du lieu khong hop le! Khong them duoc.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ds.themCuoi(dt);

    cout << "\nThem dien thoai thanh cong!\n";
}

// ========================================
// HAM SUA DIEN THOAI
// ========================================

void suaDienThoai(DanhSach<DienThoai>& ds) {
    string ma;

    cout << "\nNhap ma dien thoai can sua: ";
    getline(cin, ma);

    DienThoai* dt = ds.timKiem([&](DienThoai& x) {
        return x.maDT == ma;
    });

    if (dt == nullptr) {
        cout << "Khong tim thay dien thoai!\n";
        return;
    }

    cout << "\nNhap thong tin moi:\n";

    cout << "Ten dien thoai: ";
    getline(cin, dt->tenDT);

    cout << "Hang san xuat: ";
    getline(cin, dt->hangSX);

    cout << "Dung luong: ";
    getline(cin, dt->dungLuong);

    cout << "Gia ban: ";
    cin >> dt->giaBan;

    cout << "So luong: ";
    cin >> dt->soLuong;

    if (cin.fail() || dt->giaBan <= 0 || dt->soLuong < 0) {
        cout << "Du lieu khong hop le!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nCap nhat thong tin thanh cong!\n";
}

// ========================================
// HAM XOA DIEN THOAI
// ========================================


void xoaDienThoai(
    DanhSach<DienThoai>& ds,
    DanhSach<HoaDon>& dsHoaDon
) {
    if (ds.rong()) {
        cout << "\nDanh sach dien thoai rong!\n";
        return;
    }

    string ma;
    cout << "\nNhap ma dien thoai can xoa: ";
    getline(cin, ma);

    DienThoai* dt = ds.timKiem([&](DienThoai& x) {
        return x.maDT == ma;
    });

    if (dt == nullptr) {
        cout << "Khong tim thay dien thoai!\n";
        return;
    }

    // Kiem tra dien thoai co nam trong hoa don khong
    bool coHoaDon = dsHoaDon.timKiem([&](HoaDon& hd) {
        return hd.maDT == ma;
    }) != nullptr;

    if (coHoaDon) {
        cout << "Khong the xoa dien thoai nay!\n";
        cout << "Dien thoai da duoc su dung trong hoa don.\n";
        return;
    }

    bool daXoa = ds.xoaNeu([&](DienThoai& x) {
        return x.maDT == ma;
    });

    if (daXoa) {
        cout << "Xoa dien thoai thanh cong!\n";
    }
    else {
        cout << "Xoa dien thoai that bai!\n";
    }
}


// ========================================
// HAM TIM KIEM THEO MA
// ========================================

void timTheoMa(DanhSach<DienThoai>& ds) {
    string ma;

    cout << "\nNhap ma dien thoai can tim: ";
    getline(cin, ma);

    DienThoai* dt = ds.timKiem([&](DienThoai& x) {
        return x.maDT == ma;
    });

    if (dt == nullptr) {
        cout << "Khong tim thay dien thoai!\n";
        return;
    }

    cout << "\nThong tin dien thoai:\n";
    cout << "Ma: " << dt->maDT << endl;
    cout << "Ten: " << dt->tenDT << endl;
    cout << "Hang: " << dt->hangSX << endl;
    cout << "Gia: " << dt->giaBan << endl;
    cout << "So luong: " << dt->soLuong << endl;
    cout << "Dung luong: " << dt->dungLuong << endl;
}

// ========================================
// HAM TIM KIEM THEO TEN
// ========================================

void timTheoTen(DanhSach<DienThoai>& ds) {
    string ten;

    cout << "\nNhap ten dien thoai can tim: ";
    getline(cin, ten);

    // Chuyen chuoi tim kiem ve chu thuong
    transform(ten.begin(), ten.end(), ten.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });

    bool timThay = false;

    cout << "\nKet qua tim kiem:\n";

    ds.duyet([&](DienThoai& dt) {
        string tenDT = dt.tenDT;

        transform(tenDT.begin(), tenDT.end(), tenDT.begin(),
            [](unsigned char c) {
                return static_cast<char>(tolower(c));
            });

        if (tenDT.find(ten) != string::npos) {
            cout << dt.maDT << " | "
                 << dt.tenDT << " | "
                 << dt.hangSX << " | "
                 << dt.giaBan << endl;

            timThay = true;
        }
    });

    if (!timThay) {
        cout << "Khong tim thay dien thoai!\n";
    }
}


// Sap xep gia ban tang dan
void sapXepTheoGiaTang(DanhSach<DienThoai>& ds) {
    ds.sapXep([](DienThoai& a, DienThoai& b) {
        return a.giaBan > b.giaBan;
    });

    cout << "\nDa sap xep theo gia tang dan!\n";
    inDanhSach(ds);
}

// Sap xep gia ban giam dan
void sapXepTheoGiaGiam(DanhSach<DienThoai>& ds) {
    ds.sapXep([](DienThoai& a, DienThoai& b) {
        return a.giaBan < b.giaBan;
    });

    cout << "\nDa sap xep theo gia giam dan!\n";
    inDanhSach(ds);
}

// Sap xep so luong ton kho tang dan
void sapXepTheoTonKho(DanhSach<DienThoai>& ds) {
    ds.sapXep([](DienThoai& a, DienThoai& b) {
        return a.soLuong > b.soLuong;
    });

    cout << "\nDa sap xep theo ton kho tang dan!\n";
    inDanhSach(ds);
}

// Sap xep ten dien thoai A-Z
void sapXepTheoTen(DanhSach<DienThoai>& ds) {
    ds.sapXep([](DienThoai& a, DienThoai& b) {
        return a.tenDT > b.tenDT;
    });

    cout << "\nDa sap xep theo ten A-Z!\n";
    inDanhSach(ds);
}


// Tim dien thoai co gia cao nhat
void timGiaCaoNhat(DanhSach<DienThoai>& ds) {
    if (ds.rong()) {
        cout << "Danh sach rong!\n";
        return;
    }

    DienThoai* ketQua = nullptr;

    ds.duyet([&](DienThoai& dt) {
        if (ketQua == nullptr ||
            dt.giaBan > ketQua->giaBan) {
            ketQua = &dt;
        }
    });

    cout << "\nDien thoai dat nhat:\n";
    cout << ketQua->tenDT << " - "
         << ketQua->giaBan << " VND\n";
}

// Tim dien thoai co gia thap nhat
void timGiaThapNhat(DanhSach<DienThoai>& ds) {
    if (ds.rong()) {
        cout << "Danh sach rong!\n";
        return;
    }

    DienThoai* ketQua = nullptr;

    ds.duyet([&](DienThoai& dt) {
        if (ketQua == nullptr ||
            dt.giaBan < ketQua->giaBan) {
            ketQua = &dt;
        }
    });

    cout << "\nDien thoai re nhat:\n";
    cout << ketQua->tenDT << " - "
         << ketQua->giaBan << " VND\n";
}

// Tim dien thoai co ton kho nhieu nhat
void timTonKhoNhieuNhat(DanhSach<DienThoai>& ds) {
    if (ds.rong()) {
        cout << "Danh sach rong!\n";
        return;
    }

    DienThoai* ketQua = nullptr;

    ds.duyet([&](DienThoai& dt) {
        if (ketQua == nullptr ||
            dt.soLuong > ketQua->soLuong) {
            ketQua = &dt;
        }
    });

    cout << "\nDien thoai ton kho nhieu nhat:\n";
    cout << ketQua->tenDT << " - "
         << ketQua->soLuong << " san pham\n";
}

// Tim dien thoai co ton kho it nhat
void timTonKhoItNhat(DanhSach<DienThoai>& ds) {
    if (ds.rong()) {
        cout << "Danh sach rong!\n";
        return;
    }

    DienThoai* ketQua = nullptr;

    ds.duyet([&](DienThoai& dt) {
        if (ketQua == nullptr ||
            dt.soLuong < ketQua->soLuong) {
            ketQua = &dt;
        }
    });

    cout << "\nDien thoai ton kho it nhat:\n";
    cout << ketQua->tenDT << " - "
         << ketQua->soLuong << " san pham\n";
}

// 6-Tinh tong ton kho

// ========================================
// 1. TONG SO LUONG DIEN THOAI TRONG KHO
// ========================================

void tinhTongTonKho(DanhSach<DienThoai>& ds) {
    int tong = 0;

    ds.duyet([&](DienThoai& dt) {
        tong += dt.soLuong;
    });

    cout << "\nTong so dien thoai trong kho: "
         << tong << " san pham\n";
}

// ========================================
// 2. GIA BAN TRUNG BINH
// ========================================

void tinhGiaTrungBinh(DanhSach<DienThoai>& ds) {
    if (ds.rong()) {
        cout << "Danh sach rong!\n";
        return;
    }

    long long tong = 0;

    ds.duyet([&](DienThoai& dt) {
        tong += dt.giaBan;
    });

    double trungBinh = static_cast<double>(tong)
                       / ds.kichThuoc();

    cout << "\nGia ban trung binh: "
         << fixed << setprecision(2)
         << trungBinh << " VND\n";
}

// ========================================
// 3. DEM SO MAU DIEN THOAI
// ========================================

void demSoMauDienThoai(DanhSach<DienThoai>& ds) {
    cout << "\nTong so mau dien thoai: "
         << ds.kichThuoc() << endl;
}

// ========================================
// 4. TONG GIA TRI HANG TON KHO
// ========================================

void tinhGiaTriTonKho(DanhSach<DienThoai>& ds) {
    long long tong = 0;

    ds.duyet([&](DienThoai& dt) {
        tong += dt.giaBan * dt.soLuong;
    });

    cout << "\nTong gia tri hang ton kho: "
         << tong << " VND\n";
}

// ========================================
// 5. DEM SO DIEN THOAI THEO HANG
// ========================================

void demTheoHang(DanhSach<DienThoai>& ds) {
    string hang;

    cout << "\nNhap hang san xuat can thong ke: ";
    getline(cin, hang);

    int dem = 0;

    ds.duyet([&](DienThoai& dt) {
        if (dt.hangSX == hang) {
            dem++;
        }
    });

    cout << "\nSo mau dien thoai cua hang "
         << hang << ": " << dem << endl;
}

// ========================================
// 6. THONG KE THEO HANG

// ========================================
// 1. THONG KE THEO HANG SAN XUAT
// ========================================

void thongKeTheoHang(DanhSach<DienThoai>& ds) {
    string hang;

    cout << "\nNhap hang can thong ke: ";
    getline(cin, hang);

    int dem = 0;

    cout << "\nDANH SACH DIEN THOAI THUOC HANG "
         << hang << endl;

    ds.duyet([&](DienThoai& dt) {
        if (dt.hangSX == hang) {
            cout << dt.maDT << " | "
                 << dt.tenDT << " | "
                 << dt.giaBan << " VND\n";

            dem++;
        }
    });

    cout << "Tong so mau: " << dem << endl;
}

// ========================================
// 2. GIA BAN TREN 15 TRIEU
// ========================================

void thongKeGiaTren15Trieu(DanhSach<DienThoai>& ds) {
    int dem = 0;

    cout << "\nDIEN THOAI CO GIA TREN 15 TRIEU:\n";

    ds.duyet([&](DienThoai& dt) {
        if (dt.giaBan > 15000000) {
            cout << dt.tenDT << " - "
                 << dt.giaBan << " VND\n";

            dem++;
        }
    });

    cout << "Tong so mau: " << dem << endl;
}

// ========================================
// 3. TON KHO DUOI 5
// ========================================

void thongKeTonKhoDuoi5(DanhSach<DienThoai>& ds) {
    int dem = 0;

    cout << "\nDIEN THOAI TON KHO DUOI 5:\n";

    ds.duyet([&](DienThoai& dt) {
        if (dt.soLuong < 5) {
            cout << dt.tenDT << " - "
                 << dt.soLuong << " san pham\n";

            dem++;
        }
    });

    cout << "Tong so mau: " << dem << endl;
}

// ========================================
// 4. TON KHO TREN 10
// ========================================

void thongKeTonKhoTren10(DanhSach<DienThoai>& ds) {
    int dem = 0;

    cout << "\nDIEN THOAI TON KHO TREN 10:\n";

    ds.duyet([&](DienThoai& dt) {
        if (dt.soLuong > 10) {
            cout << dt.tenDT << " - "
                 << dt.soLuong << " san pham\n";

            dem++;
        }
    });

    cout << "Tong so mau: " << dem << endl;
}

// ========================================
// 5. THONG KE THEO KHOANG GIA
// ========================================

void thongKeTheoKhoangGia(DanhSach<DienThoai>& ds) {
    long long giaMin, giaMax;

    cout << "\nNhap gia thap nhat: ";
    cin >> giaMin;

    cout << "Nhap gia cao nhat: ";
    cin >> giaMax;

    if (cin.fail() || giaMin < 0 || giaMax < giaMin) {
        cout << "Khoang gia khong hop le!\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    int dem = 0;

    cout << "\nDANH SACH DIEN THOAI TRONG KHOANG GIA:\n";

    ds.duyet([&](DienThoai& dt) {
        if (dt.giaBan >= giaMin &&
            dt.giaBan <= giaMax) {

            cout << dt.tenDT << " - "
                 << dt.giaBan << " VND\n";

            dem++;
        }
    });

    cout << "Tong so mau: " << dem << endl;
}
