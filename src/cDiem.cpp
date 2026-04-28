#include <iostream>
#include <cmath>
#include "cDiem.h"
using namespace std;

// ===============================================================================
// HÀM HỖ TRỢ (chỉ dùng nội bộ trong file này)
// ===============================================================================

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

/* Hàm đọc một số thực từ bàn phím, lặp lại nếu người dùng nhập sai.
 * Input : prompt (const char*) – chuỗi nhắc nhập
 * Output: val (double) – giá trị hợp lệ người dùng nhập vào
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

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo mặc định: khởi tạo điểm tại gốc tọa độ (0, 0).
 * Input : Không có
 * Output: Đối tượng cDiem với x = 0, y = 0
 */
cDiem::cDiem() : x(0), y(0) {}

/* Hàm tạo có tham số: khởi tạo điểm tại (x, y) cho trước.
 * Input : x (double) – hoành độ
 *         y (double) – tung độ
 * Output: Đối tượng cDiem với tọa độ đã cho
 */
cDiem::cDiem(double x, double y) : x(x), y(y) {}

// ===============================================================================
// GETTER
// ===============================================================================

/*
 * Phương thức: getX() / getY()
 * Mô tả      : Trả về hoành độ / tung độ.
 * Input      : Không có
 * Output     : Giá trị double của x hoặc y
 */
double cDiem::getX() const { return x; }
double cDiem::getY() const { return y; }

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Phương thức nhập tọa độ điểm từ bàn phím (có kiểm tra lỗi nhập)
 * Input     : Người dùng nhập hai số thực từ bàn phím
 * Output    : x, y được cập nhật; không có giá trị trả về
 * Giải thuật: Gọi readDouble() lần lượt cho x và y.
 *             readDouble() dùng vòng lặp: đọc → kiểm tra cin.fail()
 *             → nếu lỗi thì xóa buffer và nhập lại.
 */
void cDiem::nhap()
{
    x = readDouble("Nhap hoanh do: ");
    y = readDouble("Nhap tung do: ");
}

/* Phương thức in tọa độ điểm ra màn hình
 * Input : Không có
 * Output: Chuỗi "(x, y)" được in ra màn hình
 */
void cDiem::xuat() const
{
    cout << '(' << format(x) << ", " << format(y) << ")\n";
}

// ===============================================================================
// TÍNH TOÁN
// ===============================================================================

/* Phương thức tính khoảng cách từ điểm hiện tại đến điểm b
 * Input     : b (const cDiem&) - điểm caanf tính khoảng cách đến
 * Output    : Khoảng cách (double, >=0)
 * Giải thuật: Công thức khoảng cách Euclid:
 *              d = sqrt((x2-x1)^2 + (y2-y1)^2)
 */
double cDiem::tinhKhoangCach(const cDiem& b) const
{
    double dx = x - b.x, dy = y - b.y;
    return sqrt(dx*dx + dy*dy);
}

// ===============================================================================
// BIẾN ĐỔI HÌNH HỌC
// ===============================================================================

/* Phương thức tịnh tiến điểm theo vector (dx, dy)
 * Input     : dx (double) - hoành độ vector
 *             dy (double) - tung độ vector
 * Output    : cDiem mới sau khi tịnh tiến  có tọa độ (x', y')
 * Giải thuật: Tọa độ điểm mới sau khi tịnh tiến được tính theo công thức:
  *             x' = x + dx,  y' = y + dy.
 *              Trả về điểm mới bằng hàm tạo.
 */
cDiem cDiem::tinhTien(double dx, double dy) const
{
    return cDiem(format(x + dx), format(y + dy));
}

/* Phương thức quay điểm quanh tâm I một góc rad (radian, ngược chiều kim đồng hồ)
 * Input     : I (const cDiem&) – tâm quay
 *             rad (double)     – góc quay (radian)
 * Output    : cDiem mới sau khi quay có tọa độ (x', y')
 * Giải thuật:
 *   Bước 1 – Chuyển sang tọa độ tương đối so với tâm quay I:
 *             relX = x - I.x,  relY = y - I.y
 *   Bước 2 – Tọa độ điểm mới sau khi quay được tính theo công thức:
 *             x' = I.x + relX*cos(rad) - relY*sin(rad)
 *             y' = I.y + relX*sin(rad) + relY*cos(rad)
 *   Bước 3 – Trả về điểm mới.
 */
cDiem cDiem::quay(const cDiem& I, double rad) const
{
    double relX = x - I.x, relY = y - I.y;
    return cDiem(
        format(I.x + relX * cos(rad) - relY * sin(rad)),
        format(I.y + relX * sin(rad) + relY * cos(rad))
    );
}

/* Phương thức vị tự tâm I tỉ số k.
 * Input     : I (const cDiem&) – tâm vị tự
 *             k (double)       – tỉ số vị tự (k ≠ 0)
 * Output    : cDiem mới sau phép vị tự
 * Giải thuật:
 *   Phép vị tự tâm I tỉ số k: P' = I + k*(P - I)
 *   Tách theo từng trục:
 *             x' = I.x + k*(x - I.x)
 *             y' = I.y + k*(y - I.y)
 *             k > 1   → phóng to
 *             0 < k < 1 → thu nhỏ
 *             k < 0   → vị tự qua tâm
 */
cDiem cDiem::viTu(const cDiem& I, double k) const
{
    return cDiem(
        format(I.x + k * (x - I.x)),
        format(I.y + k * (y - I.y))
    );
}
