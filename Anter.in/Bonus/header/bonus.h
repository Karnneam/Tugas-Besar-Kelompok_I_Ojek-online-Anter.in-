#ifndef BONUS_H_INCLUDED
#define BONUS_H_INCLUDED
#include "../../MLL-01/header/driver.h"
#include "../../BST/header/pesananBST.h"
#include "../../Khusus/header/khusus.h"

using namespace std;

int totalLayananPenumpang(ListDriver LD, string idPenumpang);
/* I.S. list driver dan ID penumpang terdefinisi
   F.S. mengembalikan jumlah seluruh perjalanan yang pernah dilakukan penumpang */

int jumlahPesananDriver(addressNodePesanan root, string idDriver);
/* I.S. root BST dan ID driver terdefinisi
   F.S. mengembalikan banyaknya node pesanan milik driver tersebut di BST */

void tampilPenumpangLayananTerbanyak(ListDriver LD, ListPenumpang LP);
/* I.S. list driver dan list penumpang terdefinisi
   F.S. menampilkan informasi penumpang dengan jumlah penggunaan layanan terbanyak */

void tampilRataRataTarifDriver(ListDriver LD, BST T);
/* I.S. list driver dan BST terdefinisi
   F.S. menampilkan rata-rata tarif perjalanan untuk setiap pengemudi */

void tampilHistoriLayanan(ListDriver LD, ListPenumpang LP, BST T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menampilkan histori penggunaan layanan berdasarkan pengemudi atau penumpang */

#endif // BONUS_H_INCLUDED
