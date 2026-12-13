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

void printInfo(ListPenumpang LP){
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

void insertLast(ListPenumpang &LP, addressP P){
    if (P != nullptr){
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
}
