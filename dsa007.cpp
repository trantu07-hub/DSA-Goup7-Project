#include <bits/stdc++.h>
using namespace std;

struct QLVatTu
{ // Cau truc vat tu
    string ma;
    string ten;
    int soLuong;
    double donGia;
    double thanhTien = soLuong * donGia;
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
// KHoi tao
void khoiTao(List &l)
{
    l.head = NULL;
    l.tail = NULL;
}
// Tao nut
Node *taoNode(QLVatTu vt)
{
    Node *p = new Node;
    p->data = vt;
    p->next = NULL;
    return p;
}
// Them cuoi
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
// Duyet va in danh sach
void duyetIn(List l)
{
    Node *p = l.head;
    if (p == NULL)
    {
        cout << "Danh sach trong" << endl;
    }
    cout << left << setw(10) << "Ma VT" << setw(25) << "Ten VT" << setw(5) << "SL" << setw(10) << "Don gia" << setw(10) << "Thanh tien" << setw(5) << "PL" << endl;
    while (p->next != NULL)
    {
        cout << left << setw(10) << p->data.ma << setw(25) << p->data.ten << setw(5) << p->data.soLuong << setw(10) << p->data.donGia << setw(10) << p->data.thanhTien << setw(5) << p->data.phanLoai << endl;
        p = p->next;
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
QLVatTu nhapVT()
{
    QLVatTu vt;
    cout << "Ma VT: ";
    getline(cin, vt.ma);
    cout << "Ten VT: ";
    getline(cin, vt.ten);
    cout << "So luong nhap: ";
    cin >> vt.soLuong;
    cout << "Don gia nhap: ";
    cin >> vt.donGia;
    cin.ignore();
    vt.thanhTien = vt.soLuong * vt.donGia;
    do
    {

        cout << "Ma kho (K1/K2/K3): ";
        getline(cin, vt.phanLoai);
    } while (vt.phanLoai != "K1" && vt.phanLoai != "K2" && vt.phanLoai != "K3");
    return vt;
}
void nhapDS(List &l)
{
    int n;
    cout << "Nhap so vat tu: ";
    cin >> n;
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cout << "\n Vat tu " << i + 1 << "\n";
        QLVatTu vt = nhapVT();
        themCuoi(l, vt);
    }
}
// 2.1
// Doc danh sach vat tu tu file txt (vd: ma|ten|soLuong|donGia|thanhTien|phanLoai)--minh
void DocFile(List &L, string tenFile)
{
    ifstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file!\n";
        return;
    }
    // Xoa danh sach cu truoc khi doc lai
    while (L.head != NULL)
    {
        Node *tam = L.head;
        L.head = L.head->next;
        delete tam;
    }
    L.tail = NULL;

    QLVatTu vt;
    while (getline(f, vt.ma, '|'))
    {
        while (!vt.ma.empty() && (vt.ma[0] == '\n' || vt.ma[0] == '\r'))
        {
            vt.ma.erase(0, 1);
        }
        if (!getline(f, vt.ten, '|'))
            break;
        if (!(f >> vt.soLuong))
            break;
        f.ignore(100, '|');
        if (!(f >> vt.donGia))
            break;
        f.ignore(100, '|');
        if (!(f >> vt.thanhTien))
            break;
        f.ignore(100, '|');
        getline(f, vt.phanLoai);
        if (!vt.phanLoai.empty() && vt.phanLoai.back() == '\r')
        {
            vt.phanLoai.pop_back();
        }
        themCuoi(L, vt);
    }
    f.close();
    cout << "Doc file thanh cong!\n";
}
// Luu danh sach vat tu ra file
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
          << p->data.phanLoai << endl;
        p = p->next;
    }
    f.close();
    cout << "Luu file thanh cong!\n";
}
// 2.2
// Hien thi danh sach (day du & theo yeu cau)--minh
void InTieuDe()
{
    cout << left << setw(10) << "Ma VT" << setw(25) << "Ten VT" << setw(8) << "SL" << setw(12) << "Don gia" << setw(15) << "Thanh tien" << setw(5) << "PL" << endl;
}

void In1VatTu(QLVatTu vt)
{
    cout << fixed << setprecision(2);
    cout << left << setw(10) << vt.ma << setw(25) << vt.ten << setw(8) << vt.soLuong << setw(12) << vt.donGia << setw(15) << vt.thanhTien << setw(5) << vt.phanLoai << endl;
}

// Hien thi day du danh sach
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

// Hien thi danh sach theo yeu cau (loc theo ma kho K1/K2/K3)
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
//-------------
// dang lam nhe
// them o nho vao dau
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

// thêm sau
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

// chend có thứ tự
void ThemCoThuTu(List &l, QLVatTu vt)
{
    Node *p = taoNode(vt);
    if (l.head == NULL || vt.thanhTien <= l.head->data.thanhTien)
    {
        p->next = l.head;
        l.head = p;
        if (l.tail == NULL)
        {
            l.tail = p;
        }
        return;
    }
    Node *q = l.head;
    while (q->next != NULL && q->next->data.thanhTien < vt.thanhTien)
    {
        q = q->next;
    }
    p->next = q->next;
    q->next = p;
    if (p->next == NULL)
    {
        l.tail = p;
    }
}
// chen vi tri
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
        return;
    }
    if (k == n)
    {
        themCuoi(l, vt);
        return;
    }
    Node *q = l.head;
    for (int i = 0; i < k - 1; i++)
        q = q->next;
    ThemSau(l, q, vt);
}
// 2.4
// loai ptu khoi dau danh sach
void XoaDau(List &l)
{
    if (l.head == NULL)
        return;
    Node *p = l.head;
    l.head = p->next;
    if (l.head == NULL)
        l.tail = NULL;
    delete p;
}
// loai ptu khoi cuoi danh sach
void XoaCuoi(List &l)
{
    if (l.head == NULL)
        return;
    if (l.head == l.tail)
    {
        delete l.head;
        l.head = l.tail = NULL;
        return;
    }
    Node *q = l.head;
    while (q->next != l.tail)
        q = q->next;
    delete l.tail;
    q->next = NULL;
    l.tail = q;
}
// loai ptu theo vi tri
void XoaViTri(List &l, int k)
{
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
}

// Sap xep selection -trantu
void SelectionSort(List &L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = L.head;
    while (p != NULL)
    {
        Node *q = p->next;
        while (q != NULL)
        {
            if (p->data.thanhTien > q->data.thanhTien)
            {
                swap(p->data, q->data);
            }
            q = q->next;
        }
        p = p->next;
    }
    cout << "Danh sach sau khi sap xep: \n";
    HienThiDayDu(L);
}

// Tim kiem theo ma vat tu(tim kiem tuyen tinh) -trantu
void TimKiem(List L, string maVT)
{
    Node *p = L.head;
    while (p != NULL)
    {
        if (p->data.ma == maVT)
        {
            cout << left << setw(10) << "Ma VT" << setw(25) << "Ten VT" << setw(5) << "SL" << setw(10) << "Don gia" << setw(10) << "Thanh tien" << setw(5) << "PL" << endl;
            cout << left << setw(10) << p->data.ma << setw(25) << p->data.ten << setw(5) << p->data.soLuong << setw(10) << p->data.donGia << setw(10) << p->data.thanhTien << setw(5) << p->data.phanLoai << endl;
            return;
        }
        p = p->next;
    }
    if (p->next == NULL && p->data.ma != maVT)
    {
        cout << "Khong tim thay vat tu co ma: " << maVT << endl;
        return;
    }
}
// Thong ke dem so luong vat tu theo phan loai kho -trantu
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
        {
            demK1++;
        }
        else if (p->data.phanLoai == "K2")
        {
            demK2++;
        }
        else if (p->data.phanLoai == "K3")
        {
            demK3++;
        }
        p = p->next;
    }
    cout << "So luong vat tu trong kho K1: " << demK1 << endl;
    cout << "So luong vat tu trong kho K2: " << demK2 << endl;
    cout << "So luong vat tu trong kho K3: " << demK3 << endl;
}
// Thong ke tong thanh tien cac vat tu theo kho -trantu
void TongThanhTien(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = L.head;
    int tongK1 = 0, tongK2 = 0, tongK3 = 0;
    while (p != NULL)
    {
        if (p->data.phanLoai == "K1")
        {
            tongK1 += p->data.thanhTien;
        }
        else if (p->data.phanLoai == "K2")
        {
            tongK2 += p->data.thanhTien;
        }
        else if (p->data.phanLoai == "K3")
        {
            tongK3 += p->data.thanhTien;
        }
        p = p->next;
    }
    cout << "Tong thanh tien cac vat tu trong kho K1: " << tongK1 << endl;
    cout << "Tong thanh tien cac vat tu trong kho K2: " << tongK2 << endl;
    cout << "Tong thanh tien cac vat tu trong kho K3: " << tongK3 << endl;
}

// Vat tu co don gia cao nhat -trantu
void DonGiaCaoNhat(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = L.head;
    ;
    Node *maxNode = L.head;
    ;
    while (p != NULL)
    {
        if (p->data.donGia > maxNode->data.donGia)
        {
            maxNode = p;
        }
        p = p->next;
    }
    cout << "Vat tu co don gia cao nhat: " << endl;
    cout << left << setw(10) << "Ma VT" << setw(25) << "Ten VT" << setw(5) << "SL" << setw(10) << "Don gia" << setw(10) << "Thanh tien" << setw(5) << "PL" << endl;
    cout << left << setw(10) << maxNode->data.ma << setw(25) << maxNode->data.ten << setw(5) << maxNode->data.soLuong << setw(10) << maxNode->data.donGia << setw(10) << maxNode->data.thanhTien << setw(5) << maxNode->data.phanLoai << endl;
}

// Vat tu co thanh tien nho nhat -trantu
void ThanhTienNhoNhat(List L)
{
    if (L.head == NULL)
    {
        cout << "DS rong \n";
        return;
    }
    Node *p = L.head;
    ;
    Node *minNode = L.head;
    ;
    while (p != NULL)
    {
        if (p->data.thanhTien < minNode->data.thanhTien)
        {
            minNode = p;
        }
        p = p->next;
    }
    cout << "Vat tu co thanh tien nho nhat: " << endl;
    cout << left << setw(10) << "Ma VT" << setw(25) << "Ten VT" << setw(5) << "SL" << setw(10) << "Don gia" << setw(10) << "Thanh tien" << setw(5) << "PL" << endl;
    cout << left << setw(10) << minNode->data.ma << setw(25) << minNode->data.ten << setw(5) << minNode->data.soLuong << setw(10) << minNode->data.donGia << setw(10) << minNode->data.thanhTien << setw(5) << minNode->data.phanLoai << endl;
}

void GPBoNho(List &L)
{
    Node *p = L.head;
    if (p == NULL)
        return;
    while (p != NULL)
    {
        delete p;
        p = p->next;
    }
}

int main()
{
    List L;
    khoiTao(L);
    QLVatTu vt;
    int choice;
    while (true)
    {
        cout << "\n=====================MENU====================\n";
        cout << "1.Nhap danh sach vat tu \n";
        cout << "2.Hien danh sach vat tu \n";
        cout << "3.Luu danh sach vat tu ra file \n";
        cout << "4.Doc danh sach vat tu tu file \n";
        cout << "5.Hien danh sach vat tu theo kho \n";
        cout << "6.Chen theo vi tri \n";
        cout << "7.Xoa phan tu dau danh sach \n";
        cout << "8.Xoa phan tu cuoi danh sach \n";
        cout << "9.Xoa phan tu theo vi tri \n";
        cout << "10.Thong ke so luong vat tu cua tung kho \n";
        cout << "11.Thong ke tong thanh tien cac vat tu theo kho \n";
        cout << "12.Vat tu co don gia cao nhat \n";
        cout << "13.Vat tu co thanh tien nho nhat \n";
        cout << "14.Sap xep danh sach theo thanh tien \n";
        cout << "15.Tim thong tin vat tu theo ma \n";
        cout << "16.Dem so luong vat tu trong danh sach \n";
        cout << "0. Thoat\n";
        cout << "Chon chuc nang: ";
        cin >> choice;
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
            DocFile(L, "vattu.txt");
            break;
        case 5:
        {
            string maK;
            do
            {
                cin.ignore();
                cout << "Ma kho (K1/K2/K3): ";
                getline(cin, maK);
            } while (maK != "K1" && maK != "K2" && maK != "K3");
            HienThiTheoKho(L, maK);
            break;
        }
        case 6:
        {
            cout << "---Nhap vat tu--- \n";
            QLVatTu vt = nhapVT();
            cout << "Nhap vi tri: ";
            int k;
            cin >> k;
            ThemViTri(L, vt, k);
        }
        case 7:
            XoaDau(L);
            break;
        case 8:
            XoaCuoi(L);
            break;
        case 9:
        {
            int k;
            cout << "Nhap vi tri can xoa: ";
            cin >> k;
            XoaViTri(L, k);
            break;
        }
        case 10:
        {
            DemSoLuongTheoKho(L);
            break;
        }
        case 11:
            TongThanhTien(L);
            break;
        case 12:
        {
            DonGiaCaoNhat(L);
            break;
        }
        case 13:
        {
            ThanhTienNhoNhat(L);
            break;
        }
        case 14:
            SelectionSort(L);
            break;
        case 15:
        {
            string maTim;
            cout << "Nhap ma vat tu can tim: ";
            cin.ignore();
            getline(cin, maTim);
            TimKiem(L, maTim);
            break;
        }
        case 16:
        {
            int nut=demNut(L);
            cout<<"So vat tu trong danh sach: "<<nut<<endl;
            break;
        }
        case 0:
            return 0;
            break;
        default:
            cout << "Nhap lai \n";
            break;
        }
    }
}