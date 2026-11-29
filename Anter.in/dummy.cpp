#include "dummy.h"

static void tambahRelasiDummy(ListDriver &LD, ListPenumpang LP,
    const string &idDriver, const string &idPenumpang,
    int jumlahPerjalanan, const string &tanggalTerakhir){
    addressD D = findElm(LD,idDriver);
    addressP P = findElm(LP,idPenumpang);
    if (D != nullptr && P != nullptr){
        infotypeHL hl = {jumlahPerjalanan, tanggalTerakhir};
        insertLast(D->LHL, createElemen(hl, P));
    }
}

void loadDummy(ListDriver &LD, ListPenumpang &LP){
    insertLast(LD, createElemen(infotypeD{"DRV-01","Yanto Suryanto","D 4821 KQ","Motor", 4.78f}));
    insertLast(LD, createElemen(infotypeD{"DRV-07","Jamaludin", "B 2194 UIP","Mobil",4.91f}));
    insertLast(LD, createElemen(infotypeD{"DRV-03","Agus Supriatna","D 6503 XZ","Motor",4.64f}));
    insertLast(LD, createElemen(infotypeD{"DRV-12","Hendra Gunawan","B 8732 RTY", "Motor", 4.83f}));

    insertLast(LP, createElemen(infotypeP{"PNP-04","Fadli Rahman","081394812201"}));
    insertLast(LP, createElemen(infotypeP{"PNP-01","Wildan Pratama","085722109432"}));
    insertLast(LP, createElemen(infotypeP{"PNP-09","Bagus Setiawan","082144981107"}));
    insertLast(LP, createElemen(infotypeP{"PNP-03","Dimas Saputra","081288340915"}));
    insertLast(LP, createElemen(infotypeP{"PNP-06","Ilham Maulana","087855129044"}));

    tambahRelasiDummy(LD,LP, "DRV-01", "PNP-09",4,"14-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-01", "PNP-04",2,"23-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-07", "PNP-01",6,"19-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-07", "PNP-06",1,"26-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-03", "PNP-03",3,"11-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-03", "PNP-01",2,"25-11-2026");
}
