#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED
#include "MLL-01/header/driver.h"
#include "BST/header/pesananBST.h"
#include "Khusus/header/khusus.h"
#include "Bonus/header/bonus.h"

using namespace std;

void menu(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu utama ditampilkan dan pilihan pengguna diproses */

void menuFiturUmum(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu fitur umum ditampilkan dan pilihan pengguna diproses */

void menuFiturUmumDriver(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu pengemudi ditampilkan dan pilihan pengguna diproses */

void menuFiturUmumPenumpang(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu penumpang ditampilkan dan pilihan pengguna diproses */

void menuFiturUmumLayanan(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu hubungan layanan ditampilkan dan pilihan pengguna diproses */

void menuFiturUmumPesanan(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu pesanan perjalanan ditampilkan dan pilihan pengguna diproses */

void menuFiturKhusus(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu fitur khusus ditampilkan dan pilihan pengguna diproses */

void menuFiturBonus(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu fitur bonus ditampilkan dan pilihan pengguna diproses */

#endif // INTERFACE_H_INCLUDED
