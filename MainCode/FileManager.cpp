
#include "FileManager.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <limits>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

// Duong dan Data, tinh tu thu muc SourceCode
const string FILE_DIEN_THOAI = "../Data/dienthoai.txt";
const string FILE_KHACH_HANG = "../Data/khachhang.txt";
const string FILE_HOA_DON = "../Data/hoadon.txt";

// =====================================================
// CAC HAM HO TRO
// =====================================================

// Kiem tra chuoi co chua ky tu phan cach hay khong
static bool hopLeTruong(const string &s)
{
    return s.find('|') == string::npos &&
           s.find('\n') == string::npos &&
           s.find('\r') == string::npos;
}

// Tach cac truong tren mot dong
static vector<string> tachTruong(const string &line)
{
    vector<string> ketQua;
    stringstream ss(line);
    string truong;

    while (getline(ss, truong, '|'))
    {
        ketQua.push_back(truong);
    }

    // Xu ly truong cuoi rong neu dong ket thuc bang '|'
    if (!line.empty() && line.back() == '|')
    {
        ketQua.push_back("");
    }

    return ketQua;
}

// Chuyen chuoi sang so nguyen an toan
static bool chuyenSoNguyen(
    const string &s,
    int &ketQua)
{
    try
    {
        size_t viTri;
        long long n = stoll(s, &viTri);

        if (viTri != s.size() ||
            n < numeric_limits<int>::min() ||
            n > numeric_limits<int>::max())
        {
            return false;
        }

        ketQua = static_cast<int>(n);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// Chuyen chuoi sang long long an toan
static bool chuyenSoLon(
    const string &s,
    long long &ketQua)
{
    try
    {
        size_t viTri;
        long long n = stoll(s, &viTri);

        if (viTri != s.size())
        {
            return false;
        }

        ketQua = n;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// Kiem tra ma da ton tai trong danh sach dien thoai
static bool trungMaDT(
    DanhSach<DienThoai> &ds,
    const string &ma)
{
    return ds.timKiem([&](DienThoai &dt)
                      { return dt.maDT == ma; }) != nullptr;
}

// Kiem tra ma da ton tai trong danh sach khach hang
static bool trungMaKH(
    DanhSach<KhachHang> &ds,
    const string &ma)
{
    return ds.timKiem([&](KhachHang &kh)
                      { return kh.maKH == ma; }) != nullptr;
}

// Kiem tra ma da ton tai trong danh sach hoa don
static bool trungMaHD(
    DanhSach<HoaDon> &ds,
    const string &ma)
{
    return ds.timKiem([&](HoaDon &hd)
                      { return hd.maHD == ma; }) != nullptr;
}

// =====================================================
// DOC FILE DIEN THOAI
// =====================================================

static bool docDienThoai(
    DanhSach<DienThoai> &ds)
{
    ifstream file(FILE_DIEN_THOAI);

    // Chua co file thi xem nhu danh sach rong
    if (!file.is_open())
    {
        return true;
    }

    string line;
    int dong = 0;

    while (getline(file, line))
    {
        dong++;

        if (line.empty())
        {
            continue;
        }

        vector<string> f = tachTruong(line);

        if (f.size() != 6)
        {
            cerr << "Loi file dien thoai tai dong "
                 << dong << '\n';
            return false;
        }

        DienThoai dt;

        dt.maDT = f[0];
        dt.tenDT = f[1];
        dt.hangSX = f[2];
        dt.dungLuong = f[5];

        if (dt.maDT.empty() ||
            dt.tenDT.empty() ||
            dt.hangSX.empty() ||
            dt.dungLuong.empty() ||
            !chuyenSoLon(f[3], dt.giaBan) ||
            !chuyenSoNguyen(f[4], dt.soLuong) ||
            dt.giaBan <= 0 ||
            dt.soLuong < 0 ||
            trungMaDT(ds, dt.maDT))
        {

            cerr << "Du lieu dien thoai khong hop le tai dong "
                 << dong << '\n';
            return false;
        }

        ds.themCuoi(dt);
    }

    return !file.bad();
}

// =====================================================
// DOC FILE KHACH HANG
// =====================================================

static bool docKhachHang(
    DanhSach<KhachHang> &ds)
{
    ifstream file(FILE_KHACH_HANG);

    if (!file.is_open())
    {
        return true;
    }

    string line;
    int dong = 0;

    while (getline(file, line))
    {
        dong++;

        if (line.empty())
        {
            continue;
        }

        vector<string> f = tachTruong(line);

        if (f.size() != 4)
        {
            cerr << "Loi file khach hang tai dong "
                 << dong << '\n';
            return false;
        }

        KhachHang kh;

        kh.maKH = f[0];
        kh.hoTen = f[1];
        kh.soDienThoai = f[2];
        kh.diaChi = f[3];

        if (kh.maKH.empty() ||
            kh.hoTen.empty() ||
            kh.soDienThoai.empty() ||
            kh.diaChi.empty() ||
            trungMaKH(ds, kh.maKH))
        {

            cerr << "Du lieu khach hang khong hop le tai dong "
                 << dong << '\n';
            return false;
        }

        ds.themCuoi(kh);
    }

    return !file.bad();
}

// =====================================================
// DOC FILE HOA DON
// =====================================================

static bool docHoaDon(
    DanhSach<HoaDon> &ds,
    DanhSach<KhachHang> &dsKH,
    DanhSach<DienThoai> &dsDT)
{
    ifstream file(FILE_HOA_DON);

    if (!file.is_open())
    {
        return true;
    }

    string line;
    int dong = 0;

    while (getline(file, line))
    {
        dong++;

        if (line.empty())
        {
            continue;
        }

        vector<string> f = tachTruong(line);

        if (f.size() != 6)
        {
            cerr << "Loi file hoa don tai dong "
                 << dong << '\n';
            return false;
        }

        HoaDon hd;

        hd.maHD = f[0];
        hd.maKH = f[1];
        hd.maDT = f[2];
        hd.ngayBan = f[5];

        if (hd.maHD.empty() ||
            hd.maKH.empty() ||
            hd.maDT.empty() ||
            hd.ngayBan.empty() ||
            !chuyenSoNguyen(f[3], hd.soLuongMua) ||
            !chuyenSoLon(f[4], hd.donGia) ||
            hd.soLuongMua <= 0 ||
            hd.donGia <= 0 ||
            trungMaHD(ds, hd.maHD) ||
            !trungMaKH(dsKH, hd.maKH) ||
            !trungMaDT(dsDT, hd.maDT))
        {

            cerr << "Du lieu hoa don khong hop le tai dong "
                 << dong << '\n';
            return false;
        }

        // Khong tru ton kho khi doc hoa don.
        // Ton kho da duoc luu o file dien thoai.
        ds.themCuoi(hd);
    }

    return !file.bad();
}

// =====================================================
// DOC TAT CA DU LIEU
// =====================================================

bool docTatCaDuLieu(
    DanhSach<DienThoai> &dsDT,
    DanhSach<KhachHang> &dsKH,
    DanhSach<HoaDon> &dsHD)
{
    // Doc vao cac danh sach tam
    DanhSach<DienThoai> tamDT;
    DanhSach<KhachHang> tamKH;
    DanhSach<HoaDon> tamHD;

    bool hopLe =
        docDienThoai(tamDT) &&
        docKhachHang(tamKH) &&
        docHoaDon(tamHD, tamKH, tamDT);

    if (!hopLe)
    {
        cerr << "Doc du lieu that bai. "
             << "Du lieu dang su dung duoc giu nguyen.\n";
        return false;
    }

    // Chi thay the du lieu cu khi ca ba file hop le
    dsDT.hoanDoi(tamDT);
    dsKH.hoanDoi(tamKH);
    dsHD.hoanDoi(tamHD);

    cout << "Doc du lieu thanh cong!\n";
    cout << "So dien thoai: " << dsDT.kichThuoc() << '\n';
    cout << "So khach hang: " << dsKH.kichThuoc() << '\n';
    cout << "So hoa don: " << dsHD.kichThuoc() << '\n';

    return true;
}

// =====================================================
// LUU FILE DIEN THOAI
// =====================================================

static bool luuDienThoai(
    DanhSach<DienThoai> &ds)
{
    ofstream file(FILE_DIEN_THOAI);

    if (!file.is_open())
    {
        return false;
    }

    bool hopLe = true;

    ds.duyet([&](DienThoai &dt)
             {
        if (!hopLeTruong(dt.maDT) ||
            !hopLeTruong(dt.tenDT) ||
            !hopLeTruong(dt.hangSX) ||
            !hopLeTruong(dt.dungLuong)) {
            hopLe = false;
            return;
        }

        file << dt.maDT << '|'
             << dt.tenDT << '|'
             << dt.hangSX << '|'
             << dt.giaBan << '|'
             << dt.soLuong << '|'
             << dt.dungLuong << '\n'; });

    file.close();
    return hopLe && !file.fail();
}

// =====================================================
// LUU FILE KHACH HANG
// =====================================================

static bool luuKhachHang(
    DanhSach<KhachHang> &ds)
{
    ofstream file(FILE_KHACH_HANG);

    if (!file.is_open())
    {
        return false;
    }

    bool hopLe = true;

    ds.duyet([&](KhachHang &kh)
             {
        if (!hopLeTruong(kh.maKH) ||
            !hopLeTruong(kh.hoTen) ||
            !hopLeTruong(kh.soDienThoai) ||
            !hopLeTruong(kh.diaChi)) {
            hopLe = false;
            return;
        }

        file << kh.maKH << '|'
             << kh.hoTen << '|'
             << kh.soDienThoai << '|'
             << kh.diaChi << '\n'; });

    file.close();
    return hopLe && !file.fail();
}

// =====================================================
// LUU FILE HOA DON
// =====================================================

static bool luuHoaDon(
    DanhSach<HoaDon> &ds)
{
    ofstream file(FILE_HOA_DON);

    if (!file.is_open())
    {
        return false;
    }

    bool hopLe = true;

    ds.duyet([&](HoaDon &hd)
             {
        if (!hopLeTruong(hd.maHD) ||
            !hopLeTruong(hd.maKH) ||
            !hopLeTruong(hd.maDT) ||
            !hopLeTruong(hd.ngayBan)) {
            hopLe = false;
            return;
        }

        file << hd.maHD << '|'
             << hd.maKH << '|'
             << hd.maDT << '|'
             << hd.soLuongMua << '|'
             << hd.donGia << '|'
             << hd.ngayBan << '\n'; });

    file.close();
    return hopLe && !file.fail();
}

// =====================================================
// LUU TAT CA DU LIEU
// =====================================================

bool luuTatCaDuLieu(
    DanhSach<DienThoai> &dsDT,
    DanhSach<KhachHang> &dsKH,
    DanhSach<HoaDon> &dsHD)
{
    bool duLieuHopLe = true;
    dsDT.duyet([&](DienThoai &dt){
    if (!hopLeTruong(dt.maDT) ||
        !hopLeTruong(dt.tenDT) ||
        !hopLeTruong(dt.hangSX) ||
        !hopLeTruong(dt.dungLuong)) {
        duLieuHopLe = false;
    } });

    dsKH.duyet([&](KhachHang &kh){
    if (!hopLeTruong(kh.maKH) ||
        !hopLeTruong(kh.hoTen) ||
        !hopLeTruong(kh.soDienThoai) ||
        !hopLeTruong(kh.diaChi)) {
        duLieuHopLe = false;
    } });

    dsHD.duyet([&](HoaDon &hd){
    if (!hopLeTruong(hd.maHD) ||
        !hopLeTruong(hd.maKH) ||
        !hopLeTruong(hd.maDT) ||
        !hopLeTruong(hd.ngayBan)) {
        duLieuHopLe = false;
    } });

    if (!duLieuHopLe)
    {
        cerr << "Du lieu chua ky tu phan cach | hoac ky tu xuong dong!\n";
        cerr << "Khong tien hanh ghi file.\n";
        return false;
    }
    try
    {
        fs::create_directories("../Data");
    }
    catch (const fs::filesystem_error &e)
    {
        cerr << "Khong tao duoc thu muc Data: "
             << e.what() << '\n';
        return false;
    }

    bool okDT = luuDienThoai(dsDT);
    bool okKH = luuKhachHang(dsKH);
    bool okHD = luuHoaDon(dsHD);

    if (okDT && okKH && okHD)
    {
        cout << "Luu tat ca du lieu thanh cong!\n";
        return true;
    }

    cerr << "Co loi khi luu du lieu!\n";
    return false;
}
