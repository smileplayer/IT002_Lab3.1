#ifndef CDIEM_H
#define CDIEM_H


class cDiem
{
private:
    double x, y;

public:
    // ===== THIẾT LẬP ==========================
    cDiem(); // khởi tạo điểm
    cDiem(double x, double y); // khởi tạo điểm tại tọa độ (x, y)

    // ===== GETTER ==============================
    double getX() const; // trả về hoành độ
    double getY() const; // trả về tung độ

    // ===== NHẬP / XUẤT ==========================
    void nhap(); // nhập tọa độ diểm
    void xuat() const; // xuất tọa độ điểm

    // ===== TÍNH TOÁN ===========================
    double tinhKhoangCach(const cDiem& b) const; // tính khoảng cách 2 điểm

    // ===== BIẾN ĐỔI HÌNH HỌC =====================
    cDiem tinhTien(double a, double b) const; // tịnh tiến điểm
    cDiem quay(const cDiem& I, double rad) const; // quay điểm
    cDiem viTu(const cDiem& I, double k) const; // phép vị tự (dùng cho phóng to, thu nhỏ)
};

#endif // CDIEM_H
