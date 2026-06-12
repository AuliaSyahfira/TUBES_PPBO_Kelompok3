#include "model.h"
#include "registrasi_login.h"
#include "cek_saldo.h"
#include "setor_saldo.h"
#include "tarik_saldo.h"
#include "laporan_keuangan.h"
#include "cek_data_user.h"

int main() {
    vector<User> daftarUser;
    User* userAktif = nullptr;

    // Polymorphism
    Rekening* rekening = new Tabungan();

    int menuAwal;
    int pilih;

    muatData(daftarUser);

    do {
        cout << BIRU << endl << "=== SELAMAT DATANG DI ATM ===" << RESETS << endl;

        cout << "1. Registrasi Akun Baru" << endl;
        cout << "2. Login" << endl;
        cout << "3. Keluar Aplikasi" << endl;
        cout << "Pilih Menu (1-3): ";
        cin >> menuAwal;

        cout << BOLD << BIRU << "--------------------------------------------------------------------------------------------------" << RESETS << endl << endl;

        if (menuAwal == 1) {
            registrasi(daftarUser);
        } else if (menuAwal == 2) {
            if (login(daftarUser, userAktif, rekening)) {
                break;
            }
        } else if (menuAwal == 3) {
            cout << HIJAU << "Terima kasih. Program selesai." << RESETS << endl;
            delete rekening;
            return 0;
        } else {
            cout << MERAH << "Pilihan tidak valid!" << RESETS << endl;
        }
    } while (userAktif == nullptr || !userAktif->getStatusLogin());

    // ==========================
    // MENU ATM
    // ==========================

    do {
        cout << MAGENTA << "\n=== MENU ATM ===" << RESETS << endl;

        cout << "1. Cek Saldo" << endl;
        cout << "2. Setor Tunai" << endl;
        cout << "3. Tarik Tunai" << endl;
        cout << "4. Laporan Keuangan" << endl;
        cout << "5. Cek Data User" << endl;
        cout << "6. Keluar" << endl;
        cout << KUNING << "Pilih Menu : " << RESETS;
        cin >> pilih;

        switch (pilih) {
        case 1:
            menuCekSaldo(rekening);
            break;

        case 2:
            menuSetor(rekening);
            break;

        case 3:
            menuTarik(rekening);
            break;

        case 4:
            menuLaporan(rekening, userAktif);
            break;

        case 5:
            menuDataUser(userAktif);
            break;

        case 6:
            userAktif->setSaldoTersimpan(rekening->getSaldo());
            simpanData(daftarUser);
            dynamic_cast<Tabungan*>(rekening)->simpanLaporan(*userAktif);
            cout << HIJAU << "Data tersimpan. Terima kasih telah menggunakan ATM ini!" << RESETS << endl;
            break;

        default:
            cout << MERAH << "Menu tidak tersedia!" << RESETS << endl;
        }

    } while (pilih != 6);

    delete rekening;

    return 0;
}