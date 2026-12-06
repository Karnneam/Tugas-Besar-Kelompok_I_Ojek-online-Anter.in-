#include "interface.h"

/* ---------- fungsi bantu (hanya dipakai di file ini) ---------- */

static int ambilPilihan(){
    int pilih;
    cout << "Pilih : ";
    cin >> pilih;
    if (cin.fail()){
        if (cin.eof()){
            pilih = 0;
        } else {
            pilih = -1;
        }
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return pilih;
}

static void bersihkanInput(){
    cin.clear();
    cin.ignore(1000, '\n');
}

/* ----- Pengemudi (parent) ----- */

static void aksiTambahDriver(ListDriver &LD, int posisi){
    infotypeD x;
    addressD P;
    addressD Prec = nullptr;
    string idPrec;
    bool lanjut = true;

    if (posisi == 2){
        if (isEmpty(LD)){
            cout << "List driver masih kosong, gunakan tambah (first) atau (last).\n";
            lanjut = false;
        } else {
            cout << "Tambahkan setelah ID driver : ";
            cin >> idPrec;
            Prec = findElm(LD, idPrec);
            if (Prec == nullptr){
                cout << "Driver dengan ID " << idPrec << " tidak ditemukan.\n";
                lanjut = false;
            }
        }
    }

    if (lanjut){
        inputData(x);
        if (cin.fail() || x.rating < 0 || x.rating > 5){
            bersihkanInput();
            cout << "Input tidak valid (rating harus 0 - 5).\n";
        } else if (findElm(LD, x.idDriver) != nullptr){
            cout << "ID driver " << x.idDriver << " sudah dipakai.\n";
        } else {
            P = createElemen(x);
            if (posisi == 1){
                insertFirst(LD, P);
            } else if (posisi == 2){
                insertAfter(LD, Prec, P);
            } else {
                insertLast(LD, P);
            }
            cout << "Driver " << x.nama << " berhasil ditambahkan.\n";
        }
    }
}

static void aksiHapusDriver(ListDriver &LD, int posisi){
    addressD P = nullptr;
    addressD Prec = nullptr;
    string idPrec;
    bool lanjut = true;

    if (isEmpty(LD)){
        cout << "List driver masih kosong.\n";
        lanjut = false;
    }
    if (lanjut && posisi == 2){
        cout << "Hapus driver setelah ID driver : ";
        cin >> idPrec;
        Prec = findElm(LD, idPrec);
        if (Prec == nullptr){
            cout << "Driver dengan ID " << idPrec << " tidak ditemukan.\n";
            lanjut = false;
        } else if (Prec->next == nullptr){
            cout << "Tidak ada driver setelah " << idPrec << ".\n";
            lanjut = false;
        }
    }
    if (lanjut){
        if (posisi == 1){
            deleteFirst(LD, P);
        } else if (posisi == 2){
            deleteAfter(LD, Prec, P);
        } else {
            deleteLast(LD, P);
        }
        cout << "Driver " << P->info.nama << " (" << P->info.idDriver
             << ") dihapus beserta seluruh hubungan layanannya.\n";
        dealokasi(P);
    }
}

static void aksiCariDriver(ListDriver LD){
    string id;
    addressD P;

    cout << "ID driver yang dicari : ";
    cin >> id;
    P = findElm(LD, id);
    if (P == nullptr){
        cout << "Driver dengan ID " << id << " tidak ditemukan.\n";
    } else {
        cout << "Driver ditemukan:\n";
        cout << "ID driver          : " << P->info.idDriver << "\n";
        cout << "Nama               : " << P->info.nama << "\n";
        cout << "Kendaraan          : " << P->info.noKendaraan << " (" << P->info.jenisKendaraan << ")\n";
        cout << "Rating             : " << (int)(P->info.rating * 100 + 0.5f) / 100.0f << "\n";
        cout << "Penumpang yang pernah dilayani:\n";
        printInfo(P->LHL);
    }
}

/* ----- Penumpang (child) ----- */

static void aksiTambahPenumpang(ListPenumpang &LP, int posisi){
    infotypeP x;
    addressP P;
    addressP Prec = nullptr;
    string idPrec;
    bool lanjut = true;

    if (posisi == 2){
        if (isEmpty(LP)){
            cout << "List penumpang masih kosong, gunakan tambah (first) atau (last).\n";
            lanjut = false;
        } else {
            cout << "Tambahkan setelah ID penumpang : ";
            cin >> idPrec;
            Prec = findElm(LP, idPrec);
            if (Prec == nullptr){
                cout << "Penumpang dengan ID " << idPrec << " tidak ditemukan.\n";
                lanjut = false;
            }
        }
    }

    if (lanjut){
        inputData(x);
        if (findElm(LP, x.idPenumpang) != nullptr){
            cout << "ID penumpang " << x.idPenumpang << " sudah dipakai.\n";
        } else {
            P = createElemen(x);
            if (posisi == 1){
                insertFirst(LP, P);
            } else if (posisi == 2){
                insertAfter(LP, Prec, P);
            } else {
                insertLast(LP, P);
            }
            cout << "Penumpang " << x.nama << " berhasil ditambahkan.\n";
        }
    }
}

static void aksiHapusPenumpang(ListDriver LD, ListPenumpang &LP, int posisi){
    addressP target = nullptr;
    addressP Prec = nullptr;
    addressP P = nullptr;
    string idPrec;
    bool lanjut = true;

    if (isEmpty(LP)){
        cout << "List penumpang masih kosong.\n";
        lanjut = false;
    } else if (posisi == 1){
        target = LP.first;
    } else if (posisi == 3){
        target = LP.first;
        while (target->next != nullptr){
            target = target->next;
        }
    } else {
        cout << "Hapus penumpang setelah ID penumpang : ";
        cin >> idPrec;
        Prec = findElm(LP, idPrec);
        if (Prec == nullptr){
            cout << "Penumpang dengan ID " << idPrec << " tidak ditemukan.\n";
            lanjut = false;
        } else {
            target = Prec->next;
        }
    }

    if (lanjut){
        if (target == nullptr){
            cout << "Tidak ada penumpang setelah " << idPrec << ".\n";
        } else if (isReferenced(LD, target)){
            cout << "Penumpang " << target->info.nama
                 << " masih memiliki hubungan layanan dengan driver, hapus hubungan layanannya dulu.\n";
        } else {
            if (posisi == 1){
                deleteFirst(LP, P);
            } else if (posisi == 2){
                deleteAfter(LP, Prec, P);
            } else {
                deleteLast(LP, P);
            }
            cout << "Penumpang " << P->info.nama << " (" << P->info.idPenumpang << ") berhasil dihapus.\n";
            dealokasi(P);
        }
    }
}

static void aksiCariPenumpang(ListPenumpang LP){
    string id;
    addressP P;

    cout << "ID penumpang yang dicari : ";
    cin >> id;
    P = findElm(LP, id);
    if (P == nullptr){
        cout << "Penumpang dengan ID " << id << " tidak ditemukan.\n";
    } else {
        cout << "Penumpang ditemukan:\n";
        cout << "ID penumpang : " << P->info.idPenumpang << "\n";
        cout << "Nama         : " << P->info.nama << "\n";
        cout << "No. telepon  : " << P->info.noTelepon << "\n";
    }
}

/* ----- Hubungan layanan (relasi) ----- */

static addressD pilihDriver(ListDriver LD){
    string id;
    addressD D;

    cout << "ID driver : ";
    cin >> id;
    D = findElm(LD, id);
    if (D == nullptr){
        cout << "Driver dengan ID " << id << " tidak ditemukan.\n";
    }
    return D;
}

static void aksiTambahRelasi(ListDriver &LD, ListPenumpang LP, int posisi){
    addressD D = pilihDriver(LD);
    addressP C = nullptr;
    addressHL Prec = nullptr;
    addressHL R;
    infotypeHL hl;
    string idPenumpang;
    string idPrec;
    bool lanjut = (D != nullptr);

    if (lanjut){
        cout << "ID penumpang : ";
        cin >> idPenumpang;
        C = findElm(LP, idPenumpang);
        if (C == nullptr){
            cout << "Penumpang dengan ID " << idPenumpang << " tidak ditemukan.\n";
            lanjut = false;
        } else if (findElm(D->LHL, idPenumpang) != nullptr){
            cout << "Hubungan layanan driver dan penumpang ini sudah ada.\n";
            lanjut = false;
        }
    }
    if (lanjut && posisi == 2){
        if (isEmpty(D->LHL)){
            cout << "Hubungan layanan driver ini masih kosong, gunakan tambah (first) atau (last).\n";
            lanjut = false;
        } else {
            cout << "Tambahkan setelah penumpang (ID) : ";
            cin >> idPrec;
            Prec = findElm(D->LHL, idPrec);
            if (Prec == nullptr){
                cout << "Penumpang " << idPrec << " tidak ada pada hubungan layanan driver ini.\n";
                lanjut = false;
            }
        }
    }
    if (lanjut){
        inputData(hl);
        if (cin.fail() || hl.jumlahPerjalanan < 0){
            bersihkanInput();
            cout << "Input tidak valid.\n";
        } else {
            R = createElemen(hl, C);
            if (posisi == 1){
                insertFirst(D->LHL, R);
            } else if (posisi == 2){
                insertAfter(D->LHL, Prec, R);
            } else {
                insertLast(D->LHL, R);
            }
            cout << "Hubungan layanan berhasil ditambahkan.\n";
        }
    }
}

static void aksiHapusRelasi(ListDriver &LD, int posisi){
    addressD D = pilihDriver(LD);
    addressHL Prec = nullptr;
    addressHL R = nullptr;
    string idPrec;
    bool lanjut = (D != nullptr);

    if (lanjut && isEmpty(D->LHL)){
        cout << "Driver ini belum memiliki hubungan layanan.\n";
        lanjut = false;
    }
    if (lanjut && posisi == 2){
        cout << "Hapus setelah penumpang (ID) : ";
        cin >> idPrec;
        Prec = findElm(D->LHL, idPrec);
        if (Prec == nullptr){
            cout << "Penumpang " << idPrec << " tidak ada pada hubungan layanan driver ini.\n";
            lanjut = false;
        } else if (Prec->next == nullptr){
            cout << "Tidak ada hubungan layanan setelah " << idPrec << ".\n";
            lanjut = false;
        }
    }
    if (lanjut){
        if (posisi == 1){
            deleteFirst(D->LHL, R);
        } else if (posisi == 2){
            deleteAfter(D->LHL, Prec, R);
        } else {
            deleteLast(D->LHL, R);
        }
        cout << "Hubungan layanan driver " << D->info.idDriver << " dengan penumpang "
             << R->child->info.idPenumpang << " berhasil dihapus.\n";
        dealokasi(R);
    }
}

static void aksiCariRelasi(ListDriver LD){
    addressD D = pilihDriver(LD);
    addressHL R;
    string idPenumpang;

    if (D != nullptr){
        cout << "ID penumpang : ";
        cin >> idPenumpang;
        R = findElm(D->LHL, idPenumpang);
        if (R == nullptr){
            cout << "Tidak ada hubungan layanan antara driver " << D->info.idDriver
                 << " dan penumpang " << idPenumpang << ".\n";
        } else {
            cout << "Hubungan layanan ditemukan:\n";
            cout << "Driver             : [" << D->info.idDriver << "] " << D->info.nama << "\n";
            cout << "Penumpang          : [" << R->child->info.idPenumpang << "] " << R->child->info.nama << "\n";
            cout << "Jumlah perjalanan  : " << R->info.jumlahPerjalanan << "\n";
            cout << "Terakhir dilayani  : " << R->info.tanggalTerakhir << "\n";
        }
    }
}

/* ----- Pesanan perjalanan (BST) ----- */

static void aksiTambahPesanan(BST &T){
    infotypeBST x;

    inputData(x);
    if (cin.fail() || x.jarak <= 0 || x.ratingPerjalanan < 0 || x.ratingPerjalanan > 5){
        bersihkanInput();
        cout << "Input tidak valid (jarak harus > 0, rating 0 - 5).\n";
    } else {
        insertNode(T, createElemen(x));
        cout << "Pesanan berhasil disimpan ke BST (key jarak = " << x.jarak << " km).\n";
    }
}

static void aksiHapusPesanan(BST &T){
    float jarak;
    addressNodePesanan P;

    cout << "Jarak pesanan yang dihapus (km) : ";
    cin >> jarak;
    if (cin.fail()){
        bersihkanInput();
        cout << "Input tidak valid.\n";
    } else {
        P = findNode(T, jarak);
        if (P == nullptr){
            cout << "Pesanan dengan jarak " << jarak << " km tidak ditemukan.\n";
        } else {
            cout << "Pesanan yang dihapus:\n";
            printInfo(P);
            deleteNodeByKey(T, jarak);
            cout << "Pesanan berhasil dihapus.\n";
        }
    }
}

static void aksiCariPesanan(BST T){
    float jarak;
    addressNodePesanan P;

    cout << "Jarak pesanan yang dicari (km) : ";
    cin >> jarak;
    if (cin.fail()){
        bersihkanInput();
        cout << "Input tidak valid.\n";
    } else {
        P = findNode(T, jarak);
        if (P == nullptr){
            cout << "Pesanan dengan jarak " << jarak << " km tidak ditemukan.\n";
        } else {
            cout << "Pesanan ditemukan:\n";
            printInfo(P);
        }
    }
}

static void aksiTraversal(BST T, int jenis){
    if (isEmpty(T)){
        cout << "BST masih kosong.\n";
    } else if (jenis == 1){
        cout << "Traversal in-order:\n";
        inOrder(T.root);
    } else if (jenis == 2){
        cout << "Traversal pre-order:\n";
        preOrder(T.root);
    } else {
        cout << "Traversal post-order:\n";
        postOrder(T.root);
    }
}

static void aksiInfoPesanan(BST T){
    if (isEmpty(T)){
        cout << "BST masih kosong.\n";
    } else {
        cout << "Jarak minimum  : ";
        printInfo(findMin(T));
        cout << "Jarak maksimum : ";
        printInfo(findMax(T));
        cout << "Tinggi pohon   : " << treeHeight(T.root) << "\n";
        cout << "Jumlah node    : " << countNode(T.root) << "\n";
    }
}

/* ----- fitur khusus ----- */

static void aksiTampilPesananBST(BST T){
    if (isEmpty(T)){
        cout << "Belum ada pesanan perjalanan di BST.\n";
    } else {
        cout << "Pesanan perjalanan di BST (urut jarak), jumlah: " << countNode(T.root) << "\n";
        inOrder(T.root);
    }
}

void menu(ListDriver &LD, ListPenumpang &LP, BST &T)
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu utama ditampilkan dan pilihan pengguna diproses */
{
    system("cls");
    int pilih;
    cout<< "================================================"<< endl;
    cout<< "||      Anter.in - Ojek Online                ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 1. Fitur umum                              ||"<< endl;
    cout<< "|| 2. Fitur Khusus                            ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 0. Exit                                    ||"<< endl;
    cout<< "================================================"<< endl;
    pilih = ambilPilihan();
    switch(pilih) {
        case 1:
            // tambahkan codemu disini
            // =================================
            menuFiturUmum(LD,LP,T);
            break;
        case 2:
            // tambahkan codemu disini
            // =================================
            menuFiturKhusus(LD,LP,T);
            break;
        case 0:
            break;
      default:
        menu(LD,LP,T);
    }
}

void menuFiturUmum(ListDriver &LD, ListPenumpang &LP, BST &T)
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu fitur umum ditampilkan dan pilihan pengguna diproses */
{
    system("cls");
    int pilih;
    cout<< "================================================"<< endl;
    cout<< "||      Anter.in - Ojek Online                ||"<< endl;
    cout<< "||        Fitur Umum                          ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 1. Pengemudi (Parent)                      ||"<< endl;
    cout<< "|| 2. Penumpang (Child)                       ||"<< endl;
    cout<< "|| 3. Hubungan Layanan (Relasi)               ||"<< endl;
    cout<< "|| 4. Pesanan Perjalanan (BST)                ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 0. Kembali                                 ||"<< endl;
    cout<< "================================================"<< endl;
    pilih = ambilPilihan();
    switch(pilih) {
        case 1:
            // tambahkan codemu disini
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 2:
            // tambahkan codemu disini
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 3:
            // tambahkan codemu disini
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 4:
            // tambahkan codemu disini
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 0:
            menu(LD,LP,T);
            break;
      default:
        menuFiturUmum(LD,LP,T);
    }
}

void menuFiturUmumDriver(ListDriver &LD, ListPenumpang &LP, BST &T)
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu pengemudi ditampilkan dan pilihan pengguna diproses */
{
    system("cls");
    int pilih;
    cout<< "================================================"<< endl;
    cout<< "||      Anter.in - Ojek Online                ||"<< endl;
    cout<< "||        Fitur Umum Pengemudi                ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 1. Tambah Pengemudi (first)                ||"<< endl;
    cout<< "|| 2. Tambah Pengemudi (after)                ||"<< endl;
    cout<< "|| 3. Tambah Pengemudi (last)                 ||"<< endl;
    cout<< "|| 4. Hapus Pengemudi (first)                 ||"<< endl;
    cout<< "|| 5. Hapus Pengemudi (after)                 ||"<< endl;
    cout<< "|| 6. Hapus Pengemudi (last)                  ||"<< endl;
    cout<< "|| 7. Cari Pengemudi (ID Driver)              ||"<< endl;
    cout<< "|| 8. Tampilkan Seluruh data Pengemudi        ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 0. Kembali                                 ||"<< endl;
    cout<< "================================================"<< endl;
    pilih = ambilPilihan();
    switch(pilih) {
        case 1:
            // tambahkan codemu disini
            aksiTambahDriver(LD, 1);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 2:
            // tambahkan codemu disini
            aksiTambahDriver(LD, 2);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 3:
            // tambahkan codemu disini
            aksiTambahDriver(LD, 3);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 4:
            // tambahkan codemu disini
            aksiHapusDriver(LD, 1);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 5:
            // tambahkan codemu disini
            aksiHapusDriver(LD, 2);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 6:
            // tambahkan codemu disini
            aksiHapusDriver(LD, 3);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 7:
            // tambahkan codemu disini
            aksiCariDriver(LD);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 8:
            // tambahkan codemu disini
            printInfo(LD);
            system("pause");
            // =================================
            menuFiturUmumDriver(LD,LP,T);
            break;
        case 0:
            menuFiturUmum(LD,LP,T);
            break;
      default:
        menuFiturUmumDriver(LD,LP,T);
    }
}

void menuFiturUmumPenumpang(ListDriver &LD, ListPenumpang &LP, BST &T)
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu penumpang ditampilkan dan pilihan pengguna diproses */
{
    system("cls");
    int pilih;
    cout<< "================================================"<< endl;
    cout<< "||      Anter.in - Ojek Online                ||"<< endl;
    cout<< "||        Fitur Umum Penumpang                ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 1. Tambah Penumpang (first)                ||"<< endl;
    cout<< "|| 2. Tambah Penumpang (after)                ||"<< endl;
    cout<< "|| 3. Tambah Penumpang (last)                 ||"<< endl;
    cout<< "|| 4. Hapus Penumpang (first)                 ||"<< endl;
    cout<< "|| 5. Hapus Penumpang (after)                 ||"<< endl;
    cout<< "|| 6. Hapus Penumpang (last)                  ||"<< endl;
    cout<< "|| 7. Cari Penumpang (ID Penumpang)           ||"<< endl;
    cout<< "|| 8. Tampilkan Seluruh data Penumpang        ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 0. Kembali                                 ||"<< endl;
    cout<< "================================================"<< endl;
    pilih = ambilPilihan();
    switch(pilih) {
        case 1:
            // tambahkan codemu disini
            aksiTambahPenumpang(LP, 1);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 2:
            // tambahkan codemu disini
            aksiTambahPenumpang(LP, 2);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 3:
            // tambahkan codemu disini
            aksiTambahPenumpang(LP, 3);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 4:
            // tambahkan codemu disini
            aksiHapusPenumpang(LD, LP, 1);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 5:
            // tambahkan codemu disini
            aksiHapusPenumpang(LD, LP, 2);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 6:
            // tambahkan codemu disini
            aksiHapusPenumpang(LD, LP, 3);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 7:
            // tambahkan codemu disini
            aksiCariPenumpang(LP);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 8:
            // tambahkan codemu disini
            printInfo(LP);
            system("pause");
            // =================================
            menuFiturUmumPenumpang(LD,LP,T);
            break;
        case 0:
            menuFiturUmum(LD,LP,T);
            break;
      default:
        menuFiturUmumPenumpang(LD,LP,T);
    }
}

void menuFiturUmumLayanan(ListDriver &LD, ListPenumpang &LP, BST &T)
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu hubungan layanan ditampilkan dan pilihan pengguna diproses */
{
    system("cls");
    int pilih;
    cout<< "================================================"<< endl;
    cout<< "||      Anter.in - Ojek Online                ||"<< endl;
    cout<< "||        Fitur Umum Hubungan Layanan         ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 1. Tambah Hubungan Layanan (first)         ||"<< endl;
    cout<< "|| 2. Tambah Hubungan Layanan (after)         ||"<< endl;
    cout<< "|| 3. Tambah Hubungan Layanan (last)          ||"<< endl;
    cout<< "|| 4. Hapus Hubungan Layanan (first)          ||"<< endl;
    cout<< "|| 5. Hapus Hubungan Layanan (after)          ||"<< endl;
    cout<< "|| 6. Hapus Hubungan Layanan (last)           ||"<< endl;
    cout<< "|| 7. Cari Hubungan Layanan (Driver+Penumpang)||"<< endl;
    cout<< "|| 8. Tampilkan Seluruh Hubungan Layanan      ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 0. Kembali                                 ||"<< endl;
    cout<< "================================================"<< endl;
    pilih = ambilPilihan();
    switch(pilih) {
        case 1:
            // tambahkan codemu disini
            aksiTambahRelasi(LD, LP, 1);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 2:
            // tambahkan codemu disini
            aksiTambahRelasi(LD, LP, 2);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 3:
            // tambahkan codemu disini
            aksiTambahRelasi(LD, LP, 3);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 4:
            // tambahkan codemu disini
            aksiHapusRelasi(LD, 1);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 5:
            // tambahkan codemu disini
            aksiHapusRelasi(LD, 2);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 6:
            // tambahkan codemu disini
            aksiHapusRelasi(LD, 3);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 7:
            // tambahkan codemu disini
            aksiCariRelasi(LD);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 8:
            // tambahkan codemu disini
            printInfo(LD);
            system("pause");
            // =================================
            menuFiturUmumLayanan(LD,LP,T);
            break;
        case 0:
            menuFiturUmum(LD,LP,T);
            break;
      default:
        menuFiturUmumLayanan(LD,LP,T);
    }
}

void menuFiturUmumPesanan(ListDriver &LD, ListPenumpang &LP, BST &T)
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu pesanan perjalanan ditampilkan dan pilihan pengguna diproses */
{
    system("cls");
    int pilih;
    cout<< "================================================"<< endl;
    cout<< "||      Anter.in - Ojek Online                ||"<< endl;
    cout<< "||        Fitur Umum Pesanan Perjalanan (BST) ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 1. Tambah Pesanan Perjalanan               ||"<< endl;
    cout<< "|| 2. Hapus Pesanan (key: jarak)              ||"<< endl;
    cout<< "|| 3. Cari Pesanan (key: jarak)               ||"<< endl;
    cout<< "|| 4. Tampilkan Secara Traversal (in-order)   ||"<< endl;
    cout<< "|| 5. Tampilkan Secara Traversal (pre-order)  ||"<< endl;
    cout<< "|| 6. Tampilkan Secara Traversal (post-order) ||"<< endl;
    cout<< "|| 7. Tampilkan jarak minimum, jarak maksimum ||"<< endl;
    cout<< "||    tinggi pohon, dan jumlah node           ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 0. Kembali                                 ||"<< endl;
    cout<< "================================================"<< endl;
    pilih = ambilPilihan();
    switch(pilih) {
        case 1:
            // tambahkan codemu disini
            aksiTambahPesanan(T);
            system("pause");
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 2:
            // tambahkan codemu disini
            aksiHapusPesanan(T);
            system("pause");
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 3:
            // tambahkan codemu disini
            aksiCariPesanan(T);
            system("pause");
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 4:
            // tambahkan codemu disini
            aksiTraversal(T, 1);
            system("pause");
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 5:
            // tambahkan codemu disini
            aksiTraversal(T, 2);
            system("pause");
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 6:
            // tambahkan codemu disini
            aksiTraversal(T, 3);
            system("pause");
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 7:
            // tambahkan codemu disini
            aksiInfoPesanan(T);
            system("pause");
            // =================================
            menuFiturUmumPesanan(LD,LP,T);
            break;
        case 0:
            menuFiturUmum(LD,LP,T);
            break;
      default:
        menuFiturUmumPesanan(LD,LP,T);
    }
}

void menuFiturKhusus(ListDriver &LD, ListPenumpang &LP, BST &T)
/* I.S. list driver, list penumpang, dan BST terdefinisi
   F.S. menu fitur khusus ditampilkan dan pilihan pengguna diproses */
{
    system("cls");
    int pilih;
    cout<< "================================================"<< endl;
    cout<< "||      Anter.in - Ojek Online                ||"<< endl;
    cout<< "||        Fitur Khusus                        ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 1. Melakukan pemesanan perjalanan dengan   ||"<< endl;
    cout<< "||    pengemudi dan penumpang tersedia, lalu  ||"<< endl;
    cout<< "||    memperbarui rating, jumlah perjalanan,  ||"<< endl;
    cout<< "||    dan tanggal terakhir dilayani. Pesanan  ||"<< endl;
    cout<< "||    disimpan ke BST berdasarkan jarak.      ||"<< endl;
    cout<< "|| 2. Menampilkan pemesanan perjalanan yang   ||"<< endl;
    cout<< "||    tersimpan di BST (urut jarak).          ||"<< endl;
    cout<< "|| 3. Menampilkan pengemudi dengan pendapatan ||"<< endl;
    cout<< "||    terbanyak beserta jumlah perjalanannya. ||"<< endl;
    cout<< "|| 4. Menampilkan total pendapatan aplikasi   ||"<< endl;
    cout<< "||    dengan potongan pendapatan sebesar 5%.  ||"<< endl;
    cout<< "================================================"<< endl;
    cout<< "|| 0. Kembali                                 ||"<< endl;
    cout<< "================================================"<< endl;
    pilih = ambilPilihan();
    switch(pilih) {
        case 1:
            // tambahkan codemu disini
            pesanPerjalanan(LD, LP, T);
            system("pause");
            // =================================
            menuFiturKhusus(LD,LP,T);
            break;
        case 2:
            // tambahkan codemu disini
            aksiTampilPesananBST(T);
            system("pause");
            // =================================
            menuFiturKhusus(LD,LP,T);
            break;
        case 3:
            // tambahkan codemu disini
            tampilDriverPendapatanTerbanyak(LD, T);
            system("pause");
            // =================================
            menuFiturKhusus(LD,LP,T);
            break;
        case 4:
            // tambahkan codemu disini
            tampilTotalPendapatanAplikasi(T);
            system("pause");
            // =================================
            menuFiturKhusus(LD,LP,T);
            break;
        case 0:
            menu(LD,LP,T);
            break;
      default:
        menuFiturKhusus(LD,LP,T);
    }
}
