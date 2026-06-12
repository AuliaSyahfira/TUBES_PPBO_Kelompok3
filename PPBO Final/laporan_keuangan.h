#ifndef LAPORAN_KEUANGAN_H
#define LAPORAN_KEUANGAN_H

#include "model.h"

// ==========================================
// IMPLEMENTASI METHOD TABUNGAN
// ==========================================

void Tabungan::tampilLaporan(string nim) {
    cout << CYAN << endl << "=== LAPORAN KEUANGAN ===" << RESETS << endl;
    cout << KUNING << endl << "[ RIWAYAT TRANSAKSI SEBELUMNYA ]" << RESETS << endl;

    ifstream fileLama("laporanTeller_" + nim + ".txt");

    if (fileLama.is_open()) {
        string baris;

        while (getline(fileLama, baris)) {
            cout << baris << endl;
        }

        fileLama.close();
    } else {
        cout << "- Belum ada riwayat transaksi di sesi sebelumnya." << endl;
    }

    cout << KUNING << endl << "[ TRANSAKSI SESI SAAT INI ]" << RESETS << endl;

    if (daftarSetor.empty() && daftarTarik.empty()) {
        cout << "- Belum ada transaksi baru di sesi ini." << endl;
    } else {
        for (size_t i = 0; i < daftarSetor.size(); i++) {
            cout << "Setoran    : " << formatRupiah(daftarSetor[i].nominal) << " (Waktu: " << daftarSetor[i].waktu << ")" << endl;
        }

        for (size_t i = 0; i < daftarTarik.size(); i++) {
            cout << "Penarikan  : " << formatRupiah(daftarTarik[i].nominal) << " (Waktu: " << daftarTarik[i].waktu << ")" << endl;
        }
    }

    cout << BOLD << "--------------------------------------------------" << RESETS << endl;
    cout << "Saldo Akhir : " << formatRupiah(saldo) << endl;
    cout << "==================================================" << endl << endl;
    cout << BOLD << "--------------------------------------------------------------------------------------------------" << RESETS << endl << endl;
}

void Tabungan::simpanLaporan(User& user) {
    ofstream acc("laporanAcc.txt");

    if (acc.is_open()) {
        acc << "Nama : " << user.getNama() << endl;
        acc << "NIM : " << user.getNim() << endl;
        acc << "Saldo terakhir : " << formatRupiah(saldo) << endl;
        acc.close();
    }

    string namaFileTeller = "laporanTeller_" + user.getNim() + ".txt";

    ofstream teller(namaFileTeller, ios::app);

    if (teller.is_open()) {
        if (!daftarSetor.empty() || !daftarTarik.empty()) {
            teller << endl << "=== SESI TRANSAKSI: " << waktuSekarang() << " ===" << endl;

            for (size_t i = 0; i < daftarSetor.size(); i++) {
                teller << "Setoran    : " << formatRupiah(daftarSetor[i].nominal) << " | Waktu: " << daftarSetor[i].waktu << endl;
            }

            for (const Transaksi& t : daftarTarik) {
                teller << "Penarikan  : " << formatRupiah(t.nominal) << " | Waktu: " << t.waktu << endl;
            }
        }
        teller.close();
    }
}

// ==========================================
// MENU LAPORAN
// ==========================================

void menuLaporan(Rekening* rekening, User* userAktif) {
    dynamic_cast<Tabungan*>(rekening) ->tampilLaporan(userAktif->getNim());
}

#endif