#ifndef CTAMGIAC_H
#define CTAMGIAC_H
#include "cDiem.h"


class cTamGiac
{
private:
    cDiem A, B, C;

    /* Phương thức: Tính độ dài ba cạnh AB, AC, BC và lưu vào d1, d2, d3.
     *              Dùng chung cho kiemTra(), tinhChuVi(), tinhDienTich()
     *              để tránh lặp code.
     */
    void getSides(double& d1, double& d2, double& d3) const;

public:
    // === THIẾT LẬP ============================================================

    /* Hàm tạo tam giác với ba đỉnh tại gốc tọa độ (chưa hợp lệ).
     * Dùng để khai báo biến trước khi nhập.
     */
    cTamGiac();

    cTamGiac(const cDiem& A, const cDiem& B, const cDiem& C); // Hàm tạo tam giác từ 3 đỉnh cho trước.

    // === NHẬP / XUẤT ===========================================================

    void nhap(); // Nhập 3 đỉnh từ bàn phím
    void xuat() const; // In tọa độ 3 đỉnh ra màn hình

    // === KIỂM TRA ==============================================================

    /* Xác định loại tam giác.
     * int – -1: vuông | 0: thường | 1: cân | 2: đều
     */
    int kiemTra() const;

    // === TÍNH TOÁN =============================================================

    double tinhChuVi() const; // Tính chu vi tam giác.
    double tinhDienTich() const; // Tính diện tích tam giác

    // === BIẾN ĐỔI HÌNH HỌC ======================================================

    cTamGiac tinhTien() const; // Tịnh tiến tam giác
    cTamGiac quay() const; // Quay tam giác
    cTamGiac viTu() const; // Phóng to hoặc thu nhỏ tam giác
};

#endif // CTAMGIAC_H
