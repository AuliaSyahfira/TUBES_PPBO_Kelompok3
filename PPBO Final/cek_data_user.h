#ifndef CEK_DATA_USER_H
#define CEK_DATA_USER_H

#include "model.h"

void menuDataUser(User* userAktif) {
    char pilihan;

    cout << endl << KUNING << "Tampilkan PIN asli Anda? (y/n): " << RESETS;
    cin >> pilihan;

    if (pilihan == 'y' || pilihan == 'Y') {
        userAktif->tampilData(true);
    } else {
        userAktif->tampilData();
    }
}

#endif