#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cstdlib>

using namespace std;

/* ==================== KHAI BAO CAU TRUC VAT TU ==================== */
struct QLVatTu {
    string ma, ten, phanLoai;
    int soLuong = 0;
    double donGia = 0;
    double thanhTien = 0; // = soLuong * donGia
};

struct Node_VatTu {
    QLVatTu info;
    Node_VatTu *next;
    Node_VatTu *pre;
};

struct Queue_VatTu {
    Node_VatTu *front;
    Node_VatTu *rear;
    int size;
};

/* ==================== KHAI BAO CAU TRUC PHIEU NHAP VT ==================== */
struct PhieuNhapVT {
    string maPhieu, maVT, ngayNhap, nhaCungCap;
    int soLuong = 0;
    double donGia = 0;
    double thanhTien = 0; // = soLuong * donGia
};

struct Node_Phieu {
    PhieuNhapVT info;
    Node_Phieu *next;
    Node_Phieu *pre;
};

struct Queue_Phieu {
    Node_Phieu *front;
    Node_Phieu *rear;
    int size;
};

/* ==================== HAM HO TRO CHUNG ==================== */
void xoaBoDem() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void nhapChuoi(const string &thongBao, string &bien) {
    cout << thongBao;
    getline(cin, bien);
}

double nhapSoThuc(const string &thongBao) {
    double x;
    while (true) {
        cout << thongBao;
        if (cin >> x) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return x; }
        cout << "Du lieu khong hop le, vui long nhap lai!\n";
        xoaBoDem();
    }
}

int nhapSoNguyen(const string &thongBao) {
    int x;
    while (true) {
        cout << thongBao;
        if (cin >> x) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return x; }
        cout << "Du lieu khong hop le, vui long nhap lai!\n";
        xoaBoDem();
    }
}

/* =========================================================================
   PHAN I: DOI TUONG VAT TU (HANG DOI QUEUE_VATTU)
   ========================================================================= */

void khoiTaoQueueVT(Queue_VatTu &q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
}

Node_VatTu* taoNodeVT(QLVatTu x) {
    x.thanhTien = x.soLuong * x.donGia; // tinh thanh tien sau khi co soLuong, donGia
    Node_VatTu *p = new Node_VatTu;
    p->info = x;
    p->next = nullptr;
    p->pre = nullptr;
    return p;
}

Node_VatTu* timVTTheoMa(Queue_VatTu q, const string &ma) {
    for (Node_VatTu *p = q.front; p != nullptr; p = p->next)
        if (p->info.ma == ma) return p;
    return nullptr;
}

/* ---- 2.3 BO SUNG MOT PHAN TU ---- */
// Them vao CUOI (ENQUEUE)
void enqueueVT(Queue_VatTu &q, QLVatTu x) {
    Node_VatTu *p = taoNodeVT(x);
    if (q.rear == nullptr) {
        q.front = p;
        q.rear = p;
    } else {
        p->pre = q.rear;
        q.rear->next = p;
        q.rear = p;
    }
    q.size++;
}

// Them vao DAU
void themDauVT(Queue_VatTu &q, QLVatTu x) {
    Node_VatTu *p = taoNodeVT(x);
    if (q.front == nullptr) {
        q.front = p;
        q.rear = p;
    } else {
        p->next = q.front;
        q.front->pre = p;
        q.front = p;
    }
    q.size++;
}

// Them vao VI TRI vt (1 .. size+1)
bool themViTriVT(Queue_VatTu &q, QLVatTu x, int vt) {
    if (vt < 1 || vt > q.size + 1) return false;
    if (vt == 1) { themDauVT(q, x); return true; }
    if (vt == q.size + 1) { enqueueVT(q, x); return true; }
    Node_VatTu *cur = q.front;
    for (int i = 1; i < vt; i++) cur = cur->next; // cur la nut dang o vi tri vt
    Node_VatTu *p = taoNodeVT(x);
    p->next = cur;
    p->pre = cur->pre;
    cur->pre->next = p;
    cur->pre = p;
    q.size++;
    return true;
}

// Nhap 1 vat tu tu ban phim (ma khong duoc trung)
bool nhapVatTu(Queue_VatTu q, QLVatTu &x) {
    nhapChuoi("Ma vat tu: ", x.ma);
    if (timVTTheoMa(q, x.ma) != nullptr) {
        cout << ">> Ma vat tu da ton tai!\n";
        return false;
    }
    nhapChuoi("Ten vat tu: ", x.ten);
    x.soLuong = nhapSoNguyen("So luong: ");
    x.donGia = nhapSoThuc("Don gia: ");
    nhapChuoi("Phan loai: ", x.phanLoai);
    return true;
}

/* ---- 2.4 LOAI BO MOT PHAN TU ---- */
// Xoa o DAU (DEQUEUE)
bool dequeueVT(Queue_VatTu &q, QLVatTu &x) {
    if (q.front == nullptr) return false;
    Node_VatTu *p = q.front;
    x = p->info;
    q.front = p->next;
    if (q.front != nullptr) q.front->pre = nullptr;
    else q.rear = nullptr;
    delete p;
    q.size--;
    return true;
}

// Xoa o CUOI
bool xoaCuoiVT(Queue_VatTu &q, QLVatTu &x) {
    if (q.rear == nullptr) return false;
    Node_VatTu *p = q.rear;
    x = p->info;
    q.rear = p->pre;
    if (q.rear != nullptr) q.rear->next = nullptr;
    else q.front = nullptr;
    delete p;
    q.size--;
    return true;
}

// Xoa o VI TRI vt (1 .. size)
bool xoaViTriVT(Queue_VatTu &q, int vt, QLVatTu &x) {
    if (vt < 1 || vt > q.size) return false;
    if (vt == 1) return dequeueVT(q, x);
    if (vt == q.size) return xoaCuoiVT(q, x);
    Node_VatTu *cur = q.front;
    for (int i = 1; i < vt; i++) cur = cur->next;
    x = cur->info;
    cur->pre->next = cur->next;
    cur->next->pre = cur->pre;
    delete cur;
    q.size--;
    return true;
}

void xoaTatCaVT(Queue_VatTu &q) {
    QLVatTu tmp;
    while (dequeueVT(q, tmp)) {}
}

/* ---- 2.2 HIEN THI DANH SACH ---- */
void inThongTinVT(const QLVatTu &x) {
    cout << left << setw(8) << x.ma << setw(20) << x.ten << setw(10) << x.soLuong
         << setw(12) << fixed << setprecision(0) << x.donGia
         << setw(14) << x.thanhTien << setw(14) << x.phanLoai << "\n";
}

void inTieuDeVT() {
    cout << left << setw(8) << "MaVT" << setw(20) << "TenVT" << setw(10) << "SoLuong"
         << setw(12) << "DonGia" << setw(14) << "ThanhTien" << setw(14) << "PhanLoai" << "\n";
    cout << string(78, '-') << "\n";
}

void hienThiVT(Queue_VatTu q) {
    if (q.front == nullptr) {
        cout << ">> Hang doi vat tu dang trong!\n";
        return;
    }
    cout << "\n===== DANH SACH VAT TU =====\n";
    inTieuDeVT();
    for (Node_VatTu *p = q.front; p != nullptr; p = p->next) inThongTinVT(p->info);
    cout << "Tong so vat tu: " << q.size << "\n";
}

/* ---- 2.1 DOC / LUU FILE ---- (dinh dang: ma|ten|soLuong|donGia|phanLoai) */
void docFileVT(Queue_VatTu &q, const string &tenFile) {
    ifstream fin(tenFile.c_str());
    if (!fin.is_open()) { cout << ">> Khong tim thay file '" << tenFile << "'!\n"; return; }
    xoaTatCaVT(q); // xoa du lieu cu truoc khi doc
    string dong;
    int dem = 0;
    while (getline(fin, dong)) {
        if (dong.empty()) continue;
        stringstream ss(dong);
        string phan;
        QLVatTu x;
        getline(ss, x.ma, '|');
        getline(ss, x.ten, '|');
        getline(ss, phan, '|'); x.soLuong = atoi(phan.c_str());
        getline(ss, phan, '|'); x.donGia = atof(phan.c_str());
        getline(ss, x.phanLoai, '|');
        enqueueVT(q, x);
        dem++;
    }
    fin.close();
    cout << ">> Da doc " << dem << " vat tu tu file '" << tenFile << "'.\n";
}

void luuFileVT(Queue_VatTu q, const string &tenFile) {
    ofstream fout(tenFile.c_str());
    if (!fout.is_open()) { cout << ">> Khong the mo file de luu!\n"; return; }
    for (Node_VatTu *p = q.front; p != nullptr; p = p->next)
        fout << p->info.ma << "|" << p->info.ten << "|" << p->info.soLuong << "|"
             << fixed << setprecision(2) << p->info.donGia << "|" << p->info.phanLoai << "\n";
    fout.close();
    cout << ">> Da luu danh sach vat tu vao file '" << tenFile << "'.\n";
}

/* ---- 2.5 SAP XEP: CHON TRUC TIEP (tang dan theo thanh tien) ---- */
void sapXepVT(Queue_VatTu &q) {
    for (Node_VatTu *i = q.front; i != nullptr && i->next != nullptr; i = i->next) {
        Node_VatTu *minNode = i;
        for (Node_VatTu *j = i->next; j != nullptr; j = j->next)
            if (j->info.thanhTien < minNode->info.thanhTien) minNode = j;
        if (minNode != i) {
            QLVatTu tmp = i->info;
            i->info = minNode->info;
            minNode->info = tmp;
        }
    }
    cout << ">> Da sap xep vat tu tang dan theo thanh tien.\n";
}

/* ---- 2.6 TIM KIEM TUYEN TINH ---- */
void chucNangTimVTTheoMa(Queue_VatTu q) {
    string ma;
    nhapChuoi("Nhap ma vat tu can tim: ", ma);
    Node_VatTu *kq = timVTTheoMa(q, ma);
    if (kq == nullptr) cout << ">> Khong tim thay vat tu co ma: " << ma << "\n";
    else { cout << "\n===== VAT TU TIM THAY =====\n"; inTieuDeVT(); inThongTinVT(kq->info); }
}

void chucNangTimVTTheoTen(Queue_VatTu q) {
    string ten;
    nhapChuoi("Nhap ten vat tu can tim: ", ten);
    bool co = false;
    for (Node_VatTu *p = q.front; p != nullptr; p = p->next) {
        if (p->info.ten == ten) {
            if (!co) { cout << "\n===== VAT TU TIM THAY =====\n"; inTieuDeVT(); }
            inThongTinVT(p->info);
            co = true;
        }
    }
    if (!co) cout << ">> Khong tim thay vat tu co ten: " << ten << "\n";
}

/* ---- 2.8 THONG KE ---- */
void thongKeVT(Queue_VatTu q) {
    if (q.front == nullptr) { cout << ">> Hang doi vat tu dang trong!\n"; return; }
    int tongSL = 0;
    double tongTien = 0;
    Node_VatTu *minNode = q.front, *maxNode = q.front;
    for (Node_VatTu *p = q.front; p != nullptr; p = p->next) {
        tongSL += p->info.soLuong;
        tongTien += p->info.thanhTien;
        if (p->info.thanhTien < minNode->info.thanhTien) minNode = p;
        if (p->info.thanhTien > maxNode->info.thanhTien) maxNode = p;
    }
    cout << "\n===== THONG KE VAT TU =====\n";
    cout << "So loai vat tu        : " << q.size << "\n";
    cout << "Tong so luong ton     : " << tongSL << "\n";
    cout << "Tong gia tri ton kho  : " << fixed << setprecision(0) << tongTien << " VND\n";
    cout << "Vat tu co thanh tien NHO NHAT:\n"; inTieuDeVT(); inThongTinVT(minNode->info);
    cout << "Vat tu co thanh tien LON NHAT:\n"; inTieuDeVT(); inThongTinVT(maxNode->info);

    cout << "\nThong ke theo phan loai:\n";
    cout << left << setw(16) << "PhanLoai" << setw(10) << "SoLoai" << setw(14) << "TongSL" << "TongGiaTri\n";
    for (Node_VatTu *p = q.front; p != nullptr; p = p->next) {
        bool daDem = false; // phan loai nay da duoc thong ke truoc do chua
        for (Node_VatTu *t = q.front; t != p; t = t->next)
            if (t->info.phanLoai == p->info.phanLoai) { daDem = true; break; }
        if (daDem) continue;
        int soLoai = 0, sl = 0;
        double tien = 0;
        for (Node_VatTu *t = p; t != nullptr; t = t->next)
            if (t->info.phanLoai == p->info.phanLoai) { soLoai++; sl += t->info.soLuong; tien += t->info.thanhTien; }
        cout << left << setw(16) << p->info.phanLoai << setw(10) << soLoai << setw(14) << sl
             << fixed << setprecision(0) << tien << "\n";
    }
}

/* =========================================================================
   PHAN II: DOI TUONG PHIEU NHAP VT (HANG DOI QUEUE_PHIEU)
   ========================================================================= */

void khoiTaoQueuePhieu(Queue_Phieu &q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
}

Node_Phieu* taoNodePhieu(PhieuNhapVT x) {
    x.thanhTien = x.soLuong * x.donGia;
    Node_Phieu *p = new Node_Phieu;
    p->info = x;
    p->next = nullptr;
    p->pre = nullptr;
    return p;
}

Node_Phieu* timPhieuTheoMa(Queue_Phieu q, const string &ma) {
    for (Node_Phieu *p = q.front; p != nullptr; p = p->next)
        if (p->info.maPhieu == ma) return p;
    return nullptr;
}

/* ---- 2.3 BO SUNG MOT PHAN TU ---- */
void enqueuePhieu(Queue_Phieu &q, PhieuNhapVT x) {
    Node_Phieu *p = taoNodePhieu(x);
    if (q.rear == nullptr) {
        q.front = p;
        q.rear = p;
    } else {
        p->pre = q.rear;
        q.rear->next = p;
        q.rear = p;
    }
    q.size++;
}

void themDauPhieu(Queue_Phieu &q, PhieuNhapVT x) {
    Node_Phieu *p = taoNodePhieu(x);
    if (q.front == nullptr) {
        q.front = p;
        q.rear = p;
    } else {
        p->next = q.front;
        q.front->pre = p;
        q.front = p;
    }
    q.size++;
}

bool themViTriPhieu(Queue_Phieu &q, PhieuNhapVT x, int vt) {
    if (vt < 1 || vt > q.size + 1) return false;
    if (vt == 1) { themDauPhieu(q, x); return true; }
    if (vt == q.size + 1) { enqueuePhieu(q, x); return true; }
    Node_Phieu *cur = q.front;
    for (int i = 1; i < vt; i++) cur = cur->next;
    Node_Phieu *p = taoNodePhieu(x);
    p->next = cur;
    p->pre = cur->pre;
    cur->pre->next = p;
    cur->pre = p;
    q.size++;
    return true;
}

// Nhap 1 phieu nhap: ma phieu khong trung, ma VT phai co trong kho vat tu
bool nhapPhieu(Queue_Phieu qp, Queue_VatTu qvt, PhieuNhapVT &x) {
    nhapChuoi("Ma phieu nhap: ", x.maPhieu);
    if (timPhieuTheoMa(qp, x.maPhieu) != nullptr) {
        cout << ">> Ma phieu da ton tai!\n";
        return false;
    }
    nhapChuoi("Ma vat tu nhap: ", x.maVT);
    if (timVTTheoMa(qvt, x.maVT) == nullptr) {
        cout << ">> Khong tim thay vat tu co ma: " << x.maVT << ". Huy nhap phieu!\n";
        return false;
    }
    nhapChuoi("Ngay nhap (dd/mm/yyyy): ", x.ngayNhap);
    x.soLuong = nhapSoNguyen("So luong nhap: ");
    x.donGia = nhapSoThuc("Don gia nhap: ");
    nhapChuoi("Nha cung cap: ", x.nhaCungCap);
    return true;
}

/* ---- 2.4 LOAI BO MOT PHAN TU ---- */
bool dequeuePhieu(Queue_Phieu &q, PhieuNhapVT &x) {
    if (q.front == nullptr) return false;
    Node_Phieu *p = q.front;
    x = p->info;
    q.front = p->next;
    if (q.front != nullptr) q.front->pre = nullptr;
    else q.rear = nullptr;
    delete p;
    q.size--;
    return true;
}

bool xoaCuoiPhieu(Queue_Phieu &q, PhieuNhapVT &x) {
    if (q.rear == nullptr) return false;
    Node_Phieu *p = q.rear;
    x = p->info;
    q.rear = p->pre;
    if (q.rear != nullptr) q.rear->next = nullptr;
    else q.front = nullptr;
    delete p;
    q.size--;
    return true;
}

bool xoaViTriPhieu(Queue_Phieu &q, int vt, PhieuNhapVT &x) {
    if (vt < 1 || vt > q.size) return false;
    if (vt == 1) return dequeuePhieu(q, x);
    if (vt == q.size) return xoaCuoiPhieu(q, x);
    Node_Phieu *cur = q.front;
    for (int i = 1; i < vt; i++) cur = cur->next;
    x = cur->info;
    cur->pre->next = cur->next;
    cur->next->pre = cur->pre;
    delete cur;
    q.size--;
    return true;
}

void xoaTatCaPhieu(Queue_Phieu &q) {
    PhieuNhapVT tmp;
    while (dequeuePhieu(q, tmp)) {}
}

/* ---- 2.2 HIEN THI DANH SACH ---- */
void inTieuDePhieu() {
    cout << left << setw(10) << "MaPhieu" << setw(8) << "MaVT" << setw(13) << "NgayNhap"
         << setw(10) << "SoLuong" << setw(12) << "DonGia" << setw(14) << "ThanhTien"
         << setw(16) << "NhaCungCap" << "\n";
    cout << string(83, '-') << "\n";
}

void inThongTinPhieu(const PhieuNhapVT &x) {
    cout << left << setw(10) << x.maPhieu << setw(8) << x.maVT << setw(13) << x.ngayNhap
         << setw(10) << x.soLuong << setw(12) << fixed << setprecision(0) << x.donGia
         << setw(14) << x.thanhTien << setw(16) << x.nhaCungCap << "\n";
}

void hienThiPhieu(Queue_Phieu q) {
    if (q.front == nullptr) {
        cout << ">> Hang doi phieu nhap dang trong!\n";
        return;
    }
    cout << "\n===== DANH SACH PHIEU NHAP VAT TU =====\n";
    inTieuDePhieu();
    for (Node_Phieu *p = q.front; p != nullptr; p = p->next) inThongTinPhieu(p->info);
    cout << "Tong so phieu: " << q.size << "\n";
}

/* ---- 2.1 DOC / LUU FILE ---- (dinh dang: maPhieu|maVT|ngayNhap|soLuong|donGia|nhaCungCap) */
void docFilePhieu(Queue_Phieu &q, const string &tenFile) {
    ifstream fin(tenFile.c_str());
    if (!fin.is_open()) { cout << ">> Khong tim thay file '" << tenFile << "'!\n"; return; }
    xoaTatCaPhieu(q);
    string dong;
    int dem = 0;
    while (getline(fin, dong)) {
        if (dong.empty()) continue;
        stringstream ss(dong);
        string phan;
        PhieuNhapVT x;
        getline(ss, x.maPhieu, '|');
        getline(ss, x.maVT, '|');
        getline(ss, x.ngayNhap, '|');
        getline(ss, phan, '|'); x.soLuong = atoi(phan.c_str());
        getline(ss, phan, '|'); x.donGia = atof(phan.c_str());
        getline(ss, x.nhaCungCap, '|');
        enqueuePhieu(q, x);
        dem++;
    }
    fin.close();
    cout << ">> Da doc " << dem << " phieu nhap tu file '" << tenFile << "'.\n";
}

void luuFilePhieu(Queue_Phieu q, const string &tenFile) {
    ofstream fout(tenFile.c_str());
    if (!fout.is_open()) { cout << ">> Khong the mo file de luu!\n"; return; }
    for (Node_Phieu *p = q.front; p != nullptr; p = p->next)
        fout << p->info.maPhieu << "|" << p->info.maVT << "|" << p->info.ngayNhap << "|"
             << p->info.soLuong << "|" << fixed << setprecision(2) << p->info.donGia << "|"
             << p->info.nhaCungCap << "\n";
    fout.close();
    cout << ">> Da luu danh sach phieu nhap vao file '" << tenFile << "'.\n";
}

/* ---- 2.5 SAP XEP: NOI BOT (tang dan theo thanh tien) ---- */
void sapXepPhieu(Queue_Phieu &q) {
    bool doi;
    do {
        doi = false;
        for (Node_Phieu *p = q.front; p != nullptr && p->next != nullptr; p = p->next) {
            if (p->info.thanhTien > p->next->info.thanhTien) {
                PhieuNhapVT tmp = p->info;
                p->info = p->next->info;
                p->next->info = tmp;
                doi = true;
            }
        }
    } while (doi);
    cout << ">> Da sap xep phieu nhap tang dan theo thanh tien.\n";
}

/* ---- 2.6 TIM KIEM TUYEN TINH ---- */
void chucNangTimPhieuTheoMa(Queue_Phieu q) {
    string ma;
    nhapChuoi("Nhap ma phieu can tim: ", ma);
    Node_Phieu *kq = timPhieuTheoMa(q, ma);
    if (kq == nullptr) cout << ">> Khong tim thay phieu co ma: " << ma << "\n";
    else { cout << "\n===== PHIEU TIM THAY =====\n"; inTieuDePhieu(); inThongTinPhieu(kq->info); }
}

void chucNangTimPhieuTheoMaVT(Queue_Phieu q) {
    string ma;
    nhapChuoi("Nhap ma vat tu can tim: ", ma);
    bool co = false;
    for (Node_Phieu *p = q.front; p != nullptr; p = p->next) {
        if (p->info.maVT == ma) {
            if (!co) { cout << "\n===== CAC PHIEU NHAP CUA VAT TU " << ma << " =====\n"; inTieuDePhieu(); }
            inThongTinPhieu(p->info);
            co = true;
        }
    }
    if (!co) cout << ">> Khong co phieu nhap nao cua vat tu: " << ma << "\n";
}

/* ---- 2.8 THONG KE ---- */
void thongKePhieu(Queue_Phieu q) {
    if (q.front == nullptr) { cout << ">> Hang doi phieu nhap dang trong!\n"; return; }
    int tongSL = 0;
    double tongTien = 0;
    Node_Phieu *minNode = q.front, *maxNode = q.front;
    for (Node_Phieu *p = q.front; p != nullptr; p = p->next) {
        tongSL += p->info.soLuong;
        tongTien += p->info.thanhTien;
        if (p->info.thanhTien < minNode->info.thanhTien) minNode = p;
        if (p->info.thanhTien > maxNode->info.thanhTien) maxNode = p;
    }
    cout << "\n===== THONG KE PHIEU NHAP =====\n";
    cout << "So phieu nhap       : " << q.size << "\n";
    cout << "Tong so luong nhap  : " << tongSL << "\n";
    cout << "Tong gia tri nhap   : " << fixed << setprecision(0) << tongTien << " VND\n";
    cout << "Phieu co gia tri NHO NHAT:\n"; inTieuDePhieu(); inThongTinPhieu(minNode->info);
    cout << "Phieu co gia tri LON NHAT:\n"; inTieuDePhieu(); inThongTinPhieu(maxNode->info);

    cout << "\nThong ke theo ma vat tu:\n";
    cout << left << setw(10) << "MaVT" << setw(10) << "SoPhieu" << setw(14) << "TongSL" << "TongGiaTri\n";
    for (Node_Phieu *p = q.front; p != nullptr; p = p->next) {
        bool daDem = false;
        for (Node_Phieu *t = q.front; t != p; t = t->next)
            if (t->info.maVT == p->info.maVT) { daDem = true; break; }
        if (daDem) continue;
        int soPhieu = 0, sl = 0;
        double tien = 0;
        for (Node_Phieu *t = p; t != nullptr; t = t->next)
            if (t->info.maVT == p->info.maVT) { soPhieu++; sl += t->info.soLuong; tien += t->info.thanhTien; }
        cout << left << setw(10) << p->info.maVT << setw(10) << soPhieu << setw(14) << sl
             << fixed << setprecision(0) << tien << "\n";
    }
}

/* =========================================================================
   CHUONG TRINH CHINH - MENU
   ========================================================================= */

void inMenuVT() {
    cout << "\n========== QUAN LY VAT TU ==========\n";
    cout << "1.  Doc danh sach vat tu tu file\n";
    cout << "2.  Hien thi danh sach vat tu\n";
    cout << "3.  Them vat tu vao CUOI (ENQUEUE)\n";
    cout << "4.  Them vat tu vao DAU\n";
    cout << "5.  Them vat tu vao VI TRI\n";
    cout << "6.  Xoa vat tu o DAU (DEQUEUE)\n";
    cout << "7.  Xoa vat tu o CUOI\n";
    cout << "8.  Xoa vat tu o VI TRI\n";
    cout << "9.  Sap xep (chon truc tiep, theo thanh tien)\n";
    cout << "10. Tim vat tu theo ma\n";
    cout << "11. Tim vat tu theo ten\n";
    cout << "12. Thong ke vat tu\n";
    cout << "13. Luu danh sach vat tu vao file\n";
    cout << "0.  Quay lai menu chinh\n";
    cout << "====================================\n";
}

void inMenuPhieu() {
    cout << "\n========== QUAN LY PHIEU NHAP VT ==========\n";
    cout << "1.  Doc danh sach phieu nhap tu file\n";
    cout << "2.  Hien thi danh sach phieu nhap\n";
    cout << "3.  Them phieu vao CUOI (ENQUEUE)\n";
    cout << "4.  Them phieu vao DAU\n";
    cout << "5.  Them phieu vao VI TRI\n";
    cout << "6.  Xoa phieu o DAU (DEQUEUE)\n";
    cout << "7.  Xoa phieu o CUOI\n";
    cout << "8.  Xoa phieu o VI TRI\n";
    cout << "9.  Sap xep (noi bot, theo thanh tien)\n";
    cout << "10. Tim phieu theo ma phieu\n";
    cout << "11. Tim phieu theo ma vat tu\n";
    cout << "12. Thong ke phieu nhap\n";
    cout << "13. Luu danh sach phieu nhap vao file\n";
    cout << "0.  Quay lai menu chinh\n";
    cout << "===========================================\n";
}

void menuQuanLyVT(Queue_VatTu &qv) {
    int chon, vt;
    QLVatTu x;
    do {
        inMenuVT();
        chon = nhapSoNguyen("Chon chuc nang: ");
        switch (chon) {
            case 1: docFileVT(qv, "danhsachvattu.txt"); break;
            case 2: hienThiVT(qv); break;
            case 3: if (nhapVatTu(qv, x)) { enqueueVT(qv, x); cout << ">> Da them vao cuoi.\n"; } break;
            case 4: if (nhapVatTu(qv, x)) { themDauVT(qv, x); cout << ">> Da them vao dau.\n"; } break;
            case 5:
                vt = nhapSoNguyen("Nhap vi tri (1.." + to_string(qv.size + 1) + "): ");
                if (vt < 1 || vt > qv.size + 1) { cout << ">> Vi tri khong hop le!\n"; break; }
                if (nhapVatTu(qv, x)) { themViTriVT(qv, x, vt); cout << ">> Da them vao vi tri " << vt << ".\n"; }
                break;
            case 6:
                if (dequeueVT(qv, x)) cout << ">> Da xoa vat tu o dau: " << x.ma << "\n";
                else cout << ">> Hang doi dang trong!\n";
                break;
            case 7:
                if (xoaCuoiVT(qv, x)) cout << ">> Da xoa vat tu o cuoi: " << x.ma << "\n";
                else cout << ">> Hang doi dang trong!\n";
                break;
            case 8:
                vt = nhapSoNguyen("Nhap vi tri (1.." + to_string(qv.size) + "): ");
                if (xoaViTriVT(qv, vt, x)) cout << ">> Da xoa vat tu: " << x.ma << "\n";
                else cout << ">> Vi tri khong hop le!\n";
                break;
            case 9: sapXepVT(qv); break;
            case 10: chucNangTimVTTheoMa(qv); break;
            case 11: chucNangTimVTTheoTen(qv); break;
            case 12: thongKeVT(qv); break;
            case 13: luuFileVT(qv, "danhsachvattu.txt"); break;
            case 0: cout << ">> Quay lai menu chinh...\n"; break;
            default: cout << ">> Lua chon khong hop le!\n";
        }
    } while (chon != 0);
}

void menuQuanLyPhieu(Queue_Phieu &qp, Queue_VatTu &qv) {
    int chon, vt;
    PhieuNhapVT x;
    do {
        inMenuPhieu();
        chon = nhapSoNguyen("Chon chuc nang: ");
        switch (chon) {
            case 1: docFilePhieu(qp, "danhsachphieunhap.txt"); break;
            case 2: hienThiPhieu(qp); break;
            case 3: if (nhapPhieu(qp, qv, x)) { enqueuePhieu(qp, x); cout << ">> Da them vao cuoi.\n"; } break;
            case 4: if (nhapPhieu(qp, qv, x)) { themDauPhieu(qp, x); cout << ">> Da them vao dau.\n"; } break;
            case 5:
                vt = nhapSoNguyen("Nhap vi tri (1.." + to_string(qp.size + 1) + "): ");
                if (vt < 1 || vt > qp.size + 1) { cout << ">> Vi tri khong hop le!\n"; break; }
                if (nhapPhieu(qp, qv, x)) { themViTriPhieu(qp, x, vt); cout << ">> Da them vao vi tri " << vt << ".\n"; }
                break;
            case 6:
                if (dequeuePhieu(qp, x)) cout << ">> Da xoa phieu o dau: " << x.maPhieu << "\n";
                else cout << ">> Hang doi dang trong!\n";
                break;
            case 7:
                if (xoaCuoiPhieu(qp, x)) cout << ">> Da xoa phieu o cuoi: " << x.maPhieu << "\n";
                else cout << ">> Hang doi dang trong!\n";
                break;
            case 8:
                vt = nhapSoNguyen("Nhap vi tri (1.." + to_string(qp.size) + "): ");
                if (xoaViTriPhieu(qp, vt, x)) cout << ">> Da xoa phieu: " << x.maPhieu << "\n";
                else cout << ">> Vi tri khong hop le!\n";
                break;
            case 9: sapXepPhieu(qp); break;
            case 10: chucNangTimPhieuTheoMa(qp); break;
            case 11: chucNangTimPhieuTheoMaVT(qp); break;
            case 12: thongKePhieu(qp); break;
            case 13: luuFilePhieu(qp, "danhsachphieunhap.txt"); break;
            case 0: cout << ">> Quay lai menu chinh...\n"; break;
            default: cout << ">> Lua chon khong hop le!\n";
        }
    } while (chon != 0);
}

int main() {
    Queue_VatTu qv;
    Queue_Phieu qp;
    khoiTaoQueueVT(qv);
    khoiTaoQueuePhieu(qp);

    int chon;
    do {
        cout << "\n----------------------------------------------\n";
        cout << "|    CHUONG TRINH QUAN LY VAT TU - PHIEU NHAP |";
        cout << "\n----------------------------------------------\n";
        cout << "1. Quan ly Vat tu\n";
        cout << "2. Quan ly Phieu nhap VT\n";
        cout << "0. Thoat chuong trinh\n";
        chon = nhapSoNguyen("Chon: ");
        switch (chon) {
            case 1: menuQuanLyVT(qv); break;
            case 2: menuQuanLyPhieu(qp, qv); break;
            case 0: cout << ">> Cam on ban da su dung chuong trinh!\n"; break;
            default: cout << ">> Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    // Giai phong bo nho truoc khi thoat chuong trinh
    xoaTatCaVT(qv);
    xoaTatCaPhieu(qp);
    return 0;
}
