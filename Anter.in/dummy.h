#ifndef DUMMY_H_INCLUDED
#define DUMMY_H_INCLUDED

#include "MLL-01/header/driver.h"
#include "BST/header/pesananBST.h"


void loadDummy(ListDriver &LD,ListPenumpang &LP);
/* I.S. list driver dan list penumpang terdefinisi (kosong)
   F.S. berisi 5 driver, 6 penumpang, dan 11 hubungan layanan */

void dummyPesanan(ListDriver &LD, BST &T);
/* I.S. list driver sudah berisi hubungan layanan dan BST terdefinisi (kosong)
   F.S. BST berisi pesanan perjalanan sebanyak jumlah perjalanan pada seluruh hubungan layanan */

#endif // DUMMY_H_INCLUDED
