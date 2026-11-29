#include "../../header/layanan.h"

bool isEmpty(ListHubunganLayanan LHL){
    return LHL.first == nullptr;
}

void CreateList(ListHubunganLayanan &LHL){
    LHL.first = nullptr;
}

addressHL createElemen(infotypeHL x, addressP pPenumpang){
    addressHL P = new elmHubunganLayanan;
    P->info = x;
    P->next = nullptr;
    P->child = pPenumpang;
    return P;
}

void dealokasi(addressHL &P){
    delete P;
    P = nullptr;
}

addressHL findElm(ListHubunganLayanan LHL, string idPenumpang){
    addressHL P = LHL.first;
    while (P != nullptr && (P->child == nullptr || P->child->info.idPenumpang != idPenumpang)){
        P = P->next;
    }
    return P;
}

void insertFirst(ListHubunganLayanan &LHL, addressHL P){
    if (P == nullptr){
        return;
    }
    P->next = LHL.first;
    LHL.first = P;
}

void insertAfter(ListHubunganLayanan &LHL, addressHL Prec, addressHL P){
    if (Prec == nullptr || P == nullptr){
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(ListHubunganLayanan &LHL, addressHL P){
    if (P == nullptr){
        return;
    }
    if (isEmpty(LHL)){
        insertFirst(LHL, P);
    } else {
        addressHL Q = LHL.first;
        while (Q->next != nullptr){
            Q = Q->next;
        }
        Q->next = P;
        P->next = nullptr;
    }
}
