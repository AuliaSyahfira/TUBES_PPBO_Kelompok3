#ifndef TARIK_SALDO_H
#define TARIK_SALDO_H

#include "model.h"

void menuTarik(Rekening* rekening) {
    long long nominal;

    do {
        cout << endl << "Masukkan nominal tarik : Rp ";
        cin >> nominal;

        if (nominal < 50000) {
            cout << MERAH << "Tarik saldo minimal Rp 50.000!" << RESETS << endl;
        }
    } while (nominal < 50000);

    *dynamic_cast<Tabungan*>(rekening) - nominal;
}

#endif