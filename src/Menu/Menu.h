// Chu so huu: TV5
// Khai bao cac ham menu, moi nguoi viet phan cua minh trong 1 file Menu_*.cpp.
// Menu chi nhap / xuat va goi lop quan ly, khong tinh tien, khong tu kiem tra quy tac muon.
#ifndef MENU_H
#define MENU_H

#include "BaoCaoThongKe.h"
#include "QuanLyMuonTra.h"
#include "QuanLyThietBi.h"

void taoDuLieuMau(QuanLyThietBi& qlTB, QuanLyMuonTra& qlMT);   // DuLieuMau.cpp
void menuThietBi(QuanLyThietBi& qlTB);                         // TV2 - Menu_ThietBi.cpp
void menuTimKiem(const QuanLyThietBi& qlTB);                   // TV2 - Menu_ThietBi.cpp
void menuMuonTra(const QuanLyThietBi& qlTB, QuanLyMuonTra& qlMT);   // TV5 - Menu_MuonTra.cpp
void menuSapXep(const QuanLyThietBi& qlTB);                    // TV5 - Menu_SapXep.cpp
void menuThongKe(const BaoCaoThongKe& baoCao);                 // TV3 - Menu_ThongKe.cpp
void menuLichSu(const QuanLyMuonTra& qlMT);                    // TV4 - Menu_LichSu.cpp
void menuFile(QuanLyThietBi& qlTB);                            // TV1 - Menu_File.cpp

#endif
