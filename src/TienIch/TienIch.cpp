#include "TienIch.h"
#include <cctype>
#include <sstream>

std::string vietHoa(std::string s) {
    for (std::size_t i = 0; i < s.size(); i++) {
        s[i] = (char)std::toupper((unsigned char)s[i]);
    }
    return s;
}

std::string dinhDangTien(double soTien) {
    std::ostringstream os;
    os << (long long)(soTien + 0.5);             // lam tron den dong
    std::string s = os.str();
    // Chen dau cham sau moi 3 chu so, tinh tu ben phai
    for (int i = (int)s.size() - 3; i > 0; i -= 3) {
        s.insert(i, ".");
    }
    return s + "d";
}

bool doiChuoi(const std::string& s, int& ketQua) {
    std::istringstream is(s);
    int so;
    char thua;
    if (!(is >> so) || (is >> thua)) {           // khong phai so, hoac con ky tu thua
        return false;
    }
    ketQua = so;
    return true;
}

bool doiChuoi(const std::string& s, double& ketQua) {
    std::istringstream is(s);
    double so;
    char thua;
    if (!(is >> so) || (is >> thua)) {
        return false;
    }
    ketQua = so;
    return true;
}
