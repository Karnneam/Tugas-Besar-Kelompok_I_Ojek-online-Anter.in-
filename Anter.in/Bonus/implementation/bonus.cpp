#include "../header/bonus.h"

int totalLayananPenumpang(ListDriver LD, string idPenumpang){
    int total = 0;
    addressD D = LD.first;
    while (D != nullptr){
        addressHL R = findElm(D->LHL, idPenumpang);
        if (R != nullptr){
            total = total + R->info.jumlahPerjalanan;
        }
        D = D->next;
    }
    return total;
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

void tampilHistoriDriverBST(addressNodePesanan root, string idDriver, int &jumlah){
    if (root != nullptr){
        tampilHistoriDriverBST(root->left, idDriver, jumlah);
        if (root->info.idDriver == idDriver){
            showInfo(root);
            jumlah++;
        }
        tampilHistoriDriverBST(root->right, idDriver, jumlah);
    }
}

void tampilHistoriPenumpangBST(addressNodePesanan root, string idPenumpang, int &jumlah){
    if (root != nullptr){
        tampilHistoriPenumpangBST(root->left, idPenumpang, jumlah);
        if (root->info.idPenumpang == idPenumpang){
            showInfo(root);
            jumlah++;
        }
        tampilHistoriPenumpangBST(root->right, idPenumpang, jumlah);
    }
}

void tampilPenumpangLayananTerbanyak(ListDriver LD, ListPenumpang LP){
    if (isEmpty(LP)){
        cout << "Belum ada data penumpang.\n";
    } else {
        int terbanyak = 0;
        addressP P = LP.first;
        while (P != nullptr){
            int total = totalLayananPenumpang(LD, P->info.idPenumpang);
            if (total > terbanyak){
                terbanyak = total;
            }
            P = P->next;
        }

        if (terbanyak == 0){
            cout << "Belum ada penggunaan layanan oleh penumpang.\n";
        } else {
            cout << "Penumpang dengan penggunaan layanan terbanyak:\n";
            P = LP.first;
            while (P != nullptr){
                if (totalLayananPenumpang(LD, P->info.idPenumpang) == terbanyak){
                    cout << "ID penumpang       : " << P->info.idPenumpang << "\n";
                    cout << "Nama               : " << P->info.nama << "\n";
                    cout << "No. telepon        : " << P->info.noTelepon << "\n";
                    cout << "Jumlah perjalanan  : " << terbanyak << "x\n\n";
                }
                P = P->next;
            }
        }
    }
}

void tampilRataRataTarifDriver(ListDriver LD, BST T){
    if (isEmpty(LD)){
        cout << "Belum ada data pengemudi.\n";
    } else {
        cout << "Rata-rata tarif perjalanan setiap pengemudi:\n";
        addressD D = LD.first;
        int no = 1;
        while (D != nullptr){
            int jumlah = jumlahPesananDriver(T.root, D->info.idDriver);
            int total = totalTarifDriver(T.root, D->info.idDriver);
            cout << no << ". [" << D->info.idDriver << "] " << D->info.nama
                 << " | " << D->info.noKendaraan << " (" << D->info.jenisKendaraan << ")";
            if (jumlah == 0){
                cout << " | belum ada perjalanan (rata-rata: Rp 0)\n";
            } else {
                int rataRata = total / jumlah;
                cout << " | " << jumlah << "x perjalanan"
                     << " | total: Rp " << total
                     << " | rata-rata: Rp " << rataRata << "\n";
            }
            D = D->next;
            no++;
        }
    }
}

void tampilHistoriLayanan(ListDriver LD, ListPenumpang LP, BST T){
    if (isEmpty(T)){
        cout << "Belum ada histori pesanan perjalanan di BST.\n";
    } else {
        int pilih = 0;
        cout << "Tampilkan histori penggunaan layanan berdasarkan:\n";
        cout << "1. Pengemudi\n";
        cout << "2. Penumpang\n";
        cout << "Pilih : ";
        cin >> pilih;

        if (pilih == 1){
            if (isEmpty(LD)){
                cout << "Belum ada data pengemudi.\n";
            } else {
                string idDriver;
                cout << "ID driver : ";
                cin >> idDriver;
                addressD D = findElm(LD, idDriver);
                if (D == nullptr){
                    cout << "Driver dengan ID " << idDriver << " tidak ditemukan.\n";
                } else {
                    cout << "Histori layanan pengemudi [" << D->info.idDriver << "] " << D->info.nama << ":\n";
                    int jumlah = 0;
                    tampilHistoriDriverBST(T.root, idDriver, jumlah);
                    if (jumlah == 0){
                        cout << "(belum ada histori perjalanan untuk pengemudi ini)\n";
                    }
                }
            }
        } else if (pilih == 2){
            if (isEmpty(LP)){
                cout << "Belum ada data penumpang.\n";
            } else {
                string idPenumpang;
                cout << "ID penumpang : ";
                cin >> idPenumpang;
                addressP P = findElm(LP, idPenumpang);
                if (P == nullptr){
                    cout << "Penumpang dengan ID " << idPenumpang << " tidak ditemukan.\n";
                } else {
                    cout << "Histori layanan penumpang [" << P->info.idPenumpang << "] " << P->info.nama << ":\n";
                    int jumlah = 0;
                    tampilHistoriPenumpangBST(T.root, idPenumpang, jumlah);
                    if (jumlah == 0){
                        cout << "(belum ada histori perjalanan untuk penumpang ini)\n";
                    }
                }
            }
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
}
