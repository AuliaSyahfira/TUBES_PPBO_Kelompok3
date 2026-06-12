#ifndef SETOR_SALDO_H
#define SETOR_SALDO_H

#include "model.h"

void menuSetor(Rekening* rekening) {
    long long nominal;

    do {
        cout << endl << "Masukkan nominal setor : Rp ";
        cin >> nominal;

        if (rekening->getSaldo() == 0 && nominal < 100000) {
            cout << MERAH << "Setoran pertama minimal Rp 100.000!" << RESETS << endl;
        } else if (nominal <= 1000) {
            cout << MERAH << "Setor minimal Rp 1.000!" << RESETS << endl;
        } else {
            *dynamic_cast<Tabungan*>(rekening) + nominal;
            break;
        }

    } while (true);
}

#endif