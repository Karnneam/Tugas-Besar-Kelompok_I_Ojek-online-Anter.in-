#include "../../header/driver.h"

addressD findElm(ListDriver LD, string idDriver){
    addressD P = LD.first;
    while (P != nullptr && P->info.idDriver != idDriver){
        P = P->next;
    }
    return P;
}

addressD findByNoKendaraan(ListDriver LD, string noKendaraan){
    addressD P = LD.first;
    while (P != nullptr && P->info.noKendaraan != noKendaraan){
        P = P->next;
    }
    return P;
}

void deleteFirst(ListDriver &LD, addressD &P){
    P = LD.first;
    if (P != nullptr){
        if (LD.first==LD.last){
            LD.first = nullptr;
            LD.last = nullptr;
        } else {
            LD.first = P->next;
            LD.first->prev = nullptr;
        }
        P->next=nullptr;
        P->prev=nullptr;
    }
}

void deleteLast(ListDriver &LD, addressD &P){
    P = LD.last;
    if (P != nullptr){
        if (LD.first==LD.last){
            LD.first = nullptr;
            LD.last = nullptr;
        } else {
            LD.last = P->prev;
            LD.last->next = nullptr;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteAfter(ListDriver &LD, addressD Prec, addressD &P){
    if (Prec == nullptr || Prec->next == nullptr){
        P = nullptr;
    } else {
        P = Prec->next;
        if (P == LD.last){
            LD.last = Prec;
            Prec->next = nullptr;
        } else {
            Prec->next = P->next;
            P->next->prev = Prec;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void showInfo(ListDriver LD){
    if (isEmpty(LD)){
        cout << "(belum ada data driver)\n";
    } else {
        addressD P = LD.first;
        int no = 1;
        while (P != nullptr){
            cout << no << ". [" << P->info.idDriver << "] " << P->info.nama
                 << " | " << P->info.noKendaraan << " (" << P->info.jenisKendaraan << ")"
                 << " | rating " << (int)(P->info.rating * 100 + 0.5f)/100.0f << "\n";
            showInfo(P->LHL);
            P = P->next;
            no++;
        }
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
            R=R->next;
        }
        D=D->next;
    }
    return false;
}

void inputData(infotypeD &data){
    cout << "ID driver         : ";
    cin >> data.idDriver;
    cout << "Nama              : ";
    cin >> data.nama;
    cout << "Nomor kendaraan   : ";
    cin >> data.noKendaraan;
    cout << "Jenis kendaraan   : ";
    cin >> data.jenisKendaraan;
    cout << "Rating (0 - 5)    : ";
    cin >> data.rating;
}

void inputData(ListDriver LD, infotypeD &data){
    cout << "ID driver         : ";
    cin >> data.idDriver;
    while (findElm(LD, data.idDriver) != nullptr){
        cout << "ID driver sudah ada, tulis ID yang lainnya.\n";
        cout << "ID driver         : ";
        cin >> data.idDriver;
    }
    cout << "Nama              : ";
    cin >> data.nama;
    cout << "Nomor kendaraan   : ";
    cin >> data.noKendaraan;
    while (findByNoKendaraan(LD, data.noKendaraan) != nullptr){
        cout << "Nomor kendaraan sudah ada, tulis nomor kendaraan yang lainnya.\n";
        cout << "Nomor kendaraan   : ";
        cin >> data.noKendaraan;
    }
    cout << "Jenis kendaraan   : ";
    cin >> data.jenisKendaraan;
    cout << "Rating (0 - 5)    : ";
    cin >> data.rating;
}
