// TV5
#include <iostream>
#include "Menu.h"
#include "NhapLieu.h"
#include "TienIch.h"

static void muon(const QuanLyThietBi& qlTB, QuanLyMuonTra& qlMT) {
    std::cout << "Thiet bi dang san sang:\n";
    for (int i = 0; i < qlTB.soLuong(); i++) {
        const ThietBi* tb = qlTB.layTheoViTri(i);
        if (tb->coTheMuon()) {
            std::cout << *tb << "\n   coc " << dinhDangTien(tb->tinhTienCoc())      // da hinh
                      << ", muon toi da " << tb->soNgayMuonToiDa() << " ngay\n";
        }
    }
    std::string maSV = nhapChuoi("MSSV: ");
    std::string maTB = nhapChuoi("Ma thiet bi: ");
    Ngay ngayMuon = nhapNgay("Ngay muon");
    int soNgay = nhapSoNguyen("So ngay muon: ", 1, 365);
    std::string maPhieu, thongBao;
    if (qlMT.muonThietBi(maSV, maTB, ngayMuon, soNgay, maPhieu, thongBao)) {
        std::cout << "Da lap phieu:\n" << *qlMT.timPhieu(maPhieu) << "\n";
    } else {
        std::cout << "Khong cho muon: " << thongBao << "\n";
    }
}

static void tra(QuanLyMuonTra& qlMT) {
    std::string maPhieu = nhapChuoi("Ma phieu (vd PM001): ");
    Ngay ngayTra = nhapNgay("Ngay tra");
    int muc = nhapSoNguyen("Kiem tra: 0. Binh thuong  1. Hu nhe  2. Hu nang / mat: ", 0, 2);
    std::string thongBao;
    if (!qlMT.traThietBi(maPhieu, ngayTra, muc, thongBao)) {
        std::cout << "Khong tra duoc: " << thongBao << "\n";
        return;
    }
    const PhieuMuon* p = qlMT.timPhieu(maPhieu);
    std::cout << "Da tra:\n" << *p << "\n"
              << "Tre " << p->soNgayTre(ngayTra) << " ngay, hoan lai " << dinhDangTien(p->tienHoanLai())
              << ", thu them " << dinhDangTien(p->tienThuThem()) << "\n"
              << "Tinh trang thiet bi: " << tenTinhTrang(p->getThietBi()->getTinhTrang()) << "\n";
}

void menuMuonTra(const QuanLyThietBi& qlTB, QuanLyMuonTra& qlMT) {
    std::cout << "\n--- Muon / tra ---\n"
              << "1. Muon thiet bi\n2. Tra thiet bi\n3. Danh sach phieu\n4. Them sinh vien\n"
              << "5. Danh sach sinh vien\n0. Quay lai\n";
    int chon = nhapSoNguyen("Chon: ", 0, 5);
    if (chon == 1) {
        muon(qlTB, qlMT);
    } else if (chon == 2) {
        tra(qlMT);
    } else if (chon == 3) {
        for (int i = 0; i < qlMT.soPhieu(); i++) {
            std::cout << *qlMT.layPhieu(i) << "\n";
        }
    } else if (chon == 4) {
        std::string maSV = nhapChuoi("MSSV (8 chu so): ");
        std::string hoTen = nhapChuoi("Ho ten: ");
        std::string lop = nhapChuoi("Lop: ");
        std::string thongBao;
        if (qlMT.themNguoiMuon(maSV, hoTen, lop, thongBao)) {
            std::cout << "Da them sinh vien\n";
        } else {
            std::cout << "Khong them duoc: " << thongBao << "\n";
        }
    } else if (chon == 5) {
        for (int i = 0; i < qlMT.soNguoiMuon(); i++) {
            std::cout << *qlMT.layNguoiMuon(i) << "\n";
        }
    }
}
