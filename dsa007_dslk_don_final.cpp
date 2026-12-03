#include <bits/stdc++.h>
using namespace std;

// ==================== HAM HO TRO NHAP XUAT AN TOAN ====================
void xoaBOM(string &s)
{
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF)
    {
        s.erase(0, 3);
    }
}

void catKhoangTrang(string &s)
{
    size_t dau = s.find_first_not_of(" \t\r\n");
    if (dau == string::npos)
    {
        s.clear();
        return;
    }
    size_t cuoi = s.find_last_not_of(" \t\r\n");
    s = s.substr(dau, cuoi - dau + 1);
}

bool docDong(string &s)
{
    if (!getline(cin, s))
    {
        return false;
    }
    if (!s.empty() && s.back() == '\r')
    {
        s.pop_back();
    }
    return true;
}

bool nhapChuoiKhongRong(const string &thongBao, string &s)
{
    while (true)
    {
        cout << thongBao;
        if (!docDong(s))
        {
            return false;
        }
        // Xoa khoang trang dau va cuoi
        size_t dau = s.find_first_not_of(" \t");
        if (dau == string::npos)
        {
            cout << "Khong duoc de trong, vui long nhap lai!\n";
            continue;
        }
        size_t cuoi = s.find_last_not_of(" \t");
        s = s.substr(dau, cuoi - dau + 1);
        if (s.find('|') != string::npos)
        {
            cout << "Khong duoc chua ky tu '|', vui long nhap lai!\n";
            continue;
        }
        return true;
    }
}

bool nhapMaKho(string &maKho)
{
    while (true)
    {
        cout << "Ma kho (K1/K2/K3): ";
        if (!docDong(maKho))
        {
            return false;
        }
        size_t dau = maKho.find_first_not_of(" \t");
        if (dau != string::npos)
        {
            size_t cuoi = maKho.find_last_not_of(" \t");
            maKho = maKho.substr(dau, cuoi - dau + 1);
        }
        else
        {
            maKho.clear();
        }
        for (char &c : maKho)
        {
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        }
        if (maKho == "K1" || maKho == "K2" || maKho == "K3")
        {
            return true;
        }
        cout << "Ma kho khong hop le (chi nhap K1, K2 hoac K3)!\n";
    }
}

bool nhapSoNguyen(const string &thongBao, int &x)
{
    string s;
    while (true)
    {
        cout << thongBao;
        if (!docDong(s))
        {
            return false;
        }
        catKhoangTrang(s);
        if (!s.empty())
        {
            try
            {
                size_t idx = 0;
                int val = stoi(s, &idx, 10);
                if (idx == s.size())
                {
                    x = val;
                    return true;
                }
            }
            catch (...)
            {
            }
        }
        cout << "Du lieu khong hop le, vui long nhap so nguyen!\n";
    }
}

bool nhapSoNguyenDuong(const string &thongBao, int &x)
{
    while (true)
    {
        if (!nhapSoNguyen(thongBao, x))
        {
            return false;
        }
        if (x > 0)
        {
            return true;
        }
        cout << "So luong phai lon hon 0, vui long nhap lai!\n";
    }
}

bool nhapSoNguyenKhongAm(const string &thongBao, int &x)
{
    while (true)
    {
        if (!nhapSoNguyen(thongBao, x))
        {
            return false;
        }
        if (x >= 0)
        {
            return true;
        }
        cout << "Gia tri khong duoc am, vui long nhap lai!\n";
    }
}

bool nhapSoThucKhongAm(const string &thongBao, double &x)
{
    string s;
    while (true)
    {
        cout << thongBao;
        if (!docDong(s))
        {
            return false;
        }
        catKhoangTrang(s);
        if (!s.empty())
        {
            try
            {
                size_t idx = 0;
                double val = stod(s, &idx);
                if (idx == s.size() && isfinite(val) && val >= 0)
                {
                    if (val == 0)
                        val = 0.0;
                    x = val;
                    return true;
                }
            }
            catch (...)
            {
            }
        }
        cout << "Gia tri khong hop le (phai la so huu han >= 0), vui long nhap lai!\n";
    }
}

// ==================== DOI TUONG 1: VAT TU ====================
struct QLVatTu
{ // Cau truc vat tu
    string ma;
    string ten;
    int soLuong = 0;
    double donGia = 0;
    double thanhTien = 0;
    string phanLoai;
};

struct Node // Cau truc nut vat tu
{
    QLVatTu data;
    Node *next;
};

struct List
{
    Node *head;
    Node *tail;
};

// Khoi tao danh sach vat tu
void khoiTao(List &l)
{
    l.head = NULL;
    l.tail = NULL;
}

// Tao nut vat tu
Node *taoNode(QLVatTu vt)
{
    Node *p = new Node;
    p->data = vt;
    p->next = NULL;
    return p;
}

// Them cuoi danh sach vat tu
void themCuoi(List &l, QLVatTu vt)
{
    Node *p = taoNode(vt);
    if (l.head == NULL)
    {
        l.head = p;
        l.tail = p;
    }
    else
    {
        l.tail->next = p;
        l.tail = p;
    }
}

int demNut(List l)
{
    int dem = 0;
    Node *p = l.head;
    while (p != NULL)
    {
        dem++;
        p = p->next;
    }
    return dem;
}

void GPBoNho(List &L)
{
    while (L.head != NULL)
    {
        Node *tam = L.head;
        L.head = L.head->next;
        delete tam;
    }
    L.tail = NULL;
}

bool nhapVT(QLVatTu &vt)
{
    if (!nhapChuoiKhongRong("Ma VT: ", vt.ma))
        return false;
    if (!nhapChuoiKhongRong("Ten VT: ", vt.ten))
        return false;
    while (true)
    {
        if (!nhapSoNguyenKhongAm("So luong nhap: ", vt.soLuong))
            return false;
        if (!nhapSoThucKhongAm("Don gia nhap: ", vt.donGia))
            return false;
        vt.thanhTien = static_cast<double>(vt.soLuong) * vt.donGia;
        if (isfinite(vt.thanhTien))
        {
            if (vt.thanhTien == 0)
                vt.thanhTien = 0.0;
            break;
        }
        cout << "Thanh tien vuot qua gioi han bieu dien so, vui long nhap lai!\n";
    }
    if (!nhapMaKho(vt.phanLoai))
        return false;
    return true;
}

QLVatTu nhapVT()
{
    QLVatTu vt;
    nhapVT(vt);
    return vt;
}

void nhapDS(List &l)
{
    int n;
    if (!nhapSoNguyenKhongAm("Nhap so vat tu: ", n))
        return;
    for (int i = 0; i < n; i++)
    {
        cout << "\n--- Vat tu " << i + 1 << " ---\n";
        QLVatTu vt;
        if (!nhapVT(vt))
            return;
        themCuoi(l, vt);
    }
}

// 2.1 Doc va luu danh sach vat tu tu file txt (ma|ten|soLuong|donGia|thanhTien|phanLoai)
void DocFile(List &L, string tenFile)
{
    ifstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file!\n";
        return;
    }
    GPBoNho(L);

    string line;
    bool dongDau = true;
    while (getline(f, line))
    {
        if (dongDau)
        {
            xoaBOM(line);
            dongDau = false;
        }
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.find_first_not_of(" \t") == string::npos)
        {
            continue;
        }

        istringstream ss(line);
        QLVatTu vt;
        string sSoLuong, sDonGia, sThanhTien;
        if (!getline(ss, vt.ma, '|'))
            continue;
        if (!getline(ss, vt.ten, '|'))
            continue;
        if (!getline(ss, sSoLuong, '|'))
            continue;
        if (!getline(ss, sDonGia, '|'))
            continue;
        if (!getline(ss, sThanhTien, '|'))
            continue;
        if (!getline(ss, vt.phanLoai))
            continue;
        catKhoangTrang(vt.ma);
        catKhoangTrang(vt.ten);
        catKhoangTrang(sSoLuong);
        catKhoangTrang(sDonGia);
        catKhoangTrang(sThanhTien);
        catKhoangTrang(vt.phanLoai);
        for (char &c : vt.phanLoai)
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        if (vt.ma.empty() || vt.ten.empty() ||
            (vt.phanLoai != "K1" && vt.phanLoai != "K2" && vt.phanLoai != "K3"))
        {
            continue;
        }

        try
        {
            size_t idx1 = 0, idx2 = 0, idx3 = 0;
            vt.soLuong = stoi(sSoLuong, &idx1, 10);
            vt.donGia = stod(sDonGia, &idx2);
            vt.thanhTien = stod(sThanhTien, &idx3);
            if (idx1 != sSoLuong.size() || idx2 != sDonGia.size() || idx3 != sThanhTien.size())
                continue;
            if (vt.soLuong < 0 || !isfinite(vt.donGia) || vt.donGia < 0 || !isfinite(vt.thanhTien) || vt.thanhTien < 0)
                continue;
            if (vt.donGia == 0)
                vt.donGia = 0.0;
            if (vt.thanhTien == 0)
                vt.thanhTien = 0.0;
        }
        catch (...)
        {
            continue;
        }
        themCuoi(L, vt);
    }
    f.close();
    cout << "Doc file vat tu thanh cong!\n";
}

void LuuFile(List L, string tenFile)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    ofstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file de ghi!\n";
        return;
    }

    f << fixed << setprecision(2);
    Node *p = L.head;
    while (p != NULL)
    {
        f << p->data.ma << "|"
          << p->data.ten << "|"
          << p->data.soLuong << "|"
          << p->data.donGia << "|"
          << p->data.thanhTien << "|"
          << p->data.phanLoai << "\n";
        p = p->next;
    }
    f.close();
    cout << "Luu file vat tu thanh cong!\n";
}

// 2.2 Hien thi danh sach vat tu (day du & theo yeu cau)
void InTieuDe()
{
    cout << left << setw(10) << "Ma VT" << setw(25) << "Ten VT" << setw(8) << "SL" << setw(14) << "Don gia" << setw(16) << "Thanh tien" << setw(6) << "PL" << endl;
}

void In1VatTu(QLVatTu vt)
{
    cout << fixed << setprecision(2);
    cout << left << setw(10) << vt.ma << setw(25) << vt.ten << setw(8) << vt.soLuong << setw(14) << vt.donGia << setw(16) << vt.thanhTien << setw(6) << vt.phanLoai << endl;
}

void duyetIn(List l)
{
    if (l.head == NULL)
    {
        cout << "Danh sach trong\n";
        return;
    }
    InTieuDe();
    Node *p = l.head;
    while (p != NULL)
    {
        In1VatTu(p->data);
        p = p->next;
    }
}

void HienThiDayDu(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    InTieuDe();
    Node *p = L.head;
    while (p != NULL)
    {
        In1VatTu(p->data);
        p = p->next;
    }
}

void HienThiTheoKho(List L, string maKho)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = L.head;
    int dem = 0;
    while (p != NULL)
    {
        if (p->data.phanLoai == maKho)
        {
            if (dem == 0)
            {
                cout << "Danh sach vat tu trong kho " << maKho << ":\n";
                InTieuDe();
            }
            In1VatTu(p->data);
            dem++;
        }
        p = p->next;
    }
    if (dem == 0)
    {
        cout << "Khong co vat tu nao trong kho " << maKho << endl;
    }
}

// 2.3 Bo sung phan tu (dau, sau, co thu tu, theo vi tri)
void ThemDau(List &l, QLVatTu vt)
{
    Node *p = taoNode(vt);
    if (l.head != NULL)
    {
        p->next = l.head;
        l.head = p;
    }
    else
    {
        l.head = l.tail = p;
    }
}

void ThemSau(List &l, Node *q, QLVatTu vt)
{
    if (q == NULL)
        return;

    Node *p = taoNode(vt);
    p->next = q->next;
    q->next = p;
    if (q == l.tail)
    {
        l.tail = p;
    }
}

void ThemCoThuTu(List &l, QLVatTu vt)
{
    if (l.head == NULL || vt.thanhTien <= l.head->data.thanhTien)
    {
        ThemDau(l, vt);
        return;
    }
    Node *q = l.head;
    while (q->next != NULL && q->next->data.thanhTien < vt.thanhTien)
    {
        q = q->next;
    }
    ThemSau(l, q, vt);
}

void ThemViTri(List &l, QLVatTu vt, int k)
{
    int n = demNut(l);
    if (k < 0 || k > n)
    {
        cout << "Vi tri khong hop le\n";
        return;
    }
    if (k == 0)
    {
        ThemDau(l, vt);
    }
    else if (k == n)
    {
        themCuoi(l, vt);
    }
    else
    {
        Node *q = l.head;
        for (int i = 0; i < k - 1; i++)
            q = q->next;
        ThemSau(l, q, vt);
    }
    cout << "Da chen vat tu vao vi tri " << k << "!\n";
}

// 2.4 Loai bo phan tu (dau, cuoi, theo vi tri)
void XoaDau(List &l)
{
    if (l.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = l.head;
    l.head = p->next;
    if (l.head == NULL)
        l.tail = NULL;
    delete p;
    cout << "Da xoa vat tu o dau danh sach!\n";
}

void XoaCuoi(List &l)
{
    if (l.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    if (l.head == l.tail)
    {
        delete l.head;
        l.head = l.tail = NULL;
        cout << "Da xoa vat tu o cuoi danh sach!\n";
        return;
    }
    Node *q = l.head;
    while (q->next != l.tail)
        q = q->next;
    delete l.tail;
    q->next = NULL;
    l.tail = q;
    cout << "Da xoa vat tu o cuoi danh sach!\n";
}

void XoaViTri(List &l, int k)
{
    if (l.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    int n = demNut(l);
    if (k < 0 || k >= n)
    {
        cout << "Vi tri khong hop le\n";
        return;
    }
    if (k == 0)
    {
        XoaDau(l);
        return;
    }
    if (k == n - 1)
    {
        XoaCuoi(l);
        return;
    }
    Node *q = l.head;
    for (int i = 0; i < k - 1; i++)
        q = q->next;
    Node *p = q->next;
    q->next = p->next;
    delete p;
    cout << "Da xoa vat tu tai vi tri " << k << "!\n";
}

// 2.5 Sap xep chon truc tiep (tang dan theo thanh tien)
void SelectionSort(List &L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    for (Node *p = L.head; p != NULL && p->next != NULL; p = p->next)
    {
        Node *minNode = p;
        for (Node *q = p->next; q != NULL; q = q->next)
        {
            if (q->data.thanhTien < minNode->data.thanhTien)
            {
                minNode = q;
            }
        }
        if (minNode != p)
        {
            swap(p->data, minNode->data);
        }
    }
    cout << "Danh sach vat tu sau khi sap xep: \n";
    HienThiDayDu(L);
}

// 2.6 Tim kiem tuyen tinh theo ma vat tu
void TimKiem(List L, string maVT)
{
    int dem = 0;
    for (Node *p = L.head; p != NULL; p = p->next)
    {
        if (p->data.ma == maVT)
        {
            if (dem == 0)
                InTieuDe();
            In1VatTu(p->data);
            dem++;
        }
    }
    if (dem == 0)
    {
        cout << "Khong tim thay vat tu co ma: " << maVT << endl;
    }
}

// 2.8 Thong ke vat tu
void DemSoLuongTheoKho(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = L.head;
    int demK1 = 0, demK2 = 0, demK3 = 0;
    while (p != NULL)
    {
        if (p->data.phanLoai == "K1")
            demK1++;
        else if (p->data.phanLoai == "K2")
            demK2++;
        else if (p->data.phanLoai == "K3")
            demK3++;
        p = p->next;
    }
    cout << "So luong vat tu trong kho K1: " << demK1 << endl;
    cout << "So luong vat tu trong kho K2: " << demK2 << endl;
    cout << "So luong vat tu trong kho K3: " << demK3 << endl;
}

void TongThanhTien(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = L.head;
    double tongK1 = 0, tongK2 = 0, tongK3 = 0, tongTatCa = 0;
    while (p != NULL)
    {
        tongTatCa += p->data.thanhTien;
        if (p->data.phanLoai == "K1")
            tongK1 += p->data.thanhTien;
        else if (p->data.phanLoai == "K2")
            tongK2 += p->data.thanhTien;
        else if (p->data.phanLoai == "K3")
            tongK3 += p->data.thanhTien;
        p = p->next;
    }
    cout << fixed << setprecision(2);
    cout << "Tong thanh tien cac vat tu trong kho K1: " << tongK1 << endl;
    cout << "Tong thanh tien cac vat tu trong kho K2: " << tongK2 << endl;
    cout << "Tong thanh tien cac vat tu trong kho K3: " << tongK3 << endl;
    cout << "Tong thanh tien tat ca vat tu: " << tongTatCa << endl;
}

void DonGiaCaoNhat(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    double maxGia = L.head->data.donGia;
    for (Node *p = L.head->next; p != NULL; p = p->next)
    {
        if (p->data.donGia > maxGia)
            maxGia = p->data.donGia;
    }
    cout << "Vat tu co don gia cao nhat:\n";
    InTieuDe();
    for (Node *p = L.head; p != NULL; p = p->next)
    {
        if (p->data.donGia == maxGia)
            In1VatTu(p->data);
    }
}

void ThanhTienNhoNhat(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    double minTien = L.head->data.thanhTien;
    for (Node *p = L.head->next; p != NULL; p = p->next)
    {
        if (p->data.thanhTien < minTien)
            minTien = p->data.thanhTien;
    }
    cout << "Vat tu co thanh tien nho nhat:\n";
    InTieuDe();
    for (Node *p = L.head; p != NULL; p = p->next)
    {
        if (p->data.thanhTien == minTien)
            In1VatTu(p->data);
    }
}

// ==================== DOI TUONG 2: HOA DON ====================
struct HoaDon
{ // Cau truc hoa don
    string maHD;
    string tenKh;
    string maVT;
    double thanhTien = 0;
};

struct NodeHD // Cau truc nut hoa don
{
    HoaDon data;
    NodeHD *next;
};

struct LstHD
{
    NodeHD *head;
    NodeHD *tail;
};

void khoiTao(LstHD &l)
{
    l.head = NULL;
    l.tail = NULL;
}

void khoiTaoHD(LstHD &l)
{
    khoiTao(l);
}

NodeHD *taoNode(HoaDon hd)
{
    NodeHD *p = new NodeHD;
    p->data = hd;
    p->next = NULL;
    return p;
}

void themCuoiHD(LstHD &LHD, HoaDon hd)
{
    NodeHD *p = taoNode(hd);
    if (LHD.head == NULL)
    {
        LHD.head = p;
        LHD.tail = p;
    }
    else
    {
        LHD.tail->next = p;
        LHD.tail = p;
    }
}

int demNutHD(LstHD l)
{
    int dem = 0;
    NodeHD *p = l.head;
    while (p != NULL)
    {
        dem++;
        p = p->next;
    }
    return dem;
}

void GPBoNhoHD(LstHD &L)
{
    while (L.head != NULL)
    {
        NodeHD *tam = L.head;
        L.head = L.head->next;
        delete tam;
    }
    L.tail = NULL;
}

bool nhapHD(HoaDon &hd)
{
    if (!nhapChuoiKhongRong("Nhap ma HD: ", hd.maHD))
        return false;
    if (!nhapChuoiKhongRong("Nhap ten khach hang: ", hd.tenKh))
        return false;
    if (!nhapChuoiKhongRong("Nhap ma vat tu: ", hd.maVT))
        return false;
    if (!nhapSoThucKhongAm("Nhap tong tien: ", hd.thanhTien))
        return false;
    return true;
}

HoaDon nhapHD()
{
    HoaDon hd;
    nhapHD(hd);
    return hd;
}

void nhapLstHD(LstHD &LHD)
{
    int nHD;
    if (!nhapSoNguyenKhongAm("Nhap so luong hoa don: ", nHD))
        return;
    for (int i = 0; i < nHD; i++)
    {
        cout << "\n--- Hoa don " << i + 1 << " ---\n";
        HoaDon hd;
        if (!nhapHD(hd))
            return;
        themCuoiHD(LHD, hd);
    }
}

// 2.1 Doc va luu danh sach hoa don tu file txt (maHD|tenKhachHang|maVatTu|thanhTien)
void DocFileHD(LstHD &L, string tenFile)
{
    ifstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file hoa don!\n";
        return;
    }

    GPBoNhoHD(L);

    string line;
    bool dongDau = true;
    while (getline(f, line))
    {
        if (dongDau)
        {
            xoaBOM(line);
            dongDau = false;
        }
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.find_first_not_of(" \t") == string::npos)
            continue;

        istringstream ss(line);
        HoaDon hd;
        string sThanhTien;
        if (!getline(ss, hd.maHD, '|'))
            continue;
        if (!getline(ss, hd.tenKh, '|'))
            continue;
        if (!getline(ss, hd.maVT, '|'))
            continue;
        if (!getline(ss, sThanhTien))
            continue;
        catKhoangTrang(hd.maHD);
        catKhoangTrang(hd.tenKh);
        catKhoangTrang(hd.maVT);
        catKhoangTrang(sThanhTien);
        if (hd.maHD.empty() || hd.tenKh.empty() || hd.maVT.empty())
            continue;

        try
        {
            size_t idx = 0;
            hd.thanhTien = stod(sThanhTien, &idx);
            if (idx != sThanhTien.size() || !isfinite(hd.thanhTien) || hd.thanhTien < 0)
                continue;
            if (hd.thanhTien == 0)
                hd.thanhTien = 0.0;
        }
        catch (...)
        {
            continue;
        }
        themCuoiHD(L, hd);
    }
    f.close();
    cout << "Doc file hoa don thanh cong!\n";
}

void LuuFileHD(LstHD L, string tenFile)
{
    if (L.head == NULL)
    {
        cout << "Danh sach hoa don rong!\n";
        return;
    }

    ofstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file de ghi hoa don!\n";
        return;
    }

    f << fixed << setprecision(2);
    NodeHD *p = L.head;
    while (p != NULL)
    {
        f << p->data.maHD << "|"
          << p->data.tenKh << "|"
          << p->data.maVT << "|"
          << p->data.thanhTien << "\n";
        p = p->next;
    }
    f.close();
    cout << "Luu file hoa don thanh cong!\n";
}

// 2.2 Hien thi danh sach hoa don (day du & theo dieu kien)
void InTieuDeHD()
{
    cout << left << setw(12) << "Ma HD" << setw(28) << "Ten khach hang" << setw(12) << "Ma VT" << setw(16) << "Thanh tien" << endl;
}

void In1HoaDon(HoaDon hd)
{
    cout << fixed << setprecision(2);
    cout << left << setw(12) << hd.maHD << setw(28) << hd.tenKh << setw(12) << hd.maVT << setw(16) << hd.thanhTien << endl;
}

void motHD(NodeHD *p)
{
    if (p == NULL)
        return;
    In1HoaDon(p->data);
}

void HienHD(LstHD L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    InTieuDeHD();
    NodeHD *p = L.head;
    while (p != NULL)
    {
        In1HoaDon(p->data);
        p = p->next;
    }
}

void hienHDDK(LstHD L, double mucTien)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    NodeHD *p = L.head;
    int dem = 0;
    while (p != NULL)
    {
        if (p->data.thanhTien >= mucTien)
        {
            if (dem == 0)
            {
                cout << fixed << setprecision(2);
                cout << "Danh sach hoa don co thanh tien >= " << mucTien << ":\n";
                InTieuDeHD();
            }
            In1HoaDon(p->data);
            dem++;
        }
        p = p->next;
    }
    if (dem == 0)
    {
        cout << fixed << setprecision(2);
        cout << "Khong co hoa don nao co thanh tien >= " << mucTien << endl;
    }
}

// 2.3 Bo sung phan tu hoa don
void ThemDauHD(LstHD &L, HoaDon hd)
{
    NodeHD *p = taoNode(hd);
    if (L.head != NULL)
    {
        p->next = L.head;
        L.head = p;
    }
    else
    {
        L.head = L.tail = p;
    }
}

void ThemSauHD(LstHD &L, NodeHD *q, HoaDon hd)
{
    if (q == NULL)
        return;

    NodeHD *p = taoNode(hd);
    p->next = q->next;
    q->next = p;
    if (q == L.tail)
    {
        L.tail = p;
    }
}

void ThemCoThuTuHD(LstHD &L, HoaDon hd)
{
    if (L.head == NULL || hd.thanhTien <= L.head->data.thanhTien)
    {
        ThemDauHD(L, hd);
        return;
    }
    NodeHD *q = L.head;
    while (q->next != NULL && q->next->data.thanhTien < hd.thanhTien)
    {
        q = q->next;
    }
    ThemSauHD(L, q, hd);
}

void ThemViTriHD(LstHD &l, HoaDon hd, int k)
{
    int n = demNutHD(l);
    if (k < 0 || k > n)
    {
        cout << "Vi tri khong hop le\n";
        return;
    }
    if (k == 0)
    {
        ThemDauHD(l, hd);
    }
    else if (k == n)
    {
        themCuoiHD(l, hd);
    }
    else
    {
        NodeHD *q = l.head;
        for (int i = 0; i < k - 1; i++)
            q = q->next;
        ThemSauHD(l, q, hd);
    }
    cout << "Da chen hoa don vao vi tri " << k << "!\n";
}

// 2.4 Loai bo phan tu hoa don
void XoaDauHD(LstHD &l)
{
    if (l.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    NodeHD *p = l.head;
    l.head = p->next;
    if (l.head == NULL)
        l.tail = NULL;
    delete p;
    cout << "Da xoa hoa don o dau danh sach!\n";
}

void XoaCuoiHD(LstHD &l)
{
    if (l.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    if (l.head == l.tail)
    {
        delete l.head;
        l.head = l.tail = NULL;
        cout << "Da xoa hoa don o cuoi danh sach!\n";
        return;
    }
    NodeHD *q = l.head;
    while (q->next != l.tail)
        q = q->next;
    delete l.tail;
    q->next = NULL;
    l.tail = q;
    cout << "Da xoa hoa don o cuoi danh sach!\n";
}

void XoaViTriHD(LstHD &l, int k)
{
    if (l.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    int n = demNutHD(l);
    if (k < 0 || k >= n)
    {
        cout << "Vi tri khong hop le\n";
        return;
    }
    if (k == 0)
    {
        XoaDauHD(l);
        return;
    }
    if (k == n - 1)
    {
        XoaCuoiHD(l);
        return;
    }
    NodeHD *q = l.head;
    for (int i = 0; i < k - 1; i++)
        q = q->next;
    NodeHD *p = q->next;
    q->next = p->next;
    delete p;
    cout << "Da xoa hoa don tai vi tri " << k << "!\n";
}

// 2.5 Sap xep hoa don theo thanh tien
void SelectionSortHD(LstHD &L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    for (NodeHD *p = L.head; p != NULL && p->next != NULL; p = p->next)
    {
        NodeHD *minNode = p;
        for (NodeHD *q = p->next; q != NULL; q = q->next)
        {
            if (q->data.thanhTien < minNode->data.thanhTien)
            {
                minNode = q;
            }
        }
        if (minNode != p)
        {
            swap(p->data, minNode->data);
        }
    }
    cout << "Danh sach hoa don sau khi sap xep: \n";
    HienHD(L);
}

// 2.6 Tim kiem hoa don theo ma
void TimKiemHD(LstHD L, string maHD)
{
    int dem = 0;
    for (NodeHD *p = L.head; p != NULL; p = p->next)
    {
        if (p->data.maHD == maHD)
        {
            if (dem == 0)
                InTieuDeHD();
            In1HoaDon(p->data);
            dem++;
        }
    }
    if (dem == 0)
    {
        cout << "Khong tim thay hoa don co ma: " << maHD << endl;
    }
}

// 2.8 Thong ke hoa don
void DemHoaDonTheoMaVT(LstHD L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    cout << "Thong ke so luong hoa don theo ma vat tu:\n";
    cout << left << setw(15) << "Ma VT" << setw(15) << "So hoa don" << endl;
    for (NodeHD *p = L.head; p != NULL; p = p->next)
    {
        bool daDem = false;
        for (NodeHD *t = L.head; t != p; t = t->next)
        {
            if (t->data.maVT == p->data.maVT)
            {
                daDem = true;
                break;
            }
        }
        if (daDem)
            continue;

        int dem = 0;
        for (NodeHD *t = p; t != NULL; t = t->next)
        {
            if (t->data.maVT == p->data.maVT)
                dem++;
        }
        cout << left << setw(15) << p->data.maVT << setw(15) << dem << endl;
    }
}

void TongThanhTienHD(LstHD L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    cout << fixed << setprecision(2);
    cout << "Thong ke tong thanh tien hoa don theo ma vat tu:\n";
    cout << left << setw(15) << "Ma VT" << setw(20) << "Tong thanh tien" << endl;
    double tongTatCa = 0;
    for (NodeHD *p = L.head; p != NULL; p = p->next)
    {
        tongTatCa += p->data.thanhTien;
        bool daTinh = false;
        for (NodeHD *t = L.head; t != p; t = t->next)
        {
            if (t->data.maVT == p->data.maVT)
            {
                daTinh = true;
                break;
            }
        }
        if (daTinh)
            continue;

        double tongTheoVT = 0;
        for (NodeHD *t = p; t != NULL; t = t->next)
        {
            if (t->data.maVT == p->data.maVT)
                tongTheoVT += t->data.thanhTien;
        }
        cout << left << setw(15) << p->data.maVT << setw(20) << tongTheoVT << endl;
    }
    cout << "Tong thanh tien tat ca hoa don: " << tongTatCa << endl;
}

void ThanhTienCaoNhatHD(LstHD L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    double maxTien = L.head->data.thanhTien;
    for (NodeHD *p = L.head->next; p != NULL; p = p->next)
    {
        if (p->data.thanhTien > maxTien)
            maxTien = p->data.thanhTien;
    }
    cout << "Hoa don co thanh tien cao nhat:\n";
    InTieuDeHD();
    for (NodeHD *p = L.head; p != NULL; p = p->next)
    {
        if (p->data.thanhTien == maxTien)
            In1HoaDon(p->data);
    }
}

void ThanhTienNhoNhatHD(LstHD L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    double minTien = L.head->data.thanhTien;
    for (NodeHD *p = L.head->next; p != NULL; p = p->next)
    {
        if (p->data.thanhTien < minTien)
            minTien = p->data.thanhTien;
    }
    cout << "Hoa don co thanh tien nho nhat:\n";
    InTieuDeHD();
    for (NodeHD *p = L.head; p != NULL; p = p->next)
    {
        if (p->data.thanhTien == minTien)
            In1HoaDon(p->data);
    }
}

// ==================== MENU QUAN LY ====================
void menuVatTu(List &L)
{
    int choice;
    while (true)
    {
        cout << "\n================MENU VAT TU (DSLK DON)================\n";
        cout << "1. Nhap danh sach vat tu\n";
        cout << "2. Hien danh sach vat tu\n";
        cout << "3. Luu danh sach vat tu ra file\n";
        cout << "4. Doc danh sach vat tu tu file\n";
        cout << "5. Hien danh sach vat tu theo kho\n";
        cout << "6. Chen vat tu theo vi tri\n";
        cout << "7. Xoa vat tu dau danh sach\n";
        cout << "8. Xoa vat tu cuoi danh sach\n";
        cout << "9. Xoa vat tu theo vi tri\n";
        cout << "10. Thong ke so luong vat tu cua tung kho\n";
        cout << "11. Thong ke tong thanh tien cac vat tu theo kho\n";
        cout << "12. Vat tu co don gia cao nhat\n";
        cout << "13. Vat tu co thanh tien nho nhat\n";
        cout << "14. Sap xep danh sach vat tu theo thanh tien\n";
        cout << "15. Tim thong tin vat tu theo ma\n";
        cout << "16. Dem so luong vat tu trong danh sach\n";
        cout << "0. Quay lai menu chinh\n";
        if (!nhapSoNguyen("Chon chuc nang: ", choice))
            return;

        switch (choice)
        {
        case 1:
            nhapDS(L);
            break;
        case 2:
            HienThiDayDu(L);
            break;
        case 3:
            LuuFile(L, "vatTu.txt");
            break;
        case 4:
            DocFile(L, "vatTu.txt");
            break;
        case 5:
        {
            string maK;
            if (!nhapMaKho(maK))
                return;
            HienThiTheoKho(L, maK);
            break;
        }
        case 6:
        {
            cout << "--- Nhap vat tu can chen ---\n";
            QLVatTu vt;
            if (!nhapVT(vt))
                return;
            int k;
            string prompt = "Nhap vi tri can chen (0.." + to_string(demNut(L)) + "): ";
            if (!nhapSoNguyen(prompt, k))
                return;
            ThemViTri(L, vt, k);
            break;
        }
        case 7:
            XoaDau(L);
            break;
        case 8:
            XoaCuoi(L);
            break;
        case 9:
        {
            if (L.head == NULL)
            {
                cout << "DS rong \n";
                break;
            }
            int k;
            string prompt = "Nhap vi tri can xoa (0.." + to_string(demNut(L) - 1) + "): ";
            if (!nhapSoNguyen(prompt, k))
                return;
            XoaViTri(L, k);
            break;
        }
        case 10:
            DemSoLuongTheoKho(L);
            break;
        case 11:
            TongThanhTien(L);
            break;
        case 12:
            DonGiaCaoNhat(L);
            break;
        case 13:
            ThanhTienNhoNhat(L);
            break;
        case 14:
            SelectionSort(L);
            break;
        case 15:
        {
            string maTim;
            if (!nhapChuoiKhongRong("Nhap ma vat tu can tim: ", maTim))
                return;
            TimKiem(L, maTim);
            break;
        }
        case 16:
        {
            int nut = demNut(L);
            cout << "So vat tu trong danh sach: " << nut << endl;
            break;
        }
        case 0:
            return;
        default:
            cout << "Nhap lai \n";
            break;
        }
    }
}

void menuHoaDon(LstHD &LHD)
{
    int choice;
    while (true)
    {
        cout << "\n================MENU HOA DON (DSLK DON)================\n";
        cout << "1. Nhap danh sach hoa don\n";
        cout << "2. Hien danh sach hoa don\n";
        cout << "3. Luu danh sach hoa don ra file\n";
        cout << "4. Doc danh sach hoa don tu file\n";
        cout << "5. Hien hoa don co thanh tien >= muc nhap vao\n";
        cout << "6. Chen hoa don theo vi tri\n";
        cout << "7. Xoa hoa don dau danh sach\n";
        cout << "8. Xoa hoa don cuoi danh sach\n";
        cout << "9. Xoa hoa don theo vi tri\n";
        cout << "10. Thong ke so luong hoa don theo ma vat tu\n";
        cout << "11. Thong ke tong thanh tien hoa don\n";
        cout << "12. Hoa don co thanh tien cao nhat\n";
        cout << "13. Hoa don co thanh tien nho nhat\n";
        cout << "14. Sap xep danh sach hoa don theo thanh tien\n";
        cout << "15. Tim thong tin hoa don theo ma\n";
        cout << "16. Dem so luong hoa don trong danh sach\n";
        cout << "0. Quay lai menu chinh\n";
        if (!nhapSoNguyen("Chon chuc nang: ", choice))
            return;

        switch (choice)
        {
        case 1:
            nhapLstHD(LHD);
            break;
        case 2:
            HienHD(LHD);
            break;
        case 3:
            LuuFileHD(LHD, "hoaDon.txt");
            break;
        case 4:
            DocFileHD(LHD, "hoaDon.txt");
            break;
        case 5:
        {
            double mucTien;
            if (!nhapSoThucKhongAm("Nhap muc thanh tien toi thieu: ", mucTien))
                return;
            hienHDDK(LHD, mucTien);
            break;
        }
        case 6:
        {
            cout << "--- Nhap hoa don can chen ---\n";
            HoaDon hd;
            if (!nhapHD(hd))
                return;
            int k;
            string prompt = "Nhap vi tri can chen (0.." + to_string(demNutHD(LHD)) + "): ";
            if (!nhapSoNguyen(prompt, k))
                return;
            ThemViTriHD(LHD, hd, k);
            break;
        }
        case 7:
            XoaDauHD(LHD);
            break;
        case 8:
            XoaCuoiHD(LHD);
            break;
        case 9:
        {
            if (LHD.head == NULL)
            {
                cout << "DS rong \n";
                break;
            }
            int k;
            string prompt = "Nhap vi tri can xoa (0.." + to_string(demNutHD(LHD) - 1) + "): ";
            if (!nhapSoNguyen(prompt, k))
                return;
            XoaViTriHD(LHD, k);
            break;
        }
        case 10:
            DemHoaDonTheoMaVT(LHD);
            break;
        case 11:
            TongThanhTienHD(LHD);
            break;
        case 12:
            ThanhTienCaoNhatHD(LHD);
            break;
        case 13:
            ThanhTienNhoNhatHD(LHD);
            break;
        case 14:
            SelectionSortHD(LHD);
            break;
        case 15:
        {
            string maTim;
            if (!nhapChuoiKhongRong("Nhap ma hoa don can tim: ", maTim))
                return;
            TimKiemHD(LHD, maTim);
            break;
        }
        case 16:
        {
            int nut = demNutHD(LHD);
            cout << "So hoa don trong danh sach: " << nut << endl;
            break;
        }
        case 0:
            return;
        default:
            cout << "Nhap lai \n";
            break;
        }
    }
}

int main()
{
    List L;
    LstHD LHD;
    khoiTao(L);
    khoiTao(LHD);

    int choice;
    while (true)
    {
        cout << "\n================QUAN LY KHO VAT TU (DSLK DON)================\n";
        cout << "1. Quan ly Vat tu\n";
        cout << "2. Quan ly Hoa don\n";
        cout << "0. Thoat chuong trinh\n";
        if (!nhapSoNguyen("Chon doi tuong quan ly: ", choice))
        {
            GPBoNho(L);
            GPBoNhoHD(LHD);
            return 0;
        }
        switch (choice)
        {
        case 1:
            menuVatTu(L);
            break;
        case 2:
            menuHoaDon(LHD);
            break;
        case 0:
            GPBoNho(L);
            GPBoNhoHD(LHD);
            return 0;
        default:
            cout << "Nhap lai \n";
            break;
        }
    }
}
