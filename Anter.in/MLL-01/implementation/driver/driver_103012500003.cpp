#include "../../header/driver.h"

bool isEmpty(ListDriver LD){
    return LD.first == nullptr;
}

void CreateList(ListDriver &LD){
    LD.first = nullptr;
    LD.last = nullptr;
}

addressD createElemen(infotypeD x){
    addressD P = new elmDriver;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    CreateList(P->LHL);
    return P;
}

void dealokasi(addressD &P){
    if (P != nullptr){
        addressHL Q;
        while (!isEmpty(P->LHL)){
            deleteFirst(P->LHL, Q);
            dealokasi(Q);
        }
        delete P;
        P = nullptr;
    }
}

addressD findElm(ListDriver LD, string idDriver){
    addressD P = LD.first;
    while (P != nullptr && P->info.idDriver != idDriver){
        P = P->next;
    }
    return P;
}

void insertFirst(ListDriver &LD, addressD P){
    if (P != nullptr){
        P->prev = nullptr;
        if (isEmpty(LD)){
            P->next = nullptr;
            LD.first = P;
            LD.last = P;
        } else {
            P->next = LD.first;
            LD.first->prev = P;
            LD.first = P;
        }
    }
}

void insertLast(ListDriver &LD, addressD P){
    if (P != nullptr){
        P->next = nullptr;
        if (isEmpty(LD)){
            P->prev = nullptr;
            LD.first = P;
            LD.last = P;
        } else {
            P->prev = LD.last;
            LD.last->next = P;
            LD.last = P;
        }
    }
}

void insertAfter(ListDriver &LD, addressD Prec, addressD P){
    if (Prec != nullptr && P != nullptr){
        if (Prec == LD.last){
            insertLast(LD, P);
        } else {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}
