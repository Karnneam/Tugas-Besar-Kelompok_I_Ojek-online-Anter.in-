#include "../../header/penumpang.h"

bool isEmpty(ListPenumpang LP){
    return LP.first == nullptr;
}

void CreateList(ListPenumpang &LP){
    LP.first = nullptr;
}

addressP createElemen(infotypeP x){
    addressP P = new elmPenumpang;
    P->info = x;
    P->next = nullptr;
    return P;
}

void dealokasi(addressP &P){
    delete P;
    P = nullptr;
}

addressP findElm(ListPenumpang LP, string idPenumpang){
    addressP P = LP.first;
    while (P != nullptr && P->info.idPenumpang != idPenumpang){
        P = P->next;
    }
    return P;
}

void insertFirst(ListPenumpang &LP, addressP P){
    if (P == nullptr){
        return;
    }
    P->next = LP.first;
    LP.first = P;
}

void insertAfter(ListPenumpang &LP, addressP Prec, addressP P){
    if (Prec == nullptr || P == nullptr){
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(ListPenumpang &LP, addressP P){
    if (P == nullptr){
        return;
    }
    if (isEmpty(LP)){
        insertFirst(LP, P);
    } else {
        addressP Q = LP.first;
        while (Q->next != nullptr){
            Q = Q->next;
        }
        Q->next = P;
        P->next = nullptr;
    }
}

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
