#ifndef REGISTRASI_LOGIN_H
#define REGISTRASI_LOGIN_H

#include "model.h"

// ==========================
// REGISTRASI
// ==========================

void registrasi(vector<User>& daftarUser) {
    string namaReg;
    string nimReg;
    string pinReg;

    cout << CYAN << endl << "--- REGISTRASI ---" << RESETS << endl;
    cout << ABU << "Masukkan No. Rekening (NIM) : " << RESETS;

    cin.ignore();
    getline(cin, nimReg);

    bool sudahAda = false;

    for (size_t i = 0; i < daftarUser.size(); i++) {
        if (daftarUser[i].getNim() == nimReg) {
            sudahAda = true;
            break;
        }
    }

    if (sudahAda) {
        cout << MERAH << "NIM sudah terdaftar! Silakan langsung login." << RESETS << endl;
        return;
    }

    cout << ABU << "Masukkan Nama               : " << RESETS;
    getline(cin, namaReg);

    while (true) {
        cout << ABU << "Buat PIN (6 Angka)          : " << RESETS;
        getline(cin, pinReg);
        if (pinReg.length() == 6) break;

        cout << MERAH << "PIN harus tepat 6 digit angka!" << RESETS << endl << endl;
    }

    daftarUser.push_back(User(namaReg, nimReg, pinReg, 0));
    simpanData(daftarUser);
    cout << BOLD << KUNING << endl << "Registrasi Berhasil! Silakan Login." << RESETS << endl << endl;
}

// ==========================
// LOGIN
// ==========================

bool login(vector<User>& daftarUser, User*& userAktif, Rekening* rekening) {
    string inputNim;
    string inputPin;

    cout << CYAN << "\n--- LOGIN ---" << RESETS << endl;
    cout << "Masukkan NIM : ";
    cin.ignore();
    getline(cin, inputNim);

    cout << "Masukkan PIN : ";
    getline(cin, inputPin);

    bool loginSukses = false;
    bool nimDitemukan = false;

    for (size_t i = 0; i < daftarUser.size(); i++) {
        if (daftarUser[i].getNim() == inputNim) {
            nimDitemukan = true;
            if (daftarUser[i].getPin() == inputPin) {
                daftarUser[i].setLoginStatus(true);
                userAktif = &daftarUser[i];
                loginSukses = true;
            }
            break;
        }
    }

    if (loginSukses) {
        cout << CYAN << endl << "Login Berhasil! Selamat Datang, " << userAktif->getNama() << "." << RESETS << endl;
        rekening->setSaldo(userAktif->getSaldoTersimpan());
        return true;
    }

    if (!nimDitemukan) {
        cout << MERAH << "Akun tidak ditemukan. Silakan registrasi dulu." << RESETS << endl;
    } else {
        cout << MERAH << "PIN Salah!" << RESETS << endl;
    }
    return false;
}

#endif