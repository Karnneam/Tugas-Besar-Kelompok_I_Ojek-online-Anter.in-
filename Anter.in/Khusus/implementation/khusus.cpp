#include "../header/khusus.h"

const int POTONGAN_APLIKASI = 5;     // persen

/* ---------- fungsi bantu ---------- */

int totalPerjalananDriver(addressD D){
    int total = 0;
    addressHL R;
    if (D != nullptr){
        R = D->LHL.first;
        while (R != nullptr){
            total = total + R->info.jumlahPerjalanan;
            R = R->next;
        }
    }
    return total;
}

int totalTarif(addressNodePesanan root){
    int hasil = 0;
    if (root != nullptr){
        hasil = root->info.tarif + totalTarif(root->left) + totalTarif(root->right);
    }
    return hasil;
}

int totalTarifDriver(addressNodePesanan root, string idDriver){
    int hasil = 0;
    if (root != nullptr){
        if (root->info.idDriver == idDriver){
            hasil = root->info.tarif;
        }
        hasil = hasil + totalTarifDriver(root->left, idDriver)
                      + totalTarifDriver(root->right, idDriver);
    }
    return hasil;
}

int jumlahPesananDriver(addressNodePesanan root, string idDriver){
    int hasil = 0;
    if (root != nullptr){
        if (root->info.idDriver == idDriver){
            hasil = 1;
        }
        hasil = hasil + jumlahPesananDriver(root->left, idDriver)
                      + jumlahPesananDriver(root->right, idDriver);
    }
    return hasil;
}

static void tampilDriverTersedia(ListDriver LD){
    addressD D = LD.first;
    cout << "Pengemudi tersedia:\n";
    while (D != nullptr){
        cout << "  [" << D->info.idDriver << "] " << D->info.nama
             << " | " << D->info.noKendaraan << " (" << D->info.jenisKendaraan << ")\n";
        D = D->next;
    }
}

static void tampilPenumpangTersedia(ListPenumpang LP){
    addressP P = LP.first;
    cout << "Penumpang tersedia:\n";
    while (P != nullptr){
        cout << "  [" << P->info.idPenumpang << "] " << P->info.nama << "\n";
        P = P->next;
    }
}

/* ---------- 1 & 2. pemesanan perjalanan, simpan ke BST ---------- */

static void prosesPesanan(addressD D, addressP P, BST &T){
    infotypeBST x;
    infotypeHL hl;
    addressHL R;
    int totalSebelumnya;
    float ratingLama;
    bool valid;

    x.idDriver = D->info.idDriver;
    x.idPenumpang = P->info.idPenumpang;
    x.jarak = 0;
    x.ratingPerjalanan = -1;

    cout << "Tanggal (DD-MM-YYYY)    : ";
    cin >> x.tanggal;
    cout << "Lokasi penjemputan      : ";
    cin >> x.lokasiJemput;
    cout << "Lokasi tujuan           : ";
    cin >> x.lokasiTujuan;
    cout << "Jarak (km)              : ";
    cin >> x.jarak;

    valid = (!cin.fail() && x.jarak > 0);
    if (valid){
        x.tarif = hitungTarif(x.jarak);
        cout << "Tarif (otomatis)        : Rp " << x.tarif << "\n";
        cout << "\n>> Perjalanan selesai <<\n";
        cout << "Rating perjalanan (0-5) : ";
        cin >> x.ratingPerjalanan;
        valid = (!cin.fail() && x.ratingPerjalanan >= 0 && x.ratingPerjalanan <= 5);
    }

    if (!valid){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input tidak valid (jarak harus > 0, rating 0 - 5). Pemesanan dibatalkan.\n";
    } else {
        // hubungan layanan driver - penumpang (dibuat dulu jika belum ada)
        R = findElm(D->LHL, x.idPenumpang);
        if (R == nullptr){
            hl.jumlahPerjalanan = 0;
            hl.tanggalTerakhir = "-";
            R = createElemen(hl, P);
            insertLast(D->LHL, R);
        }

        // rating driver = rata-rata seluruh perjalanannya (termasuk perjalanan ini)
        totalSebelumnya = totalPerjalananDriver(D);
        ratingLama = D->info.rating;
        D->info.rating = (ratingLama * totalSebelumnya + x.ratingPerjalanan) / (totalSebelumnya + 1);

        // jumlah perjalanan dan tanggal terakhir dilayani
        R->info.jumlahPerjalanan = R->info.jumlahPerjalanan + 1;
        R->info.tanggalTerakhir = x.tanggal;

        // simpan pesanan ke BST berdasarkan jarak
        insertNode(T, createElemen(x));

        cout << "\nPemesanan berhasil dicatat.\n";
        cout << "- Pesanan disimpan ke BST (key jarak = " << x.jarak << " km)\n";
        cout << "- Hubungan layanan [" << D->info.idDriver << "] - [" << P->info.idPenumpang << "]: "
             << R->info.jumlahPerjalanan << "x perjalanan, terakhir dilayani " << R->info.tanggalTerakhir << "\n";
        cout << "- Rating driver " << D->info.nama << ": "
             << (int)(ratingLama * 100 + 0.5f) / 100.0f << " -> "
             << (int)(D->info.rating * 100 + 0.5f) / 100.0f << "\n";
    }
}

void pesanPerjalanan(ListDriver &LD, ListPenumpang &LP, BST &T){
    string idDriver;
    string idPenumpang;
    addressD D;
    addressP P;

    if (isEmpty(LD) || isEmpty(LP)){
        cout << "Data driver atau penumpang masih kosong.\n";
    } else {
        tampilDriverTersedia(LD);
        cout << "ID driver               : ";
        cin >> idDriver;
        D = findElm(LD, idDriver);
        if (D == nullptr){
            cout << "Driver dengan ID " << idDriver << " tidak tersedia.\n";
        } else {
            tampilPenumpangTersedia(LP);
            cout << "ID penumpang            : ";
            cin >> idPenumpang;
            P = findElm(LP, idPenumpang);
            if (P == nullptr){
                cout << "Penumpang dengan ID " << idPenumpang << " tidak tersedia.\n";
            } else {
                prosesPesanan(D, P, T);
            }
        }
    }
}

/* ---------- 3. driver dengan pendapatan terbanyak ---------- */

void tampilDriverPendapatanTerbanyak(ListDriver LD, BST T){
    addressD D;
    int pendapatan;
    int terbesar = 0;

    D = LD.first;
    while (D != nullptr){
        pendapatan = totalTarifDriver(T.root, D->info.idDriver);
        if (pendapatan > terbesar){
            terbesar = pendapatan;
        }
        D = D->next;
    }

    if (terbesar == 0){
        cout << "Belum ada pendapatan (belum ada pemesanan perjalanan).\n";
    } else {
        cout << "Pengemudi dengan pendapatan terbanyak:\n";
        D = LD.first;
        while (D != nullptr){
            if (totalTarifDriver(T.root, D->info.idDriver) == terbesar){
                cout << "ID driver          : " << D->info.idDriver << "\n";
                cout << "Nama               : " << D->info.nama << "\n";
                cout << "Kendaraan          : " << D->info.noKendaraan << " (" << D->info.jenisKendaraan << ")\n";
                cout << "Rating             : " << (int)(D->info.rating * 100 + 0.5f) / 100.0f << "\n";
                cout << "Jumlah perjalanan  : " << totalPerjalananDriver(D) << "\n";
                cout << "Total pendapatan   : Rp " << terbesar << "\n\n";
            }
            D = D->next;
        }
    }
}

/* ---------- 4. total pendapatan aplikasi ---------- */

void tampilTotalPendapatanAplikasi(BST T){
    int total = totalTarif(T.root);
    int potongan = total * POTONGAN_APLIKASI / 100;

    cout << "Jumlah perjalanan tercatat      : " << countNode(T.root) << "\n";
    cout << "Total tarif seluruh perjalanan  : Rp " << total << "\n";
    cout << "Potongan aplikasi (" << POTONGAN_APLIKASI << "%)         : Rp " << potongan << "\n";
    cout << "Pendapatan bersih pengemudi     : Rp " << total - potongan << "\n";
    cout << "\nTotal pendapatan aplikasi       : Rp " << potongan << "\n";
}
