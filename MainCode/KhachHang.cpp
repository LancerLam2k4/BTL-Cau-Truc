
#include "KhachHang.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

string chuyenChuThuong(string s) {
    transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        }
    );
    return s;
}

// Nhập chuỗi không được để trống
string nhapChuoiKhongRong(string thongBao) {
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

// Kiểm tra số điện thoại cơ bản
bool hopLeSoDienThoai(string s) {
    int soChuSo = 0;

    for (char c : s) {
        unsigned char uc = static_cast<unsigned char>(c);

        if (isdigit(uc)) {
            soChuSo++;
        }
        else if (c != '+' && c != '-' &&
                 c != ' ' && c != '(' && c != ')') {
            return false;
        }
    }

    return soChuSo >= 9 && soChuSo <= 11;
}

// Kiểm tra mã khách hàng đã tồn tại
bool kiemTraMaKH(DanhSach<KhachHang>& ds, string ma) {
    return ds.timKiem([&](KhachHang& kh) {
        return kh.maKH == ma;
    }) != nullptr;
}

// Nhập danh sách khách hàng từ bàn phím
void nhapDanhSachKhachHang(DanhSach<KhachHang>& ds) {
    int n;

    cout << "\nNhap so luong khach hang: ";

    while (!(cin >> n) || n < 0) {
        cout << "So luong khong hop le. Nhap lai: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; i++) {
        KhachHang kh;

        cout << "\n========== KHACH HANG " << i + 1
             << " ==========\n";

        do {
            kh.maKH = nhapChuoiKhongRong("Nhap ma khach hang: ");

            if (kiemTraMaKH(ds, kh.maKH)) {
                cout << "Ma khach hang da ton tai!\n";
            }
        } while (kiemTraMaKH(ds, kh.maKH));

        kh.hoTen = nhapChuoiKhongRong("Nhap ho ten: ");

        do {
            kh.soDienThoai =
                nhapChuoiKhongRong("Nhap so dien thoai: ");

            if (!hopLeSoDienThoai(kh.soDienThoai)) {
                cout << "So dien thoai khong hop le!\n";
            }
        } while (!hopLeSoDienThoai(kh.soDienThoai));

        kh.diaChi = nhapChuoiKhongRong("Nhap dia chi: ");

        ds.themCuoi(kh);
        cout << "Da them khach hang!\n";
    }
}

// In danh sách khách hàng
void inDanhSachKhachHang(DanhSach<KhachHang>& ds) {
    if (ds.rong()) {
        cout << "\nDanh sach khach hang rong!\n";
        return;
    }

    cout << "\n================ DANH SACH KHACH HANG ================\n";

    cout << left
         << setw(12) << "Ma KH"
         << setw(25) << "Ho ten"
         << setw(18) << "So dien thoai"
         << setw(30) << "Dia chi"
         << '\n';

    cout << string(85, '-') << '\n';

    ds.duyet([](KhachHang& kh) {
        cout << left
             << setw(12) << kh.maKH
             << setw(25) << kh.hoTen
             << setw(18) << kh.soDienThoai
             << setw(30) << kh.diaChi
             << '\n';
    });

    cout << string(85, '-') << '\n';
    cout << "Tong so khach hang: " << ds.kichThuoc() << '\n';
}

// Thêm khách hàng
void themKhachHang(DanhSach<KhachHang>& ds) {
    KhachHang kh;

    cout << "\n========== THEM KHACH HANG ==========\n";

    do {
        kh.maKH = nhapChuoiKhongRong("Nhap ma khach hang: ");

        if (kiemTraMaKH(ds, kh.maKH)) {
            cout << "Ma khach hang da ton tai!\n";
        }
    } while (kiemTraMaKH(ds, kh.maKH));

    kh.hoTen = nhapChuoiKhongRong("Nhap ho ten: ");

    do {
        kh.soDienThoai =
            nhapChuoiKhongRong("Nhap so dien thoai: ");

        if (!hopLeSoDienThoai(kh.soDienThoai)) {
            cout << "So dien thoai khong hop le!\n";
        }
    } while (!hopLeSoDienThoai(kh.soDienThoai));

    kh.diaChi = nhapChuoiKhongRong("Nhap dia chi: ");

    ds.themCuoi(kh);

    cout << "\nThem khach hang thanh cong!\n";
}

// Sửa thông tin khách hàng
void suaKhachHang(DanhSach<KhachHang>& ds) {
    if (ds.rong()) {
        cout << "\nDanh sach khach hang rong!\n";
        return;
    }

    string ma = nhapChuoiKhongRong(
        "\nNhap ma khach hang can sua: "
    );

    KhachHang* kh = ds.timKiem([&](KhachHang& x) {
        return x.maKH == ma;
    });

    if (kh == nullptr) {
        cout << "Khong tim thay khach hang!\n";
        return;
    }

    // Sử dụng bản sao tạm để tránh sửa dữ liệu dở dang
    KhachHang tam = *kh;

    cout << "\nThong tin hien tai:\n";
    cout << "Ho ten: " << tam.hoTen << '\n';
    cout << "So dien thoai: " << tam.soDienThoai << '\n';
    cout << "Dia chi: " << tam.diaChi << '\n';

    cout << "\nNhap thong tin moi:\n";

    tam.hoTen = nhapChuoiKhongRong("Nhap ho ten moi: ");

    do {
        tam.soDienThoai =
            nhapChuoiKhongRong("Nhap so dien thoai moi: ");

        if (!hopLeSoDienThoai(tam.soDienThoai)) {
            cout << "So dien thoai khong hop le!\n";
        }
    } while (!hopLeSoDienThoai(tam.soDienThoai));

    tam.diaChi = nhapChuoiKhongRong("Nhap dia chi moi: ");

    // Chỉ cập nhật khi đã nhập đủ thông tin hợp lệ
    *kh = tam;

    cout << "\nCap nhat thong tin thanh cong!\n";
}

// Xóa khách hàng
// Không cho xóa nếu khách hàng đã có hóa đơn
void xoaKhachHang(
    DanhSach<KhachHang>& ds,
    DanhSach<HoaDon>& dsHoaDon
) {
    if (ds.rong()) {
        cout << "\nDanh sach khach hang rong!\n";
        return;
    }

    string ma = nhapChuoiKhongRong(
        "\nNhap ma khach hang can xoa: "
    );

    KhachHang* kh = ds.timKiem([&](KhachHang& x) {
        return x.maKH == ma;
    });

    if (kh == nullptr) {
        cout << "Khong tim thay khach hang!\n";
        return;
    }

    bool coHoaDon = dsHoaDon.timKiem([&](HoaDon& hd) {
        return hd.maKH == ma;
    }) != nullptr;

    if (coHoaDon) {
        cout << "Khong the xoa khach hang nay!\n";
        cout << "Khach hang da ton tai trong hoa don.\n";
        return;
    }

    bool daXoa = ds.xoaNeu([&](KhachHang& x) {
        return x.maKH == ma;
    });

    if (daXoa) {
        cout << "Xoa khach hang thanh cong!\n";
    }
    else {
        cout << "Xoa khach hang that bai!\n";
    }
}

// Tìm khách hàng theo mã
void timKhachHangTheoMa(DanhSach<KhachHang>& ds) {
    string ma = nhapChuoiKhongRong(
        "\nNhap ma khach hang can tim: "
    );

    KhachHang* kh = ds.timKiem([&](KhachHang& x) {
        return x.maKH == ma;
    });

    if (kh == nullptr) {
        cout << "Khong tim thay khach hang!\n";
        return;
    }

    cout << "\nKet qua tim kiem:\n";
    cout << "Ma KH: " << kh->maKH << '\n';
    cout << "Ho ten: " << kh->hoTen << '\n';
    cout << "So dien thoai: " << kh->soDienThoai << '\n';
    cout << "Dia chi: " << kh->diaChi << '\n';
}

// Tìm khách hàng theo tên
void timKhachHangTheoTen(DanhSach<KhachHang>& ds) {
    string ten = nhapChuoiKhongRong(
        "\nNhap ten khach hang can tim: "
    );

    string tuKhoa = chuyenChuThuong(ten);
    int dem = 0;

    cout << "\nKet qua tim kiem:\n";

    ds.duyet([&](KhachHang& kh) {
        if (chuyenChuThuong(kh.hoTen).find(tuKhoa)
            != string::npos) {

            cout << "Ma KH: " << kh.maKH
                 << " | Ho ten: " << kh.hoTen
                 << " | SDT: " << kh.soDienThoai
                 << " | Dia chi: " << kh.diaChi
                 << '\n';

            dem++;
        }
    });

    if (dem == 0) {
        cout << "Khong tim thay khach hang!\n";
    }
}

// Tìm khách hàng theo số điện thoại
void timKhachHangTheoSDT(DanhSach<KhachHang>& ds) {
    string sdt = nhapChuoiKhongRong(
        "\nNhap so dien thoai can tim: "
    );

    int dem = 0;

    ds.duyet([&](KhachHang& kh) {
        if (kh.soDienThoai.find(sdt) != string::npos) {
            cout << "Ma KH: " << kh.maKH
                 << " | Ho ten: " << kh.hoTen
                 << " | SDT: " << kh.soDienThoai
                 << " | Dia chi: " << kh.diaChi
                 << '\n';

            dem++;
        }
    });

    if (dem == 0) {
        cout << "Khong tim thay khach hang!\n";
    }
}

// Sắp xếp theo tên tăng dần
void sapXepKhachHangTheoTen(DanhSach<KhachHang>& ds) {
    ds.sapXep([](KhachHang& a, KhachHang& b) {
        return chuyenChuThuong(a.hoTen) >
               chuyenChuThuong(b.hoTen);
    });

    cout << "Da sap xep khach hang theo ten tang dan!\n";
}

// Sắp xếp theo mã tăng dần
void sapXepKhachHangTheoMa(DanhSach<KhachHang>& ds) {
    ds.sapXep([](KhachHang& a, KhachHang& b) {
        return a.maKH > b.maKH;
    });

    cout << "Da sap xep khach hang theo ma tang dan!\n";
}

// Đếm tổng số khách hàng
void demSoKhachHang(DanhSach<KhachHang>& ds) {
    cout << "\nTong so khach hang: "
         << ds.kichThuoc() << '\n';
}

// Thống kê số khách hàng theo địa chỉ
void thongKeKhachHangTheoDiaChi(DanhSach<KhachHang>& ds) {
    string diaChi = nhapChuoiKhongRong(
        "\nNhap dia chi can thong ke: "
    );

    string tuKhoa = chuyenChuThuong(diaChi);
    int dem = 0;

    ds.duyet([&](KhachHang& kh) {
        if (chuyenChuThuong(kh.diaChi).find(tuKhoa)
            != string::npos) {
            dem++;
        }
    });

    cout << "So khach hang co dia chi phu hop: "
         << dem << '\n';
}
