// Chu so huu: TV5
// Ham dung chung cho moi file, khong nhap/xuat Console.
#ifndef TIENICH_H
#define TIENICH_H

#include <string>

std::string vietHoa(std::string s);              // "bm01" -> "BM01"
std::string dinhDangTien(double soTien);         // 1250000 -> "1.250.000d"

// Doi chuoi sang so. Tra ve false neu chuoi co ky tu la (vd "12abc"), khi do ketQua giu nguyen.
// Hai ham cung ten, khac kieu tham so: chong ham (Lec02 muc 4)
bool doiChuoi(const std::string& s, int& ketQua);
bool doiChuoi(const std::string& s, double& ketQua);

#endif
