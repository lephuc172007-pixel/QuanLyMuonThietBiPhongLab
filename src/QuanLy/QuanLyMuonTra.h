// Chu so huu: TV5 (muon/tra - luong chinh), TV4 (lich su, qua han)
#ifndef QUANLYMUONTRA_H
#define QUANLYMUONTRA_H

#include <string>
#include <vector>
#include "Ngay.h"
#include "NguoiMuon.h"
#include "PhieuMuon.h"
#include "QuanLyThietBi.h"

class QuanLyMuonTra {
public:
    explicit QuanLyMuonTra(QuanLyThietBi& qlThietBi);   // association: dung chung, khong so huu
    ~QuanLyMuonTra();                                   // delete moi NguoiMuon*
    // Khong co nhu cau sao chep nen cam han ("= delete" khong co trong Lec03-05, phai tu tim hieu)
    QuanLyMuonTra(const QuanLyMuonTra&) = delete;
    QuanLyMuonTra& operator=(const QuanLyMuonTra&) = delete;

    // ===== TV5 - QuanLyMuonTra.cpp =====
    bool themNguoiMuon(const std::string& maSV, const std::string& hoTen,
                       const std::string& lop, std::string& thongBao);
    NguoiMuon* timNguoiMuon(const std::string& maSV) const;
    int soNguoiMuon() const;
    const NguoiMuon* layNguoiMuon(int i) const;

    // Kiem tra HET dieu kien truoc, roi moi ghi (giong removeItem Lab02 muc 2.4).
    // Thanh cong: maPhieuMoi = "PM001"...; that bai: thongBao ghi ly do.
    bool muonThietBi(const std::string& maSV, const std::string& maTB, const Ngay& ngayMuon,
                     int soNgay, std::string& maPhieuMoi, std::string& thongBao);
    bool traThietBi(const std::string& maPhieu, const Ngay& ngayTra, int mucHuHong,
                    std::string& thongBao);
    const PhieuMuon* timPhieu(const std::string& maPhieu) const;
    int soPhieu() const;
    const PhieuMuon* layPhieu(int i) const;

    // ===== TV4 - QuanLyMuonTra_LichSu.cpp (chuc nang mo rong) =====
    std::vector<const PhieuMuon*> lichSuTheoSV(const std::string& maSV) const;
    std::vector<const PhieuMuon*> lichSuTheoThietBi(const std::string& maTB) const;
    std::vector<const PhieuMuon*> danhSachQuaHan(const Ngay& homNay) const;

private:
    QuanLyThietBi& qlThietBi_;
    std::vector<NguoiMuon*> dsNguoiMuon_;     // so huu
    std::vector<PhieuMuon> dsPhieu_;          // composition
    int demPhieu_;                            // sinh ma PM001, PM002...
    PhieuMuon* timPhieuSua(const std::string& maPhieu);
};

#endif
