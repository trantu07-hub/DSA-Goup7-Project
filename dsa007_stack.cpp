#include <bits/stdc++.h>
using namespace std;

// ==================== DOI TUONG 1: VAT TU ====================
struct QLVatTu
{ // Cau truc vat tu
    string ma;
    string ten;
    int soLuong;
    double donGia;
    double thanhTien = 0;
    string phanLoai;
};

struct Node // Cau truc nut vat tu trong ngan xep
{
    QLVatTu data;
    Node *next;
};

struct Stack
{
    Node *top;
};

// Khoi tao ngan xep vat tu
void khoiTao(Stack &s)
{
    s.top = NULL;
}

// Kiem tra ngan xep rong
bool isEmpty(Stack s)
{
    return s.top == NULL;
}

// Tao nut vat tu
Node *taoNode(QLVatTu vt)
{
    Node *p = new Node;
    p->data = vt;
    p->next = NULL;
    return p;
}

// Them phan tu vao dinh ngan xep (Push)
void push(Stack &s, QLVatTu vt)
{
    Node *p = taoNode(vt);
    p->next = s.top;
    s.top = p;
}

// Lay va xoa phan tu o dinh ngan xep (Pop)
bool pop(Stack &s, QLVatTu &vt)
{
    if (isEmpty(s))
    {
        return false;
    }
    Node *p = s.top;
    vt = p->data;
    s.top = p->next;
    delete p;
    return true;
}

// Xem phan tu o dinh ngan xep (Peek / Top)
bool peek(Stack s, QLVatTu &vt)
{
    if (isEmpty(s))
    {
        return false;
    }
    vt = s.top->data;
    return true;
}

int demNut(Stack s)
{
    int dem = 0;
    Node *p = s.top;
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

void nhapDS(Stack &s)
{
    int n;
    cout << "Nhap so vat tu: ";
    cin >> n;
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cout << "\n Vat tu " << i + 1 << "\n";
        QLVatTu vt = nhapVT();
        push(s, vt);
    }
}

void GPBoNho(Stack &s)
{
    while (s.top != NULL)
    {
        Node *tam = s.top;
        s.top = s.top->next;
        delete tam;
    }
}

// Doc danh sach vat tu tu file txt (vd: ma|ten|soLuong|donGia|thanhTien|phanLoai)
void DocFile(Stack &s, string tenFile)
{
    ifstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file!\n";
        return;
    }
    GPBoNho(s);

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
        push(s, vt);
    }
    f.close();
    cout << "Doc file thanh cong!\n";
}

// Luu ngan xep vat tu ra file
void LuuFile(Stack s, string tenFile)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    ofstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file de ghi!\n";
        return;
    }

    f << fixed << setprecision(2);
    Node *p = s.top;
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

void InTieuDe()
{
    cout << left << setw(10) << "Ma VT" << setw(25) << "Ten VT" << setw(8) << "SL" << setw(12) << "Don gia" << setw(15) << "Thanh tien" << setw(5) << "PL" << endl;
}

void In1VatTu(QLVatTu vt)
{
    cout << fixed << setprecision(2);
    cout << left << setw(10) << vt.ma << setw(25) << vt.ten << setw(8) << vt.soLuong << setw(12) << vt.donGia << setw(15) << vt.thanhTien << setw(5) << vt.phanLoai << endl;
}

void HienThiDayDu(Stack s)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    InTieuDe();
    Node *p = s.top;
    while (p != NULL)
    {
        In1VatTu(p->data);
        p = p->next;
    }
}

void HienThiTheoKho(Stack s, string maKho)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    Node *p = s.top;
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

void SelectionSort(Stack &s)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    Node *p = s.top;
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
    cout << "Ngan xep sau khi sap xep: \n";
    HienThiDayDu(s);
}

void TimKiem(Stack s, string maVT)
{
    Node *p = s.top;
    while (p != NULL)
    {
        if (p->data.ma == maVT)
        {
            InTieuDe();
            In1VatTu(p->data);
            return;
        }
        p = p->next;
    }
    cout << "Khong tim thay vat tu co ma: " << maVT << endl;
}

void DemSoLuongTheoKho(Stack s)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    Node *p = s.top;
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

void TongThanhTien(Stack s)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    Node *p = s.top;
    double tongK1 = 0, tongK2 = 0, tongK3 = 0;
    while (p != NULL)
    {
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
}

void DonGiaCaoNhat(Stack s)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    Node *p = s.top;
    Node *maxNode = s.top;
    while (p != NULL)
    {
        if (p->data.donGia > maxNode->data.donGia)
        {
            maxNode = p;
        }
        p = p->next;
    }
    cout << "Vat tu co don gia cao nhat: " << endl;
    InTieuDe();
    In1VatTu(maxNode->data);
}

void ThanhTienNhoNhat(Stack s)
{
    if (isEmpty(s))
    {
        cout << "Ngan xep rong \n";
        return;
    }
    Node *p = s.top;
    Node *minNode = s.top;
    while (p != NULL)
    {
        if (p->data.thanhTien < minNode->data.thanhTien)
        {
            minNode = p;
        }
        p = p->next;
    }
    cout << "Vat tu co thanh tien nho nhat: " << endl;
    InTieuDe();
    In1VatTu(minNode->data);
}

// ==================== DOI TUONG 2: PHIEU NHAP ====================
struct PhieuNhap
{ // Cau truc phieu nhap vat tu
    string maPN;
    string ngayNhap;
    string nhaCungCap;
    string maKho;
    int soLuongVT;
    double tongTien;
};

struct NodePN // Cau truc nut phieu nhap trong ngan xep
{
    PhieuNhap data;
    NodePN *next;
};

struct StackPN
{
    NodePN *top;
};

void khoiTaoPN(StackPN &s)
{
    s.top = NULL;
}

bool isEmptyPN(StackPN s)
{
    return s.top == NULL;
}

NodePN *taoNodePN(PhieuNhap pn)
{
    NodePN *p = new NodePN;
    p->data = pn;
    p->next = NULL;
    return p;
}

void pushPN(StackPN &s, PhieuNhap pn)
{
    NodePN *p = taoNodePN(pn);
    p->next = s.top;
    s.top = p;
}

bool popPN(StackPN &s, PhieuNhap &pn)
{
    if (isEmptyPN(s))
    {
        return false;
    }
    NodePN *p = s.top;
    pn = p->data;
    s.top = p->next;
    delete p;
    return true;
}

bool peekPN(StackPN s, PhieuNhap &pn)
{
    if (isEmptyPN(s))
    {
        return false;
    }
    pn = s.top->data;
    return true;
}

int demNutPN(StackPN s)
{
    int dem = 0;
    NodePN *p = s.top;
    while (p != NULL)
    {
        dem++;
        p = p->next;
    }
    return dem;
}

PhieuNhap nhap1PN()
{
    PhieuNhap pn;
    cout << "Ma phieu nhap: ";
    getline(cin, pn.maPN);
    cout << "Ngay nhap (dd/mm/yyyy): ";
    getline(cin, pn.ngayNhap);
    cout << "Nha cung cap: ";
    getline(cin, pn.nhaCungCap);
    do
    {
        cout << "Ma kho (K1/K2/K3): ";
        getline(cin, pn.maKho);
    } while (pn.maKho != "K1" && pn.maKho != "K2" && pn.maKho != "K3");
    cout << "So luong vat tu nhap: ";
    cin >> pn.soLuongVT;
    cout << "Tong tien phieu nhap: ";
    cin >> pn.tongTien;
    cin.ignore();
    return pn;
}

void nhapDSPN(StackPN &s)
{
    int n;
    cout << "Nhap so phieu nhap: ";
    cin >> n;
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cout << "\n Phieu nhap " << i + 1 << "\n";
        PhieuNhap pn = nhap1PN();
        pushPN(s, pn);
    }
}

void GPBoNhoPN(StackPN &s)
{
    while (s.top != NULL)
    {
        NodePN *tam = s.top;
        s.top = s.top->next;
        delete tam;
    }
}

// Doc danh sach phieu nhap tu file txt (maPN|ngayNhap|nhaCungCap|maKho|soLuongVT|tongTien)
void DocFilePN(StackPN &s, string tenFile)
{
    ifstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file!\n";
        return;
    }
    GPBoNhoPN(s);

    PhieuNhap pn;
    while (getline(f, pn.maPN, '|'))
    {
        while (!pn.maPN.empty() && (pn.maPN[0] == '\n' || pn.maPN[0] == '\r'))
        {
            pn.maPN.erase(0, 1);
        }
        if (!getline(f, pn.ngayNhap, '|'))
            break;
        if (!getline(f, pn.nhaCungCap, '|'))
            break;
        if (!getline(f, pn.maKho, '|'))
            break;
        if (!(f >> pn.soLuongVT))
            break;
        f.ignore(100, '|');
        if (!(f >> pn.tongTien))
            break;
        string rac;
        getline(f, rac);
        pushPN(s, pn);
    }
    f.close();
    cout << "Doc file phieu nhap thanh cong!\n";
}

void LuuFilePN(StackPN s, string tenFile)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    ofstream f(tenFile);
    if (!f.is_open())
    {
        cout << "Khong mo duoc file de ghi!\n";
        return;
    }

    f << fixed << setprecision(2);
    NodePN *p = s.top;
    while (p != NULL)
    {
        f << p->data.maPN << "|"
          << p->data.ngayNhap << "|"
          << p->data.nhaCungCap << "|"
          << p->data.maKho << "|"
          << p->data.soLuongVT << "|"
          << p->data.tongTien << endl;
        p = p->next;
    }
    f.close();
    cout << "Luu file phieu nhap thanh cong!\n";
}

void InTieuDePN()
{
    cout << left << setw(10) << "Ma PN" << setw(14) << "Ngay nhap" << setw(22) << "Nha cung cap" << setw(8) << "Kho" << setw(8) << "SL VT" << setw(15) << "Tong tien" << endl;
}

void In1PhieuNhap(PhieuNhap pn)
{
    cout << fixed << setprecision(2);
    cout << left << setw(10) << pn.maPN << setw(14) << pn.ngayNhap << setw(22) << pn.nhaCungCap << setw(8) << pn.maKho << setw(8) << pn.soLuongVT << setw(15) << pn.tongTien << endl;
}

void HienThiDayDuPN(StackPN s)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    InTieuDePN();
    NodePN *p = s.top;
    while (p != NULL)
    {
        In1PhieuNhap(p->data);
        p = p->next;
    }
}

void HienThiTheoKhoPN(StackPN s, string maKho)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    NodePN *p = s.top;
    int dem = 0;
    while (p != NULL)
    {
        if (p->data.maKho == maKho)
        {
            if (dem == 0)
            {
                cout << "Danh sach phieu nhap vao kho " << maKho << ":\n";
                InTieuDePN();
            }
            In1PhieuNhap(p->data);
            dem++;
        }
        p = p->next;
    }
    if (dem == 0)
    {
        cout << "Khong co phieu nhap nao vao kho " << maKho << endl;
    }
}

void SelectionSortPN(StackPN &s)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    NodePN *p = s.top;
    while (p != NULL)
    {
        NodePN *q = p->next;
        while (q != NULL)
        {
            if (p->data.tongTien > q->data.tongTien)
            {
                swap(p->data, q->data);
            }
            q = q->next;
        }
        p = p->next;
    }
    cout << "Ngan xep phieu nhap sau khi sap xep: \n";
    HienThiDayDuPN(s);
}

void TimKiemPN(StackPN s, string maTim)
{
    NodePN *p = s.top;
    while (p != NULL)
    {
        if (p->data.maPN == maTim)
        {
            InTieuDePN();
            In1PhieuNhap(p->data);
            return;
        }
        p = p->next;
    }
    cout << "Khong tim thay phieu nhap co ma: " << maTim << endl;
}

void DemSoPhieuTheoKho(StackPN s)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    NodePN *p = s.top;
    int demK1 = 0, demK2 = 0, demK3 = 0;
    while (p != NULL)
    {
        if (p->data.maKho == "K1")
            demK1++;
        else if (p->data.maKho == "K2")
            demK2++;
        else if (p->data.maKho == "K3")
            demK3++;
        p = p->next;
    }
    cout << "So phieu nhap vao kho K1: " << demK1 << endl;
    cout << "So phieu nhap vao kho K2: " << demK2 << endl;
    cout << "So phieu nhap vao kho K3: " << demK3 << endl;
}

void TongTienPhieuNhap(StackPN s)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    NodePN *p = s.top;
    double tongK1 = 0, tongK2 = 0, tongK3 = 0, tongTatCa = 0;
    while (p != NULL)
    {
        tongTatCa += p->data.tongTien;
        if (p->data.maKho == "K1")
            tongK1 += p->data.tongTien;
        else if (p->data.maKho == "K2")
            tongK2 += p->data.tongTien;
        else if (p->data.maKho == "K3")
            tongK3 += p->data.tongTien;
        p = p->next;
    }
    cout << fixed << setprecision(2);
    cout << "Tong tien phieu nhap kho K1: " << tongK1 << endl;
    cout << "Tong tien phieu nhap kho K2: " << tongK2 << endl;
    cout << "Tong tien phieu nhap kho K3: " << tongK3 << endl;
    cout << "Tong tien tat ca phieu nhap: " << tongTatCa << endl;
}

void PhieuNhapCaoNhat(StackPN s)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    NodePN *p = s.top;
    NodePN *maxNode = s.top;
    while (p != NULL)
    {
        if (p->data.tongTien > maxNode->data.tongTien)
        {
            maxNode = p;
        }
        p = p->next;
    }
    cout << "Phieu nhap co tong tien cao nhat: " << endl;
    InTieuDePN();
    In1PhieuNhap(maxNode->data);
}

void PhieuNhapNhoNhat(StackPN s)
{
    if (isEmptyPN(s))
    {
        cout << "Ngan xep phieu nhap rong \n";
        return;
    }
    NodePN *p = s.top;
    NodePN *minNode = s.top;
    while (p != NULL)
    {
        if (p->data.tongTien < minNode->data.tongTien)
        {
            minNode = p;
        }
        p = p->next;
    }
    cout << "Phieu nhap co tong tien nho nhat: " << endl;
    InTieuDePN();
    In1PhieuNhap(minNode->data);
}

// ==================== MENU STACK ====================
void menuVatTu(Stack &S)
{
    int choice;
    while (true)
    {
        cout << "\n================MENU VAT TU (STACK)================\n";
        cout << "1.Nhap danh sach vat tu (Push nhieu phan tu)\n";
        cout << "2.Hien danh sach vat tu trong ngan xep\n";
        cout << "3.Luu ngan xep vat tu ra file\n";
        cout << "4.Doc danh sach vat tu tu file vao ngan xep\n";
        cout << "5.Hien danh sach vat tu theo kho\n";
        cout << "6.Them 1 vat tu vao dinh ngan xep (Push)\n";
        cout << "7.Lay va xoa vat tu o dinh ngan xep (Pop)\n";
        cout << "8.Xem vat tu o dinh ngan xep (Peek/Top)\n";
        cout << "9.Thong ke so luong vat tu cua tung kho\n";
        cout << "10.Thong ke tong thanh tien cac vat tu theo kho\n";
        cout << "11.Vat tu co don gia cao nhat\n";
        cout << "12.Vat tu co thanh tien nho nhat\n";
        cout << "13.Sap xep ngan xep theo thanh tien\n";
        cout << "14.Tim thong tin vat tu theo ma\n";
        cout << "15.Dem so luong vat tu trong ngan xep\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Chon chuc nang: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            nhapDS(S);
            break;
        case 2:
            HienThiDayDu(S);
            break;
        case 3:
            LuuFile(S, "vatTu.txt");
            break;
        case 4:
            DocFile(S, "vatTu.txt");
            break;
        case 5:
        {
            string maK;
            cin.ignore();
            do
            {
                cout << "Ma kho (K1/K2/K3): ";
                getline(cin, maK);
            } while (maK != "K1" && maK != "K2" && maK != "K3");
            HienThiTheoKho(S, maK);
            break;
        }
        case 6:
        {
            cout << "---Nhap vat tu can Push--- \n";
            cin.ignore();
            QLVatTu vt = nhapVT();
            push(S, vt);
            cout << "Da them vao dinh ngan xep!\n";
            break;
        }
        case 7:
        {
            QLVatTu vt;
            if (pop(S, vt))
            {
                cout << "Da lay ra phan tu o dinh ngan xep:\n";
                InTieuDe();
                In1VatTu(vt);
            }
            else
            {
                cout << "Ngan xep rong, khong the Pop!\n";
            }
            break;
        }
        case 8:
        {
            QLVatTu vt;
            if (peek(S, vt))
            {
                cout << "Phan tu o dinh ngan xep:\n";
                InTieuDe();
                In1VatTu(vt);
            }
            else
            {
                cout << "Ngan xep rong!\n";
            }
            break;
        }
        case 9:
            DemSoLuongTheoKho(S);
            break;
        case 10:
            TongThanhTien(S);
            break;
        case 11:
            DonGiaCaoNhat(S);
            break;
        case 12:
            ThanhTienNhoNhat(S);
            break;
        case 13:
            SelectionSort(S);
            break;
        case 14:
        {
            string maTim;
            cout << "Nhap ma vat tu can tim: ";
            cin.ignore();
            getline(cin, maTim);
            TimKiem(S, maTim);
            break;
        }
        case 15:
        {
            int nut = demNut(S);
            cout << "So vat tu trong ngan xep: " << nut << endl;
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

void menuPhieuNhap(StackPN &SPN)
{
    int choice;
    while (true)
    {
        cout << "\n===============MENU PHIEU NHAP (STACK)===============\n";
        cout << "1.Nhap danh sach phieu nhap (Push nhieu phieu)\n";
        cout << "2.Hien danh sach phieu nhap trong ngan xep\n";
        cout << "3.Luu ngan xep phieu nhap ra file\n";
        cout << "4.Doc danh sach phieu nhap tu file vao ngan xep\n";
        cout << "5.Hien danh sach phieu nhap theo kho\n";
        cout << "6.Them 1 phieu nhap vao dinh ngan xep (Push)\n";
        cout << "7.Lay va xoa phieu nhap o dinh ngan xep (Pop)\n";
        cout << "8.Xem phieu nhap o dinh ngan xep (Peek/Top)\n";
        cout << "9.Thong ke so luong phieu nhap cua tung kho\n";
        cout << "10.Thong ke tong tien phieu nhap theo kho\n";
        cout << "11.Phieu nhap co tong tien cao nhat\n";
        cout << "12.Phieu nhap co tong tien nho nhat\n";
        cout << "13.Sap xep phieu nhap theo tong tien\n";
        cout << "14.Tim phieu nhap theo ma\n";
        cout << "15.Dem so phieu nhap trong ngan xep\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Chon chuc nang: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            nhapDSPN(SPN);
            break;
        case 2:
            HienThiDayDuPN(SPN);
            break;
        case 3:
            LuuFilePN(SPN, "phieuNhap.txt");
            break;
        case 4:
            DocFilePN(SPN, "phieuNhap.txt");
            break;
        case 5:
        {
            string maK;
            cin.ignore();
            do
            {
                cout << "Ma kho (K1/K2/K3): ";
                getline(cin, maK);
            } while (maK != "K1" && maK != "K2" && maK != "K3");
            HienThiTheoKhoPN(SPN, maK);
            break;
        }
        case 6:
        {
            cout << "---Nhap phieu nhap can Push--- \n";
            cin.ignore();
            PhieuNhap pn = nhap1PN();
            pushPN(SPN, pn);
            cout << "Da them vao dinh ngan xep phieu nhap!\n";
            break;
        }
        case 7:
        {
            PhieuNhap pn;
            if (popPN(SPN, pn))
            {
                cout << "Da lay ra phieu nhap o dinh ngan xep:\n";
                InTieuDePN();
                In1PhieuNhap(pn);
            }
            else
            {
                cout << "Ngan xep phieu nhap rong, khong the Pop!\n";
            }
            break;
        }
        case 8:
        {
            PhieuNhap pn;
            if (peekPN(SPN, pn))
            {
                cout << "Phieu nhap o dinh ngan xep:\n";
                InTieuDePN();
                In1PhieuNhap(pn);
            }
            else
            {
                cout << "Ngan xep phieu nhap rong!\n";
            }
            break;
        }
        case 9:
            DemSoPhieuTheoKho(SPN);
            break;
        case 10:
            TongTienPhieuNhap(SPN);
            break;
        case 11:
            PhieuNhapCaoNhat(SPN);
            break;
        case 12:
            PhieuNhapNhoNhat(SPN);
            break;
        case 13:
            SelectionSortPN(SPN);
            break;
        case 14:
        {
            string maTim;
            cout << "Nhap ma phieu nhap can tim: ";
            cin.ignore();
            getline(cin, maTim);
            TimKiemPN(SPN, maTim);
            break;
        }
        case 15:
        {
            int nut = demNutPN(SPN);
            cout << "So phieu nhap trong ngan xep: " << nut << endl;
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
    Stack S;
    StackPN SPN;
    khoiTao(S);
    khoiTaoPN(SPN);

    int choice;
    while (true)
    {
        cout << "\n================QUAN LY NHAP VAT TU (STACK)================\n";
        cout << "1. Quan ly Vat tu\n";
        cout << "2. Quan ly Phieu nhap\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "Chon doi tuong quan ly: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            menuVatTu(S);
            break;
        case 2:
            menuPhieuNhap(SPN);
            break;
        case 0:
            GPBoNho(S);
            GPBoNhoPN(SPN);
            return 0;
        default:
            cout << "Nhap lai \n";
            break;
        }
    }
}
