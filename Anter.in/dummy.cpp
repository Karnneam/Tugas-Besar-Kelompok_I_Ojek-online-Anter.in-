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
    insertLast(LD, createElemen(infotypeD{"DRV-15","Rizky Firmansyah","D 3377 AB","Mobil",4.70f}));

    insertLast(LP, createElemen(infotypeP{"PNP-04","Fadli Rahman","081394812201"}));
    insertLast(LP, createElemen(infotypeP{"PNP-01","Wildan Pratama","085722109432"}));
    insertLast(LP, createElemen(infotypeP{"PNP-09","Bagus Setiawan","082144981107"}));
    insertLast(LP, createElemen(infotypeP{"PNP-03","Dimas Saputra","081288340915"}));
    insertLast(LP, createElemen(infotypeP{"PNP-06","Ilham Maulana","087855129044"}));
    insertLast(LP, createElemen(infotypeP{"PNP-11","Nabila Azzahra","081377250618"}));

    tambahRelasiDummy(LD,LP, "DRV-01", "PNP-09",4,"14-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-01", "PNP-04",2,"23-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-07", "PNP-01",6,"19-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-07", "PNP-06",1,"26-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-03", "PNP-03",3,"11-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-03", "PNP-01",2,"25-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-01", "PNP-11",1,"29-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-12", "PNP-04",2,"21-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-12", "PNP-11",3,"27-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-15", "PNP-03",1,"18-11-2026");
    tambahRelasiDummy(LD,LP, "DRV-15", "PNP-06",2,"28-11-2026");
}

void dummyPesanan(ListDriver &LD, BST &T){
    const string lokasi[10] = {"Telkom-University", "Dayeuhkolot", "Buah-Batu", "Kiaracondong", "Cihampelas",
                               "Dago", "Alun-Alun-Bandung", "Stasiun-Bandung", "Gedebage", "Soreang"};
    int urutan = 0;
    addressD D = LD.first;
    addressHL R;

    // satu pesanan untuk setiap perjalanan pada hubungan layanan,
    // sehingga jumlah perjalanan di MLL sama dengan jumlah pesanan di BST
    while (D != nullptr){
        R = D->LHL.first;
        while (R != nullptr){
            for (int k = 1; k <= R->info.jumlahPerjalanan; k++){
                infotypeBST x;
                x.idDriver = D->info.idDriver;
                x.idPenumpang = R->child->info.idPenumpang;
                if (k == R->info.jumlahPerjalanan){
                    x.tanggal = R->info.tanggalTerakhir;
                } else {
                    x.tanggal = string("0") + char('0' + k) + "-11-2026";
                }
                x.lokasiJemput = lokasi[urutan % 10];
                x.lokasiTujuan = lokasi[(urutan * 3 + 5) % 10];
                x.jarak = 1.5f + ((urutan * 11) % 40) * 0.25f;
                x.tarif = hitungTarif(x.jarak);
                x.ratingPerjalanan = 4.0f + (urutan % 3) * 0.5f;
                insertNode(T, createElemen(x));
                urutan++;
            }
            R = R->next;
        }
        D = D->next;
    }
}
