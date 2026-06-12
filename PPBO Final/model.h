#ifndef MODEL_H
#define MODEL_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

#define HIJAU   "\033[92m"
#define KUNING  "\033[93m"
#define MERAH   "\033[91m"
#define CYAN    "\033[96m"
#define BIRU    "\033[94m"
#define MAGENTA "\033[95m"
#define ABU     "\033[90m"

#define RESETS "\033[0m"
#define BOLD   "\033[1m"

// ==========================================
// HELPER
// ==========================================

string formatRupiah(long long angka) {
    string s = to_string(angka);
    int pos = s.length() - 3;

    while (pos > 0) {
        s.insert(pos, ".");
        pos -= 3;
    }
    return "Rp " + s;
}

string waktuSekarang() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", ltm);
    return string(buffer);
}

struct Transaksi {
    long long nominal;
    string waktu;
};

// ==========================================
// CLASS USER
// ==========================================

class User {
private:
    string nama;
    string nim;
    string pin;
    bool isLoggedIn;
    long long saldoTersimpan;

public:
    User() {
        nama = "";
        nim = "";
        pin = "";
        isLoggedIn = false;
        saldoTersimpan = 0;
    }

    User(string nama, string nim, string pin, long long saldo = 0) {
        this->nama = nama;
        this->nim = nim;
        this->pin = pin;
        this->isLoggedIn = false;
        this->saldoTersimpan = saldo;
    }

    ~User() {}

    void setLoginStatus(bool status) {
        isLoggedIn = status;
    }

    string getNama() {
        return nama;
    }

    string getNim() {
        return nim;
    }

    string getPin() {
        return pin;
    }

    bool getStatusLogin() {
        return isLoggedIn;
    }

    long long getSaldoTersimpan() {
        return saldoTersimpan;
    }

    void setSaldoTersimpan(long long s) {
        saldoTersimpan = s;
    }

    // Overloading Method

    void tampilData() {
        cout << CYAN << endl << "=== DATA USER ===" << RESETS << endl;

        cout << "Nama : " << nama << endl;
        cout << "NIM  : " << nim << endl;
        cout << "PIN  : ******" << endl;

        cout << BOLD << "--------------------------------------------------------------------------------------------------" << RESETS << endl << endl;
    }

    void tampilData(bool tampilkanPin) {
        cout << CYAN << endl << "=== DATA USER ===" << RESETS << endl;

        cout << "Nama : " << nama << endl;
        cout << "NIM  : " << nim << endl;
        cout << "PIN  : " << pin << endl;

        cout << BOLD << "--------------------------------------------------------------------------------------------------" << RESETS << endl << endl;
    }
};

// ==========================================
// FILE HANDLING
// ==========================================

void muatData(vector<User>& daftarUser) {

    ifstream file("database_atm.txt");

    if (!file.is_open()) return;

    string baris;

    while (getline(file, baris)) {
        if (baris.empty()) continue;

        string nim;
        string pin;
        string nama;
        string strSaldo;

        size_t pos1 = baris.find('|');
        size_t pos2 = baris.find('|', pos1 + 1);
        size_t pos3 = baris.find('|', pos2 + 1);

        if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
            nim = baris.substr(0, pos1);

            pin = baris.substr(pos1 + 1, pos2 - pos1 - 1);
            nama = baris.substr(pos2 + 1, pos3 - pos2 - 1);
            strSaldo = baris.substr(pos3 + 1);

            long long saldo = 0;

            try {
                saldo = stoll(strSaldo);
            } catch (...) {}

            daftarUser.push_back(User(nama, nim, pin, saldo));
        }
    }
    file.close();
}

void simpanData(vector<User>& daftarUser) {

    ofstream file("database_atm.txt");

    for (size_t i = 0; i < daftarUser.size(); i++) {
        file << daftarUser[i].getNim() << "|" << daftarUser[i].getPin() << "|" << daftarUser[i].getNama() << "|" << daftarUser[i].getSaldoTersimpan() << "\n";
    }

    file.close();
}

// ==========================================
// ABSTRACT CLASS REKENING
// ==========================================

class Rekening {

protected:
    long long saldo;

public:

    Rekening() {
        saldo = 0;
    }

    virtual void cekSaldo() = 0;
    virtual void setor(long long nominal) = 0;
    virtual void tarik(long long nominal) = 0;

    virtual ~Rekening() {}

    virtual void setSaldo(long long s) {
        saldo = s;
    }

    long long getSaldo() {
        return saldo;
    }
};

// ==========================================
// TABUNGAN
// ==========================================

class Tabungan : public Rekening {

private:
    const long long LIMIT_TARIK = 5000000;
    const long long MINIMAL_SALDO = 50000;

public:
    vector<Transaksi> daftarSetor;
    vector<Transaksi> daftarTarik;

    Tabungan() {
        saldo = 0;
    }

    void cekSaldo() override {

        cout << CYAN << endl << "=== CEK SALDO ===" << RESETS << endl;
        cout << "Saldo Anda : " << formatRupiah(saldo) << endl;
        cout << BOLD << "--------------------------------------------------------------------------------------------------" << RESETS << endl << endl;

    }

    void setor(long long nominal) override {

        saldo += nominal;

        daftarSetor.push_back({nominal, waktuSekarang()});

        cout << endl << HIJAU << "Setor berhasil!" << RESETS << endl;
        cout << "Tanggal       : " << waktuSekarang() << endl;
        cout << "Nominal       : " << formatRupiah(nominal) << endl;
        cout << "Saldo sekarang: " << formatRupiah(saldo) << endl << endl;
    }

    void tarik(long long nominal) override {

        if (nominal > LIMIT_TARIK) {

            cout << MERAH << endl << "[GAGAL] Batas tarikan per transaksi maksimal " << formatRupiah(LIMIT_TARIK) << RESETS << endl;
            return;
        }

        if (saldo - nominal < MINIMAL_SALDO) {

            long long maksTarik = saldo - MINIMAL_SALDO;

            if (maksTarik < 0) maksTarik = 0;

            cout << MERAH << endl << "[GAGAL] Saldo mengendap minimal harus " << formatRupiah(MINIMAL_SALDO) << RESETS << endl;
            cout << "Uang maksimal yang bisa ditarik saat ini: " << formatRupiah(maksTarik) << endl;
            return;
        }

        saldo -= nominal;

        daftarTarik.push_back({ nominal, waktuSekarang()});
        cout << HIJAU << endl << "Tarik tunai berhasil!" << RESETS << endl;
    }

    // Operator Overloading

    void operator+(long long nominal) {
        setor(nominal);
    }

    void operator-(long long nominal) {
        tarik(nominal);
    }

    // ==========================
    // LAPORAN
    // ==========================

    void tampilLaporan(string nim);

    void simpanLaporan(User& user);
};

#endif