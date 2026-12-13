#include "../../header/penumpang.h"

addressP findElm(ListPenumpang LP, string idPenumpang){
    addressP P = LP.first;
    while (P != nullptr && P->info.idPenumpang != idPenumpang){
        P = P->next;
    }
    return P;
}

void deleteFirst(ListPenumpang &LP, addressP &P){
    P = LP.first;
    if (P != nullptr){
        LP.first = P->next;
        P->next= nullptr;
    }
}

void deleteLast(ListPenumpang &LP, addressP &P){
    if (isEmpty(LP)){
        P = nullptr;
    } else if (LP.first->next==nullptr){
        deleteFirst(LP, P);
    } else {
        addressP Q = LP.first;
        while (Q->next->next != nullptr){
            Q = Q->next;
        }
        P = Q->next;
        Q->next =nullptr;
    }
}

void deleteAfter(ListPenumpang &LP, addressP Prec, addressP &P){
    if (Prec == nullptr || Prec->next== nullptr){
        P = nullptr;
    } else {
        P = Prec->next;
        Prec->next= P->next;
        P->next = nullptr;
    }
}

void showInfo(ListPenumpang LP){
    if (isEmpty(LP)){
        cout << "(belum ada data penumpang)\n";
    } else {
        addressP P = LP.first;
        int no = 1;
        while (P != nullptr){
            cout << no << ". [" << P->info.idPenumpang << "] " << P->info.nama
                 << " | Telp: " << P->info.noTelepon << "\n";
            P = P->next;
            no++;
        }
    }
}

void inputData(infotypeP &data){
    cout << "ID penumpang  : ";
    cin >> data.idPenumpang;
    cout << "Nama          : ";
    cin >> data.nama;
    cout << "No. telepon   : ";
    cin >> data.noTelepon;
}

void inputData(ListPenumpang LP, infotypeP &data){
    cout << "ID penumpang  : ";
    cin >> data.idPenumpang;
    while (findElm(LP, data.idPenumpang) != nullptr){
        cout << "ID penumpang sudah ada, tulis ID yang lainnya.\n";
        cout << "ID penumpang  : ";
        cin >> data.idPenumpang;
    }
    cout << "Nama          : ";
    cin >> data.nama;
    cout << "No. telepon   : ";
    cin >> data.noTelepon;
}
