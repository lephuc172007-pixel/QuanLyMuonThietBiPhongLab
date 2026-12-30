// TV5: luong chinh muon - tra
#include "QuanLyMuonTra.h"
#include <sstream>
#include <stdexcept>
#include "TienIch.h"

QuanLyMuonTra::QuanLyMuonTra(QuanLyThietBi& qlThietBi) : qlThietBi_(qlThietBi), demPhieu_(0) {}

QuanLyMuonTra::~QuanLyMuonTra() {
    for (std::size_t i = 0; i < dsNguoiMuon_.size(); i++) {
        delete dsNguoiMuon_[i];                     // khong delete thiet bi: QuanLyThietBi so huu
    }
}

bool QuanLyMuonTra::themNguoiMuon(const std::string& maSV, const std::string& hoTen,
                                  const std::string& lop, std::string& thongBao) {
    if (timNguoiMuon(maSV) != nullptr) {
        thongBao = "MSSV " + maSV + " da co";
        return false;
    }
    try {
        dsNguoiMuon_.push_back(new NguoiMuon(maSV, hoTen, lop));
    } catch (const std::invalid_argument& e) {
        thongBao = e.what();
        return false;
    }
    return true;
}

NguoiMuon* QuanLyMuonTra::timNguoiMuon(const std::string& maSV) const {
    for (std::size_t i = 0; i < dsNguoiMuon_.size(); i++) {
        if (dsNguoiMuon_[i]->getMaSV() == maSV) {
            return dsNguoiMuon_[i];
        }
    }
    return nullptr;
}

int QuanLyMuonTra::soNguoiMuon() const { return (int)dsNguoiMuon_.size(); }

const NguoiMuon* QuanLyMuonTra::layNguoiMuon(int i) const {
    if (i < 0 || i >= soNguoiMuon()) {
        return nullptr;
    }
    return dsNguoiMuon_[i];
}

bool QuanLyMuonTra::muonThietBi(const std::string& maSV, const std::string& maTB, const Ngay& ngayMuon,
                                int soNgay, std::string& maPhieuMoi, std::string& thongBao) {
    // ----- Buoc 1: kiem tra het dieu kien, chua thay doi gi -----
    NguoiMuon* nm = timNguoiMuon(maSV);
    if (nm == nullptr) {
        thongBao = "Khong tim thay sinh vien " + maSV;
        return false;
    }
    ThietBi* tb = qlThietBi_.timTheoMa(maTB);
    if (tb == nullptr) {
        thongBao = "Khong tim thay thiet bi " + maTB;
        return false;
    }
    if (!tb->coTheMuon()) {                         // quy tac cua de 7
        thongBao = "Thiet bi " + tb->getMa() + " khong muon duoc, tinh trang: " + tenTinhTrang(tb->getTinhTrang());
        return false;
    }
    if (!nm->coTheMuonThem()) {
        thongBao = "Sinh vien dang muon du so thiet bi toi da";
        return false;
    }
    for (std::size_t i = 0; i < dsPhieu_.size(); i++) {
        if (dsPhieu_[i].getThietBi() == tb && ngayMuon < dsPhieu_[i].getNgayTra()) {
            thongBao = "Ngay muon truoc ngay tra lan truoc (" + std::string(dsPhieu_[i].getNgayTra()) + ")";
            return false;
        }
    }

    // ----- Buoc 2: hop le roi moi ghi -----
    std::ostringstream ma;
    ma << "PM" << (demPhieu_ + 1 < 10 ? "00" : demPhieu_ + 1 < 100 ? "0" : "") << demPhieu_ + 1;
    try {
        dsPhieu_.push_back(PhieuMuon(ma.str(), nm, tb, ngayMuon, soNgay));   // PhieuMuon kiem tra so ngay
    } catch (const std::exception& e) {
        std::ostringstream loi;
        loi << e.what() << " (" << tb->loai() << ": 1 den " << tb->soNgayMuonToiDa() << " ngay)";
        thongBao = loi.str();
        return false;
    }
    demPhieu_++;
    tb->danhDauDaMuon();                            // goi duoc vi la lop ban cua ThietBi
    nm->tangSoDangMuon();
    maPhieuMoi = ma.str();
    return true;
}

bool QuanLyMuonTra::traThietBi(const std::string& maPhieu, const Ngay& ngayTra, int mucHuHong,
                               std::string& thongBao) {
    PhieuMuon* phieu = timPhieuSua(maPhieu);
    if (phieu == nullptr) {
        thongBao = "Khong tim thay phieu " + maPhieu;
        return false;
    }
    if (phieu->daTra()) {
        thongBao = "Phieu " + phieu->getMaPhieu() + " da tra roi";
        return false;
    }
    if (!phieu->ghiNhanTra(ngayTra, mucHuHong)) {
        thongBao = "Ngay tra truoc ngay muon, hoac muc hu hong khong phai 0, 1, 2";
        return false;
    }
    ThietBi* tb = qlThietBi_.timTheoMa(phieu->getThietBi()->getMa());
    tb->danhDauDaTra(tb->canBaoTriSauKhiTra(mucHuHong));                     // da hinh
    timNguoiMuon(phieu->getNguoiMuon()->getMaSV())->giamSoDangMuon();
    return true;
}

PhieuMuon* QuanLyMuonTra::timPhieuSua(const std::string& maPhieu) {
    std::string ma = vietHoa(maPhieu);
    for (std::size_t i = 0; i < dsPhieu_.size(); i++) {
        if (dsPhieu_[i].getMaPhieu() == ma) {
            return &dsPhieu_[i];
        }
    }
    return nullptr;
}

const PhieuMuon* QuanLyMuonTra::timPhieu(const std::string& maPhieu) const {
    std::string ma = vietHoa(maPhieu);
    for (std::size_t i = 0; i < dsPhieu_.size(); i++) {
        if (dsPhieu_[i].getMaPhieu() == ma) {
            return &dsPhieu_[i];
        }
    }
    return nullptr;
}

int QuanLyMuonTra::soPhieu() const { return (int)dsPhieu_.size(); }

const PhieuMuon* QuanLyMuonTra::layPhieu(int i) const {
    if (i < 0 || i >= soPhieu()) {
        return nullptr;
    }
    return &dsPhieu_[i];
}
