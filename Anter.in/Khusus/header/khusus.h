#ifndef KHUSUS_H_INCLUDED
#define KHUSUS_H_INCLUDED
#include "../../MLL-01/header/driver.h"
#include "../../BST/header/pesananBST.h"

using namespace std;

/* ---------- fungsi bantu (juga dipakai oleh bonus) ---------- */

int totalPerjalananDriver(addressD D);
/* I.S. driver D terdefinisi (boleh NULL)
   F.S. mengembalikan jumlah seluruh perjalanan driver (jumlah dari semua hubungan layanannya) */

int totalTarif(addressNodePesanan root);
/* I.S. terdefinisi root BST
   F.S. mengembalikan jumlah tarif seluruh pesanan perjalanan di BST */

int totalTarifDriver(addressNodePesanan root, string idDriver);
/* I.S. terdefinisi root BST dan ID driver
   F.S. mengembalikan jumlah tarif seluruh pesanan milik driver tersebut */

int jumlahPesananDriver(addressNodePesanan root, string idDriver);
/* I.S. terdefinisi root BST dan ID driver
   F.S. mengembalikan banyaknya pesanan milik driver tersebut di BST */

/* ---------- fungsional khusus ---------- */

void pesanPerjalanan(ListDriver &LD, ListPenumpang &LP, BST &T);
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. jika driver dan penumpang yang dipilih tersedia dan data valid:
        - pesanan disimpan ke BST berdasarkan jarak
        - jumlah perjalanan dan tanggal terakhir dilayani pada hubungan layanan diperbarui
          (hubungan layanan dibuat dulu jika belum ada)
        - rating driver diperbarui menjadi rata-rata dengan rating perjalanan ini */

void tampilDriverPendapatanTerbanyak(ListDriver LD, BST T);
/* I.S. list driver dan BST terdefinisi
   F.S. menampilkan informasi driver dengan total tarif terbesar beserta jumlah perjalanannya */

void tampilTotalPendapatanAplikasi(BST T);
/* I.S. BST terdefinisi
   F.S. menampilkan total tarif seluruh perjalanan dan pendapatan aplikasi dengan potongan 5% */

#endif // KHUSUS_H_INCLUDED
