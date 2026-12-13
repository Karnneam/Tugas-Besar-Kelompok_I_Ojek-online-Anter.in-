#include "../../header/layanan.h"

addressHL findElm(ListHubunganLayanan LHL, string idPenumpang){
    addressHL P = LHL.first;
    while (P != nullptr && (P->child == nullptr || P->child->info.idPenumpang != idPenumpang)){
        P=P->next;
    }
    return P;
}

void deleteFirst(ListHubunganLayanan &LHL, addressHL &P){
    P = LHL.first;
    if (P != nullptr){
        LHL.first = P->next;
        P->next = nullptr;
    }
}

void deleteLast(ListHubunganLayanan &LHL, addressHL &P){
    if (isEmpty(LHL)){
        P = nullptr;
    }
    else if (LHL.first->next == nullptr){
        deleteFirst(LHL, P);
    } else {
        addressHL Q = LHL.first;
        while (Q->next->next != nullptr){
            Q = Q->next;
        }
        P = Q->next;
        Q->next = nullptr;
    }
}

void deleteAfter(ListHubunganLayanan &LHL, addressHL Prec, addressHL &P){
    if (Prec == nullptr || Prec->next == nullptr){
        P = nullptr;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = nullptr;
    }
}

void showInfo(ListHubunganLayanan LHL){
    if (isEmpty(LHL)){
        cout << "    (belum ada penumpang yang dilayani)\n";
    } else {
        addressHL P = LHL.first;
        while (P != nullptr){
            if (P->child != nullptr){
                cout << "    - [" << P->child->info.idPenumpang << "] " << P->child->info.nama;
            } else {
                cout << "    - (data penumpang tidak ditemukan)";
            }
            cout << " | " << P->info.jumlahPerjalanan << "x perjalanan"
                 << " | terakhir dilayani: " << P->info.tanggalTerakhir << "\n";
            P = P->next;
        }
    }
}

void inputData(infotypeHL &data){
    cout << "Jumlah perjalanan             : ";
    cin >> data.jumlahPerjalanan;
    cout << "Tanggal terakhir (DD-MM-YYYY) : ";
    cin >> data.tanggalTerakhir;
}
