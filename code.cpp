#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <algorithm>

using namespace std;

string toLowerCase(string s)
{
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}
string removeAll(string s, char substr)
{
    s.erase(remove(s.begin(), s.end(), substr), s.end());
    return s;
}
string sumStrInt(string num, int k)
{
    int n = stoi(num);
    n += k;
    return to_string(n);
}
vector<string> split(string Dong_thongTin, char Dau_Hieu = '|')
{
    vector<string> KQ;
    string tam;
    for (auto i : Dong_thongTin)
    {
        if (i == Dau_Hieu)
        {
            KQ.push_back(tam);
            tam = "";
        }
        else
        {
            tam += i;
        }
    }
    KQ.push_back(tam);
    for (auto &i : KQ)
    {
        bool Bat_Dau = true;
        bool Ket_Thuc = true;
        int a = 0;
        int b = i.size();
        while (a < b && Bat_Dau)
        {
            if (i[a] != ' ')
            {
                Bat_Dau = false;
            }
            else
            {
                a++;
            }
        }
        while (b > a && Ket_Thuc)
        {
            if (i[b - 1] != ' ')
            {
                Ket_Thuc = false;
            }
            else
            {
                b--;
            }
        }
        i = i.substr(a, b - a);
    }
    return KQ;
}

class SinhVien
{
private:
    string hoten, ngaysinh, msv, quequan, tk, mk, gpa;

public:
    SinhVien(string hoten = "", string ngaysinh = "", string quequan = "",
             string msv = "", string gpa = "", string tk = "", string mk = "")
        : hoten(hoten), ngaysinh(ngaysinh), quequan(quequan), msv(msv), gpa(gpa), tk(tk), mk(mk) {}
    void Set_ten(string hoten) { this->hoten = hoten; };
    void Set_ngay_sinh(string ngaysinh) { this->ngaysinh = ngaysinh; };
    void Set_que_quan(string quequan) { this->quequan = quequan; };
    void Set_msv(string msv) { this->msv = msv; };
    void Set_gpa(string gpa) { this->gpa = gpa; };
    void Set_tk(string tk) { this->tk = tk; };
    void Set_mk(string mk) { this->mk = mk; };

    string Get_ten() { return hoten; };
    string Get_ngay_sinh() { return ngaysinh; };
    string Get_que_quan() { return quequan; };
    string Get_msv() { return msv; };
    string Get_gpa() { return gpa; };
    string Get_tk() { return tk; };
    string Get_mk() { return mk; };
};

class Xu_ly_file
{
private:
    ifstream file_vao;
    ofstream file_ra;

public:
    vector<SinhVien> Doc_file(string tenfile_in);
    void Luu_file(string tenfile_out, vector<SinhVien> &ds);
    void Luu_file(string tenfile_out, SinhVien &sv);
};

vector<SinhVien> Xu_ly_file::Doc_file(string tenfile_in)
{
    file_vao.open(tenfile_in);
    vector<SinhVien> ds;
    string line;
    while (getline(file_vao, line))
    {

        if (line.find_first_not_of(" \t\r\n") == string::npos)
            break;

        vector<string> p = split(line, '|');
        string hoten = p[0];
        string ngaysinh = p[1];
        string quequan = p[2];
        string msv = p[3];
        string gpa = p[4];
        string tk = p[5];
        string mk = p[6];

        SinhVien sv(hoten, ngaysinh, quequan, msv, gpa, tk, mk);
        ds.push_back(sv);
    }
    file_vao.close();
    return ds;
}

void Xu_ly_file::Luu_file(string tenfile_out, vector<SinhVien> &ds)
{
    ofstream file(tenfile_out, ios::trunc);
    for (auto &sv : ds)
    {
        file << sv.Get_ten() << " | " << sv.Get_ngay_sinh() << " | " << sv.Get_que_quan() << " | " << sv.Get_msv() << " | " << sv.Get_gpa() << " | " << sv.Get_tk() << " | " << sv.Get_mk() << "\n";
    }
    file.close();
}
void Xu_ly_file::Luu_file(string tenfile_out, SinhVien &sv)
{
    ofstream file(tenfile_out, ios::app);
    file << sv.Get_ten() << " | " << sv.Get_ngay_sinh() << " | " << sv.Get_que_quan() << " | " << sv.Get_msv() << " | " << sv.Get_gpa() << " | " << sv.Get_tk() << " | " << sv.Get_mk() << "\n";
    file.close();
}

class QuanLy
{
public:
    static void Nhap_thong_tin(SinhVien &sv);
    static void Them_sv(Xu_ly_file &xuly, string ten_fileout, vector<SinhVien> &ds, string &msv_truoc_do);
    static void Sua_thong_tin(Xu_ly_file &xuly, string ten_fileout, vector<SinhVien> &ds);
    static void Xuat_tat_ca_thong_tin_sv(Xu_ly_file &xuly, string tenfilein, vector<SinhVien> &ds);
    static void Tim_in_sv(Xu_ly_file &xuly, string tenfilein, vector<SinhVien> &ds);
    static void Xoa_sv(Xu_ly_file &xuly, string tenfileout, vector<SinhVien> &ds);
    static void Nhap_hoten(SinhVien &sv);
    static void Nhap_ngaysinh(SinhVien &sv);
    static void Nhap_quequan(SinhVien &sv);
    static void Nhap_tk(SinhVien &sv);
    static void Nhap_mk(SinhVien &sv);
    static void Tao_tk_mac_dinh(SinhVien &sv);
    static bool Kiem_tra_ma_sv(string msv, vector<SinhVien> &ds);
};

void QuanLy::Nhap_hoten(SinhVien &sv)
{
    string hoten;
    cout << "Nhap ho ten sinh vien: ";
    getline(cin, hoten);
    sv.Set_ten(hoten);
}

void QuanLy::Nhap_ngaysinh(SinhVien &sv)
{
    string ngaysinh;
    cout << "Nhap ngay sinh (dd/mm/yyyy): ";
    getline(cin, ngaysinh);
    sv.Set_ngay_sinh(ngaysinh);
}

void QuanLy::Nhap_quequan(SinhVien &sv)
{
    string quequan;
    cout << "Nhap que quan: ";
    getline(cin, quequan);
    sv.Set_que_quan(quequan);
}

void QuanLy::Nhap_tk(SinhVien &sv)
{
    string tk;
    cout << "Nhap tai khoan: ";
    getline(cin, tk);
    sv.Set_tk(tk);
}

void QuanLy::Nhap_mk(SinhVien &sv)
{
    string mk;
    cout << "Nhap mat khau: ";
    getline(cin, mk);
    sv.Set_mk(mk);
}

void QuanLy::Nhap_thong_tin(SinhVien &sv)
{
    string hoten, ngaysinh, quequan, msv, gpa, tk, mk;
    cout << "Nhap ho va ten: ";
    getline(cin, hoten);
    sv.Set_ten(hoten);

    cout << "Nhap ngay sinh (dd/mm/yyyy): ";
    getline(cin, ngaysinh);
    sv.Set_ngay_sinh(ngaysinh);

    cout << "Nhap que quan: ";
    getline(cin, quequan);
    sv.Set_que_quan(quequan);

    cout << "Nhap GPA: ";
    getline(cin, gpa);
    sv.Set_gpa(gpa);
}

void QuanLy::Them_sv(Xu_ly_file &xuly, string ten_fileout, vector<SinhVien> &ds, string &msv_truoc_do)
{
    SinhVien x;
    string msv_moi = sumStrInt(msv_truoc_do, 1);
    while (Kiem_tra_ma_sv(msv_moi, ds))
    {
        msv_moi = sumStrInt(msv_moi, 1);
    }
    x.Set_msv(msv_moi);
    QuanLy::Nhap_thong_tin(x);
    QuanLy::Tao_tk_mac_dinh(x);
    ds.push_back(x);
    xuly.Luu_file(ten_fileout, x);
    cout << "Da them sinh vien thanh cong!\nMa sinh vien moi la: " << msv_moi << endl;
    msv_truoc_do = msv_moi;
}

void QuanLy::Sua_thong_tin(Xu_ly_file &xuly, string ten_fileout, vector<SinhVien> &ds)
{
    string ma_sv_muon_sua;
    SinhVien *sinh_vien_muon_sua = nullptr;
    int chon;
    cout << "Nhap ma sinh vien muon sua: ";
    cin >> ma_sv_muon_sua;
    cin.ignore();
    for (auto &sv : ds)
    {
        if (sv.Get_msv() == ma_sv_muon_sua)
        {
            sinh_vien_muon_sua = &sv;
            break;
        }
    }
    if (sinh_vien_muon_sua == nullptr)
    {
        cout << "Khong tim thay sinh vien!\n";
        return;
    };
    cout << "\n===== MENU chuc nang sua =====\n";
    cout << "0. Thoat chuc nang sua\n";
    cout << "1. Sua tat ca thong tin sinh vien\n";
    cout << "2. Sua ho va ten\n";
    cout << "3. Sua ngay sinh\n";
    cout << "4. Sua que quan\n";
    cout << "5. Sua mat khau\n";
    cout << "6. Sua tai khoan\n";
    cout << "Nhap lua chon: ";
    while (true)
    {
        cin >> chon;
        cin.ignore();
        if (chon == 0)
        {
            return;
        }
        else if (chon == 1)
        {
            QuanLy::Nhap_thong_tin(*sinh_vien_muon_sua);
            xuly.Luu_file(ten_fileout, ds);
            cout << "Sua thong tin thanh cong!\n";
            cout << "Nhap lua chon: ";
        }
        else if (chon == 2)
        {
            QuanLy::Nhap_hoten(*sinh_vien_muon_sua);
            xuly.Luu_file(ten_fileout, ds);
            cout << "Sua thong tin thanh cong!\n";
            cout << "Nhap lua chon: ";
        }
        else if (chon == 3)
        {
            QuanLy::Nhap_ngaysinh(*sinh_vien_muon_sua);
            xuly.Luu_file(ten_fileout, ds);
        }
        else if (chon == 4)
        {
            QuanLy::Nhap_quequan(*sinh_vien_muon_sua);
            xuly.Luu_file(ten_fileout, ds);
            cout << "Sua thong tin thanh cong!\n";
            cout << "Nhap lua chon: ";
        }
        else if (chon == 5)
        {
            QuanLy::Nhap_mk(*sinh_vien_muon_sua);
            xuly.Luu_file(ten_fileout, ds);
            cout << "Sua thong tin thanh cong!\n";
            cout << "Nhap lua chon: ";
        }
        else if (chon == 6)
        {
            QuanLy::Nhap_tk(*sinh_vien_muon_sua);
            xuly.Luu_file(ten_fileout, ds);
            cout << "Sua thong tin thanh cong!\n";
            cout << "Nhap lua chon: ";
        }
    }
}

void QuanLy::Xuat_tat_ca_thong_tin_sv(Xu_ly_file &xuly, string tenfilein, vector<SinhVien> &ds)
{
    for (auto sv : ds)
    {
        cout << sv.Get_ten() << " | " << sv.Get_ngay_sinh() << " | " << sv.Get_que_quan() << " | " << sv.Get_msv() << " | " << sv.Get_gpa() << " | " << sv.Get_tk() << " | " << sv.Get_mk() << endl;
    }
}

void QuanLy::Tim_in_sv(Xu_ly_file &xuly, string tenfilein, vector<SinhVien> &ds)
{
    string ma_sv_muon_tim;
    cout << "Nhap ma sinh vien can dua thong tin: ";
    cin >> ma_sv_muon_tim;
    bool tim = false;
    for (auto &sv : ds)
    {
        if (sv.Get_msv() == ma_sv_muon_tim)
        {
            tim = true;
            cout << "Thong tin cua sinh vien " << sv.Get_msv() << ": ";
            cout << sv.Get_ten() << " | " << sv.Get_ngay_sinh() << " | " << sv.Get_que_quan() << " | " << sv.Get_msv() << " | " << sv.Get_gpa() << " | " << sv.Get_tk() << " | " << sv.Get_mk() << endl;
        }
    }
    if (!tim)
    {
        cout << "Khong tim thay sinh vien!" << endl;
    }
}

void QuanLy::Xoa_sv(Xu_ly_file &xuly, string tenfileout, vector<SinhVien> &ds)
{
    string ma_sv_can_xoa;
    cout << "Nhap ma sinh vien can xoa: ";
    cin >> ma_sv_can_xoa;
    cin.ignore();
    bool tim = false;
    for (int i = 0; i < ds.size(); i++)
    {
        if (ds[i].Get_msv() == ma_sv_can_xoa)
        {
            tim = true;
            ds.erase(ds.begin() + i);
            break;
        }
    }
    if (tim)
    {
        xuly.Luu_file(tenfileout, ds);
    }
    else
    {
        cout << "Khong tim thay sinh vien muon xoa!\n";
    }
}

void QuanLy::Tao_tk_mac_dinh(SinhVien &sv)
{
    string ten = removeAll(toLowerCase(sv.Get_ten()), ' ');
    string msv = sv.Get_msv();
    string email = ten + msv + "@haui.edu.vn";
    sv.Set_tk(email);
    string mk = removeAll(sv.Get_ngay_sinh(), '/') + msv;
    sv.Set_mk(mk);
}

bool QuanLy::Kiem_tra_ma_sv(string msv, vector<SinhVien> &ds)
{
    for (auto &sv : ds)
    {
        if (sv.Get_msv() == msv)
        {
            return true;
        }
    }
    return false;
}

int main()
{
    cout << "===== CHUONG TRINH QUAN LY SINH VIEN =====\n"
         << "Hoc phan: Nhap mon ky thuat\nDuoc thuc hien boi: Nhom 1" << endl;

    int chon;
    Xu_ly_file xuly;
    const string fileName = "SinhVien.txt";
    vector<SinhVien> ds = xuly.Doc_file(fileName);
    string msv_truoc_do = "20250000";

    while (true)
    {
        if (ds.size() > 0)
        {
            msv_truoc_do = ds.back().Get_msv();
        };
        cout << "\n===== MENU =====\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "1. Them sinh vien\n";
        cout << "2. Sua thong tin sinh vien\n";
        cout << "3. Xuat thong tin tat ca sinh vien\n";
        cout << "4. Tim thong tin cua sinh ven!\n";
        cout << "5. Xoa Sinh Vien\n";
        cout << "Nhap lua chon: ";
        cin >> chon;
        cin.ignore();
        if (chon == 1)
        {
            QuanLy::Them_sv(xuly, fileName, ds, msv_truoc_do);
        }
        else if (chon == 2)
        {
            QuanLy::Sua_thong_tin(xuly, fileName, ds);
        }
        else if (chon == 3)
        {
            QuanLy::Xuat_tat_ca_thong_tin_sv(xuly, fileName, ds);
        }
        else if (chon == 4)
        {
            QuanLy::Tim_in_sv(xuly, fileName, ds);
        }
        else if (chon == 5)
        {
            QuanLy::Xoa_sv(xuly, fileName, ds);
        }
        else
        {
            break;
        }
    }
    return 0;
}