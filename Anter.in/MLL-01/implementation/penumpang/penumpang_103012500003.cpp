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
    if (P != nullptr){
        P->next = LP.first;
        LP.first = P;
    }
}

void insertAfter(ListPenumpang &LP, addressP Prec, addressP P){
    if (Prec != nullptr && P != nullptr){
        P->next = Prec->next;
        Prec->next = P;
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
