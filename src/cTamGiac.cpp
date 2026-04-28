#include <iostream>
#include <cmath>
#include <string>
#include "cTamGiac.h"
#include "cDiem.h"
using namespace std;

// ===============================================================================
// HÀM HỖ TRỢ (chỉ dùng nội bộ file)
// ===============================================================================

/* Hàm đọc một số thực từ bàn phím, lặp lại nếu người dùng nhập sai.
 * Input   : prompt (const char*) – chuỗi nhắc nhập
 * Output  : val (double) – giá trị hợp lệ người dùng nhập vào
 * Giải thuật:
 *   1. In chuỗi prompt ra màn hình.
 *   2. Đọc giá trị vào val bằng cin >>.
 *   3. Nếu cin.fail() (nhập ký tự không phải số):
 *      - Gọi cin.clear() để xóa cờ lỗi.
 *      - Gọi cin.ignore() để bỏ dữ liệu rác trong buffer.
 *      - In thông báo lỗi và quay lại bước 1.
 *   4. Nếu hợp lệ, trả về val.
 */

static double readDouble(const char* prompt)
{

    double val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (!cin.fail()) return val;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Gia tri khong hop le, vui long nhap lai.\n";
    }
}

/* Hàm đọc số nguyên từ bàn phím, lặp lại nếu người dùng nhập sai
 * Mô tả   : Đọc một số nguyên từ bàn phím, lặp lại nếu nhập sai.
 * Giải thuật: Tương tự readDouble nhưng dùng kiểu int.
 * Input   : prompt (const char*) - chuỗi nhắc nhập
 * Output  : val (int) – số nguyên hợp lệ
 */
static int readInt(const char* prompt)
{
    int val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (!cin.fail()) return val;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vui long nhap so nguyen.\n";
    }
}

/* Hàm   : Kiểm tra ba điểm có tạo thành tam giác hợp lệ không.
 * Giải thuật: Tính ba cạnh d1, d2, d3.
 *             Tam giác hợp lệ khi và chỉ khi thỏa cả ba bất đẳng thức:
 *             d1 + d2 > d3, d1 + d3 > d2, d2 + d3 > d1.
 * Input   : A, B, C (const cDiem&) – ba đỉnh cần kiểm tra
 * Output  : true nếu hợp lệ, false nếu không
 */
static bool isValid(const cDiem& A, const cDiem& B, const cDiem& C)
{
    double d1 = A.tinhKhoangCach(B);
    double d2 = A.tinhKhoangCach(C);
    double d3 = B.tinhKhoangCach(C);
    return d1 + d2 > d3 && d1 + d3 > d2 && d2 + d3 > d1;
}

/* Hàm làm tròn số thực đến 4 chữ số thập phân
 * Input: double x - số cần làm tròn
 * Output: double - số đã làm tròn
 * Ý tưởng:
 * - Nhân x với 10000
 * - Làm tròn đến hàng đơn vị (round)
 * - Chia lại cho 10000
*/
static double format(double x)
{
   x = round(x * 10000) / 10000;
   if (fabs(x) < 1e-9) x = 0; // ép về 0 nếu quá nhỏ
   return x;
}

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo mặc định: ba đỉnh đều tại (0, 0).
 * Input  : Không có
 * Output : Đối tượng cTamGiac với A = B = C = (0, 0)
 * (Chưa phải tam giác hợp lệ — chỉ dùng để khai báo biến.)
 */
cTamGiac::cTamGiac() {}

/*
 * Hàm tạo có tham số: nhận ba đỉnh A, B, C sẵn có.
 * Giải thuật         : Dùng initializer list để khởi tạo trực tiếp.
 * Input  : A, B, C (cDiem) – ba đỉnh
 * Output : Đối tượng cTamGiac đã được thiết lập
 */
cTamGiac::cTamGiac(const cDiem& A, const cDiem& B, const cDiem& C)
    : A(A), B(B), C(C) {}

// ===============================================================================
// HELPER RIÊNG CỦA LỚP
// ===============================================================================

/* Phương thức tính độ dài 3 cạnh tam giác.
 * Giải thuật : Gọi tinhKhoangCach() cho từng cặp đỉnh.
 *              d1 = |AB|, d2 = |AC|, d3 = |BC|
 *              Kết quả trả về qua tham chiếu.
 * Input     : Không có (đọc từ A, B, C của đối tượng)
 * Output    : d1 = |AB|, d2 = |AC|, d3 = |BC| (truyền qua tham chiếu)
 */
void cTamGiac::getSides(double& d1, double& d2, double& d3) const
{
    d1 = A.tinhKhoangCach(B);
    d2 = A.tinhKhoangCach(C);
    d3 = B.tinhKhoangCach(C);
}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Phương thức: Nhập ba đỉnh từ bàn phím. Lặp lại nếu ba điểm không
 *              tạo thành tam giác hợp lệ.
 * Giải thuật : Gọi nhap() cho A, B, C → kiểm tra bất đẳng thức tam giác
 *              → nếu không hợp lệ thì nhập lại.
 * Input      : Người dùng nhập 6 số thực (hoành độ và tung độ của A, B, C)
 * Output     : A, B, C được cập nhật; không có giá trị trả về
 */
void cTamGiac::nhap()
{
    do
    {
        cout << "Nhap diem thu nhat:\n"; A.nhap();
        cout << "Nhap diem thu hai:\n";  B.nhap();
        cout << "Nhap diem thu ba:\n";   C.nhap();
        if (isValid(A, B, C)) break;
        cout << "\nTam giac khong hop le, vui long nhap lai.\n";
    } while (true);
}

/* Phương thức: In tọa độ 3 đỉnh ra màn hình.
 * Giải thuật : Gọi xuat() cho từng đỉnh A, B, C.
 * Input      : Không có
 * Output     : In "3 dinh tam giac:" và tọa độ A, B, C ra stdout
 */
void cTamGiac::xuat() const
{
    cout << "3 dinh tam giac:\n";
    cout << "  A = "; A.xuat();
    cout << "  B = "; B.xuat();
    cout << "  C = "; C.xuat();
}

// ===============================================================================
// KIỂM TRA
// ===============================================================================

/* Phương thức: Kiểm tra loại tam giác.
 * Giải thuật :
 *   1. Tính ba cạnh d1, d2, d3.
 *   2. Kiểm tra vuông: một trong ba tổng bình phương hai cạnh
 *      bằng bình phương cạnh còn lại (dùng fabs() để so sánh double).
 *   3. Kiểm tra đều: cả ba cạnh bằng nhau.
 *   4. Kiểm tra cân: có ít nhất hai cạnh bằng nhau.
 *   5. Nếu không thỏa điều kiện nào: tam giác thường.
 *   Lưu ý: vuông được ưu tiên kiểm tra trước cân/đều.
 * Input      : Không có
 * Output     : int – -1: vuông | 0: thường | 1: cân | 2: đều
 */
int cTamGiac::kiemTra() const
{
    double d1, d2, d3;
    getSides(d1, d2, d3);

    const double EPS = 1e-9;

    // Kiểm tra vuông (ưu tiên đầu tiên)
    if (fabs(d1*d1 + d2*d2 - d3*d3) < EPS ||
        fabs(d1*d1 + d3*d3 - d2*d2) < EPS ||
        fabs(d2*d2 + d3*d3 - d1*d1) < EPS) return -1;

    // Kiểm tra đều (ba cạnh bằng nhau)
    if (fabs(d1-d2) < EPS && fabs(d2-d3) < EPS) return 2;

    // Kiểm tra cân (có ít nhất hai cạnh bằng nhau)
    if (fabs(d1-d2) < EPS || fabs(d2-d3) < EPS || fabs(d1-d3) < EPS) return 1;

    return 0; // tam giác thường
}

// ===============================================================================
// TÍNH TOÁN
// ===============================================================================

/* Phương thức: Tính chu vi tam giác
 * Giải thuật : C = d1 + d2 + d3 (tổng ba cạnh)
 * Input      : Không có
 * Output     : Chu vi (double)
 */
double cTamGiac::tinhChuVi() const
{
    double d1, d2, d3;
    getSides(d1, d2, d3);
    return format(d1 + d2 + d3);
}

/* Phương thức: Tính diện tích tam giác
 * Giải thuật : Công thức Heron:
 *              p = (d1 + d2 + d3) / 2
 *              S = sqrt(p * (p-d1) * (p-d2) * (p-d3))
 * Input      : Không có
 * Output     : Diện tích (double, >= 0)
 */
double cTamGiac::tinhDienTich() const
{
    double d1, d2, d3;
    getSides(d1, d2, d3);
    double p = (d1 + d2 + d3) / 2.0;
    return format(sqrt(p * (p-d1) * (p-d2) * (p-d3)));
}

// ===============================================================================
// BIẾN ĐỔI HÌNH HỌC
// ===============================================================================

/*
 * Phương thức: Tịnh tiến tam giác theo vector có tọa độ (a, b) nhập từ bàn phím
 * Giải thuật : Nhập a, b → áp dụng tinhTien(a, b) lên từng đỉnh A, B, C.
 * Input      : Người dùng nhập hai số thực (hoành độ, tung độ của vector)
 * Output     : cTamGiac mới sau khi tịnh tiến.
 */
cTamGiac cTamGiac::tinhTien() const
{
    double a = readDouble("\nNhap hoanh do vector tinh tien: ");
    double b = readDouble("Nhap tung do vector tinh tien: ");
    return cTamGiac(A.tinhTien(a,b), B.tinhTien(a,b), C.tinhTien(a,b));
}

/* Phương thức: quay tam giác quanh tâm I một góc nhập từ bàn phím.
 * Giải thuật : Nhập tâm I, chọn đơn vị (độ/radian), nhập góc
 *              → chuyển đổi sang radian nếu cần
 *              → áp dụng quay(I, rad) lên từng đỉnh A, B, C.
 * Input      : Tâm quay I (cDiem), đơn vị góc (int: 0/1), góc quay (double)
 * Output     : cTamGiac mới sau khi quay
 */
cTamGiac cTamGiac::quay() const
{
    cDiem I;
    cout << "Nhap tam quay:\n";
    I.nhap();

    int kt;
    do
    {
        kt = readInt("Chon don vi goc quay (1: do, 0: radian): ");
        if (kt == 0 || kt == 1) break;
        cout << "Vui long nhap 0 hoac 1.\n";
    } while (true);

    double rad = readDouble("Nhap goc quay: ");
    if (kt) rad = rad * M_PI / 180.0;

    return cTamGiac(A.quay(I,rad), B.quay(I,rad), C.quay(I,rad));
}

/* Phương thức: Phóng to hoặc thu nhỏ tam giác theo phép vị tự
 * Giải thuật : Chọn phóng to (k) hay thu nhỏ (1/k)
 *              → nhập tâm I và hệ số k (k ≠ 0)
 *              → áp dụng viTu(I, k) lên từng đỉnh A, B, C.
 * Input      : Lựa chọn (int: 0/1), tâm vị tự I (cDiem), hệ số k (double)
 * Output     : cTamGiac mới sau phép vị tự
 */
cTamGiac cTamGiac::viTu() const
{
    int kt;
    do
    {
        kt = readInt("Phong to (0) hay thu nho (1)? ");
        if (kt == 0 || kt == 1) break;
        cout << "Vui long nhap 0 hoac 1.\n";
    } while (true);

    cDiem I;
    string s = kt ? "thu nho" : "phong to";
    cout << "Nhap tam " << s << ":\n";
    I.nhap();

    double k;
    while (true)
    {
        k = readDouble("Nhap he so: ");
        if (fabs(k) < 1e-9)
        {
            cout << "He so khong the bang 0, vui long nhap lai.\n";
            continue;
        }
        else if (kt && fabs(k) < 1)
        {
            cout << "He so thu nho can >= 1.\n";
            continue;
        }

        break;
    }

    if (kt) k = 1.0 / k;
    return cTamGiac(A.viTu(I,k), B.viTu(I,k), C.viTu(I,k));
}
