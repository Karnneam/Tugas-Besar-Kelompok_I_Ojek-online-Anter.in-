#include "../../header/penumpang.h"

void deleteAfter(ListPenumpang &LP, addressP Prec, addressP &P){
    if (Prec == nullptr || Prec->next == nullptr){
        P = nullptr;
        return;
    }
    P = Prec->next;
    Prec->next = P->next;
    P->next = nullptr;
}

/* ---------- Tampil dan input ---------- */

void printInfo(ListPenumpang LP){
    if (isEmpty(LP)){
        cout << "(belum ada data penumpang)\n";
        return;
    }
    addressP P = LP.first;
    int no = 1;
    while (P != nullptr){
        cout << no << ". [" << P->info.idPenumpang << "] " << P->info.nama
             << " | Telp: " << P->info.noTelepon << "\n";
        P = P->next;
        no++;
    }
}

void inputData(infotypeP &data){
    data.idPenumpang = bacaTeks("ID penumpang  : ");
    data.nama        = bacaTeks("Nama          : ");
    data.noTelepon   = bacaTeks("No. telepon   : ");
}
