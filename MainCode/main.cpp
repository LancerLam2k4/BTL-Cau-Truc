
#include <iostream>
#include <limits>
#include "FileManager.h"
#include "Models.h"
#include "DanhSach.h"
#include "DienThoai.h"
#include "KhachHang.h"
#include <limits>
#include "HoaDon.h"
using namespace std;

void menuDienThoai(DanhSach<DienThoai> &ds, DanhSach<HoaDon> &dsHoaDon)
{
    int chon = -1;

    do
    {
        cout << "\n====================================\n";
        cout << "       QUAN LY DIEN THOAI\n";
        cout << "====================================\n";
        cout << "1. Nhap danh sach dien thoai\n";
        cout << "2. In danh sach dien thoai\n";
        cout << "3. Them dien thoai\n";
        cout << "4. Sua dien thoai\n";
        cout << "5. Xoa dien thoai\n";
        cout << "6. Tim kiem theo ma\n";
        cout << "7. Tim kiem theo ten\n";
        cout << "8. Sap xep theo gia tang dan\n";
        cout << "9. Sap xep theo gia giam dan\n";
        cout << "10. Sap xep theo ton kho\n";
        cout << "11. Sap xep theo ten\n";
        cout << "12. Tim dien thoai dat nhat\n";
        cout << "13. Tim dien thoai re nhat\n";
        cout << "14. Tim ton kho nhieu nhat\n";
        cout << "15. Tim ton kho it nhat\n";
        cout << "16. Tong so luong trong kho\n";
        cout << "17. Gia ban trung binh\n";
        cout << "18. Dem so mau dien thoai\n";
        cout << "19. Tong gia tri ton kho\n";
        cout << "20. Dem dien thoai theo hang\n";
        cout << "21. Thong ke theo hang\n";
        cout << "22. Thong ke gia tren 15 trieu\n";
        cout << "23. Thong ke ton kho duoi 5\n";
        cout << "24. Thong ke ton kho tren 10\n";
        cout << "25. Thong ke theo khoang gia\n";
        cout << "0. Quay lai\n";
        cout << "====================================\n";
        cout << "Nhap lua chon: ";

        cin >> chon;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Vui long nhap so!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (chon)
        {
        case 1:
            nhapDanhSach(ds);
            break;
        case 2:
            inDanhSach(ds);
            break;
        case 3:
            themDienThoai(ds);
            break;
        case 4:
            suaDienThoai(ds);
            break;
        case 5:
            xoaDienThoai(ds, dsHoaDon);
            break;
        case 6:
            timTheoMa(ds);
            break;
        case 7:
            timTheoTen(ds);
            break;

        case 8:
            sapXepTheoGiaTang(ds);
            break;
        case 9:
            sapXepTheoGiaGiam(ds);
            break;
        case 10:
            sapXepTheoTonKho(ds);
            break;
        case 11:
            sapXepTheoTen(ds);
            break;

        case 12:
            timGiaCaoNhat(ds);
            break;
        case 13:
            timGiaThapNhat(ds);
            break;
        case 14:
            timTonKhoNhieuNhat(ds);
            break;
        case 15:
            timTonKhoItNhat(ds);
            break;

        case 16:
            tinhTongTonKho(ds);
            break;
        case 17:
            tinhGiaTrungBinh(ds);
            break;
        case 18:
            demSoMauDienThoai(ds);
            break;
        case 19:
            tinhGiaTriTonKho(ds);
            break;
        case 20:
            demTheoHang(ds);
            break;

        case 21:
            thongKeTheoHang(ds);
            break;
        case 22:
            thongKeGiaTren15Trieu(ds);
            break;
        case 23:
            thongKeTonKhoDuoi5(ds);
            break;
        case 24:
            thongKeTonKhoTren10(ds);
            break;
        case 25:
            thongKeTheoKhoangGia(ds);
            break;

        case 0:
            cout << "Quay lai menu chinh!\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

void menuKhachHang(
    DanhSach<KhachHang> &ds,
    DanhSach<HoaDon> &dsHoaDon)
{
    int chon = -1;

    do
    {
        cout << "\n========== QUAN LY KHACH HANG ==========\n";
        cout << "1.  Nhap danh sach khach hang\n";
        cout << "2.  In danh sach khach hang\n";
        cout << "3.  Them khach hang\n";
        cout << "4.  Sua thong tin khach hang\n";
        cout << "5.  Xoa khach hang\n";
        cout << "6.  Tim khach hang theo ma\n";
        cout << "7.  Tim khach hang theo ten\n";
        cout << "8.  Tim khach hang theo so dien thoai\n";
        cout << "9.  Sap xep theo ten tang dan\n";
        cout << "10. Sap xep theo ma tang dan\n";
        cout << "11. Dem so khach hang\n";
        cout << "12. Thong ke theo dia chi\n";
        cout << "0.  Quay lai menu chinh\n";
        cout << "========================================\n";
        cout << "Nhap lua chon: ";

        if (!(cin >> chon))
        {
            cout << "Vui long nhap mot so!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (chon)
        {
        case 1:
            nhapDanhSachKhachHang(ds);
            break;

        case 2:
            inDanhSachKhachHang(ds);
            break;

        case 3:
            themKhachHang(ds);
            break;

        case 4:
            suaKhachHang(ds);
            break;

        case 5:
            xoaKhachHang(ds, dsHoaDon);
            break;

        case 6:
            timKhachHangTheoMa(ds);
            break;

        case 7:
            timKhachHangTheoTen(ds);
            break;

        case 8:
            timKhachHangTheoSDT(ds);
            break;

        case 9:
            sapXepKhachHangTheoTen(ds);
            break;

        case 10:
            sapXepKhachHangTheoMa(ds);
            break;

        case 11:
            demSoKhachHang(ds);
            break;

        case 12:
            thongKeKhachHangTheoDiaChi(ds);
            break;

        case 0:
            cout << "Dang quay lai menu chinh...\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

void menuHoaDon(
    DanhSach<HoaDon> &dsHD,
    DanhSach<KhachHang> &dsKH,
    DanhSach<DienThoai> &dsDT)
{
    int chon = -1;

    do
    {
        cout << "\n========== QUAN LY HOA DON ==========\n";
        cout << "1.  Lap danh sach hoa don\n";
        cout << "2.  In danh sach hoa don\n";
        cout << "3.  Them hoa don\n";
        cout << "4.  Sua hoa don\n";
        cout << "5.  Xoa hoa don\n";
        cout << "6.  Tim hoa don theo ma\n";
        cout << "7.  Tim hoa don theo khach hang\n";
        cout << "8.  Tim hoa don theo dien thoai\n";
        cout << "9.  Sap xep theo ngay tang dan\n";
        cout << "10. Sap xep theo thanh tien giam dan\n";
        cout << "11. Tim hoa don co gia tri cao nhat\n";
        cout << "12. Tim hoa don co gia tri thap nhat\n";
        cout << "13. Tinh tong doanh thu\n";
        cout << "14. Tinh doanh thu trung binh\n";
        cout << "15. Dem so hoa don\n";
        cout << "16. Thong ke so dien thoai da ban\n";
        cout << "17. Thong ke hoa don theo ngay\n";
        cout << "0.  Quay lai menu chinh\n";
        cout << "=====================================\n";
        cout << "Nhap lua chon: ";

        if (!(cin >> chon))
        {
            cout << "Vui long nhap mot so!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            chon = -1;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (chon)
        {
        case 1:
            nhapDanhSachHoaDon(dsHD, dsKH, dsDT);
            break;

        case 2:
            inDanhSachHoaDon(dsHD);
            break;

        case 3:
            themHoaDon(dsHD, dsKH, dsDT);
            break;

        case 4:
            suaHoaDon(dsHD, dsDT);
            break;

        case 5:
            xoaHoaDon(dsHD, dsDT);
            break;

        case 6:
            timHoaDonTheoMa(dsHD);
            break;

        case 7:
            timHoaDonTheoKhachHang(dsHD);
            break;

        case 8:
            timHoaDonTheoDienThoai(dsHD);
            break;

        case 9:
            sapXepHoaDonTheoNgay(dsHD);
            break;

        case 10:
            sapXepHoaDonTheoThanhTien(dsHD);
            break;

        case 11:
            timHoaDonGiaTriCaoNhat(dsHD);
            break;

        case 12:
            timHoaDonGiaTriThapNhat(dsHD);
            break;

        case 13:
            tinhTongDoanhThu(dsHD);
            break;

        case 14:
            tinhDoanhThuTrungBinh(dsHD);
            break;

        case 15:
            demSoHoaDon(dsHD);
            break;

        case 16:
            thongKeSoLuongDienThoaiDaBan(dsHD);
            break;

        case 17:
            thongKeHoaDonTheoNgay(dsHD);
            break;

        case 0:
            cout << "Dang quay lai menu chinh...\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

int main()
{
    DanhSach<DienThoai> dsDienThoai;
    DanhSach<KhachHang> dsKhachHang;
    DanhSach<HoaDon> dsHoaDon;
    docTatCaDuLieu(dsDienThoai, dsKhachHang, dsHoaDon);
    int chon = -1;

    do
    {
        cout << "\n====================================\n";
        cout << "       QUAN LY BAN DIEN THOAI\n";
        cout << "====================================\n";
        cout << "1. Quan ly dien thoai\n";
        cout << "2. Quan ly khach hang \n";
        cout << "3. Quan ly hoa don \n";
        cout << "4. Doc du lieu tu file\n";
        cout << "5. Luu du lieu vao file\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "====================================\n";
        cout << "Nhap lua chon: ";

        cin >> chon;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Vui long nhap so!\n";
            continue;
        }

        switch (chon)
        {
        case 1:
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            menuDienThoai(dsDienThoai, dsHoaDon);
            break;

        case 2:
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            menuKhachHang(dsKhachHang, dsHoaDon);
            break;

        case 3:
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            menuHoaDon(dsHoaDon, dsKhachHang, dsDienThoai);
            break;
        case 4:
            docTatCaDuLieu(
                dsDienThoai,
                dsKhachHang,
                dsHoaDon);
            break;

        case 5:
            luuTatCaDuLieu(
                dsDienThoai,
                dsKhachHang,
                dsHoaDon);
            break;
        case 0:
            cout << "Dang luu du lieu...\n";

            if (luuTatCaDuLieu(
                    dsDienThoai,
                    dsKhachHang,
                    dsHoaDon))
            {
                cout << "Da luu du lieu. Tam biet!\n";
            }
            else
            {
                cout << "Luu du lieu that bai. "
                     << "Hay kiem tra lai cac file!\n";
            }
            break;

        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
