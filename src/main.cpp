#include <iostream>
#include "cTamGiac.h"
using namespace std;


int main()
{
    cTamGiac a;

    cout << "=== NHAP TAM GIAC ===\n";
    a.nhap();

    cout << "\n=== THONG TIN TAM GIAC ===\n";
    a.xuat();

    // ===== Kiểm tra loại tam giác ===================
    int loai = a.kiemTra();
    cout << "Loai tam giac: ";
    if (loai == -1) cout << "Tam giac vuong\n";
    else if (loai ==  2) cout << "Tam giac deu\n";
    else if (loai ==  1) cout << "Tam giac can\n";
    else cout << "Tam giac thuong\n";

    // ===== Tính toán ================================
    cout << "Chu vi  : " << a.tinhChuVi()    << "\n";
    cout << "Dien tich: " << a.tinhDienTich() << "\n";

    // ===== Các phép biến hình =======================

    // Tịnh tiến
    cout << "\n=== TINH TIEN ===";
    cTamGiac b = a.tinhTien();
    cout << "Tam giac sau khi tinh tien:\n";
    b.xuat();

    // Quay
    cout << "\n=== QUAY ===\n";
    cTamGiac c = a.quay();
    cout << "Tam giac sau khi quay:\n";
    c.xuat();

    // Vị tự (phóng to / thu nhỏ)
    cout << "\n=== VI TU ===\n";
    cTamGiac d = a.viTu();
    cout << "Tam giac sau khi vi tu:\n";
    d.xuat();

    return 0;
}
