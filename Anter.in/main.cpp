#include <iostream>
#include "dummy.h"

using namespace std;

int main(){
    ListDriver LD;
    ListPenumpang LP;

    CreateList(LD);
    CreateList(LP);

    loadDummy(LD, LP);

    cout << "=== ANTER.IN ===" << endl << endl;
    cout << "Data Driver dan Layanan:" << endl;
    printInfo(LD);

    cout << endl << "Data Penumpang:" << endl;
    printInfo(LP);

    cout << endl << "Cari Driver DRV-01:" << endl;
    addressD d = findElm(LD,"DRV-01");
    if (d != nullptr){
        cout << d->info.nama << " - " << d->info.noKendaraan << endl;
        printInfo(d->LHL);
    }

    cout << endl << "Tambah Driver dan Penumpang Baru:" << endl;
    insertLast(LD, createElemen(infotypeD{"DRV-14","Galih Permana","D 7719 BNM","Motor", 4.90f}));
    insertLast(LP, createElemen(infotypeP{"PNP-15","Rudi Hartono", "081299441122"}));

    addressD dBaru = findElm(LD,"DRV-14");
    addressP pBaru = findElm(LP,"PNP-15");
    if (dBaru != nullptr && pBaru != nullptr){
        insertLast(dBaru->LHL, createElemen(infotypeHL{1,"29-11-2026"}, pBaru));
    }

    printInfo(LD);

    addressD delD;
    while (!isEmpty(LD)){
        deleteFirst(LD, delD);
        dealokasi(delD);
    }
    addressP delP;
    while (!isEmpty(LP)){
        deleteFirst(LP, delP);
        dealokasi(delP);
    }

    return 0;
}
