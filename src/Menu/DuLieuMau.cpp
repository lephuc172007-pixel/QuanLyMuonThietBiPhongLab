// Du lieu mau de demo nhanh. Ten, gia, MSSV deu la so gia dinh.
// TV1: cam bien, TV2: bo mach, TV3: may do, TV4: sinh vien va phieu, TV5: gop lai.
#include "BoMach.h"
#include "CamBien.h"
#include "MayDo.h"
#include "Menu.h"

void taoDuLieuMau(QuanLyThietBi& qlTB, QuanLyMuonTra& qlMT) {
    qlTB.themThietBi(new CamBien("CB01", "Cam bien nhiet do", 120000, "Nhiet do", 1));
    qlTB.themThietBi(new CamBien("CB02", "Cam bien khoang cach", 45000, "Khoang cach", 1));
    qlTB.themThietBi(new CamBien("CB03", "Bo cam bien nhieu mon", 650000, "Tong hop", 37));
    qlTB.themThietBi(new BoMach("BM01", "Bo mach loai A", 250000, "Chip A", 20));
    qlTB.themThietBi(new BoMach("BM02", "Bo mach loai B", 180000, "Chip B", 34));
    qlTB.themThietBi(new BoMach("BM03", "Bo mach loai C", 2200000, "Chip C", 40));
    qlTB.themThietBi(new MayDo("MD01", "Dong ho do dien", 2500000, "0-1000V", 200000));
    qlTB.themThietBi(new MayDo("MD02", "May hien song", 9500000, "0-100MHz", 500000));
    qlTB.themThietBi(new MayDo("MD03", "May do linh kien", 3200000, "0-10MOhm", 300000));

    std::string maPhieu, thongBao;
    qlMT.themNguoiMuon("26000001", "Sinh vien Mot", "CNTT-A", thongBao);
    qlMT.themNguoiMuon("26000002", "Sinh vien Hai", "CNTT-A", thongBao);
    qlMT.themNguoiMuon("26000003", "Sinh vien Ba", "CNTT-B", thongBao);
    qlMT.themNguoiMuon("26000004", "Sinh vien Bon", "CNTT-B", thongBao);

    qlMT.muonThietBi("26000001", "BM01", Ngay(12, 12, 2026), 7, maPhieu, thongBao);   // PM001: dang muon
    qlMT.muonThietBi("26000002", "CB02", Ngay(1, 12, 2026), 5, maPhieu, thongBao);    // PM002: han 06/12
    qlMT.muonThietBi("26000001", "CB01", Ngay(5, 12, 2026), 5, maPhieu, thongBao);    // PM003
    qlMT.traThietBi("PM003", Ngay(8, 12, 2026), 0, thongBao);                         // PM003: da tra
    qlTB.guiBaoTri("MD02");
}
