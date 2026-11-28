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
    if (P == nullptr){
        return;
    }
    addressHL Q;
    while (!isEmpty(P->LHL)){
        deleteFirst(P->LHL, Q);
        dealokasi(Q);
    }
    delete P;
    P = nullptr;
}

addressD findElm(ListDriver LD, string idDriver){
    addressD P = LD.first;
    while (P != nullptr && P->info.idDriver != idDriver){
        P = P->next;
    }
    return P;
}

void insertFirst(ListDriver &LD, addressD P){
    if (P == nullptr){
        return;
    }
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

void insertLast(ListDriver &LD, addressD P){
    if (P == nullptr){
        return;
    }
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

void insertAfter(ListDriver &LD, addressD Prec, addressD P){
    if (Prec == nullptr || P == nullptr){
        return;
    }
    if (Prec == LD.last){
        insertLast(LD, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void printInfo(ListDriver LD){
    if (isEmpty(LD)){
        cout << "(belum ada data driver)\n";
        return;
    }
    addressD P = LD.first;
    int no = 1;
    while (P != nullptr){
        cout << no << ". [" << P->info.idDriver << "] " << P->info.nama
             << " | " << P->info.noKendaraan << " (" << P->info.jenisKendaraan << ")"
             << " | rating " << (int)(P->info.rating * 100 + 0.5f) / 100.0f << "\n";   // dibulatkan 2 desimal
        printInfo(P->LHL);
        P = P->next;
        no++;
    }
}

bool isReferenced(ListDriver LD, addressP child){
    addressD D = LD.first;
    while (D != nullptr){
        addressHL R = D->LHL.first;
        while (R != nullptr){
            if (R->child == child){
                return true;
            }
            R = R->next;
        }
        D = D->next;
    }
    return false;
}

void inputData(infotypeD &data){
    data.idDriver       = bacaTeks("ID driver         : ");
    data.nama           = bacaTeks("Nama              : ");
    data.noKendaraan    = bacaTeks("Nomor kendaraan   : ");
    data.jenisKendaraan = bacaTeks("Jenis kendaraan   : ");
    data.rating         = bacaFloat("Rating (0 - 5)     : ", 0.0f, 5.0f);
}
