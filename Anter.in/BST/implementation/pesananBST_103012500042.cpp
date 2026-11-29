<<<<<<< HEAD
#include "../header/pesananBST.h"

void printInfo(addressNodePesanan P){
    if (P == nullptr){
        return;
    }
    cout << "Jarak " << P->info.jarak << " km"
         << " | " << P->info.idDriver << " -> " << P->info.idPenumpang
         << " | " << P->info.tanggal
         << " | " << P->info.lokasiJemput << " -> " << P->info.lokasiTujuan
         << " | Rp " << P->info.tarif
         << " | rating " << P->info.ratingPerjalanan << "\n";
}

bool isBefore(infotypeBST a, infotypeBST b){
    return a.jarak < b.jarak;
}

int hitungTarif(float jarak){
    const int TARIF_MINIMUM = 8000;
    const int TARIF_PER_KM = 2500;
    const float JARAK_MINIMUM = 2.0f;

    if (jarak <= JARAK_MINIMUM){
        return TARIF_MINIMUM;
    }
    int kmTambahan = (int)(jarak - JARAK_MINIMUM);
    if (jarak - JARAK_MINIMUM > (float)kmTambahan){
        kmTambahan++;
    }
    return TARIF_MINIMUM + kmTambahan * TARIF_PER_KM;
}

bool isEmpty(BST T){
    return T.root == nullptr;
}

void CreateBST(BST &T){
    T.root = nullptr;
}

addressNodePesanan createElemen(infotypeBST x){
    addressNodePesanan P = new nodePesanan;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void dealokasi(addressNodePesanan &P){
    delete P;
    P = nullptr;
}

addressNodePesanan findNode(BST T, float jarak){
    addressNodePesanan cur = T.root;
    while (cur != nullptr && cur->info.jarak != jarak){
        if (jarak < cur->info.jarak){
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return cur;
}

void insertNode(BST &T, addressNodePesanan P){
    if (P == nullptr){
        return;
    }
    P->left = nullptr;
    P->right = nullptr;

    if (isEmpty(T)){
        T.root = P;
        return;
    }

    addressNodePesanan cur = T.root;
    bool selesai = false;
    while (!selesai){
        if (isBefore(P->info, cur->info)){
            if (cur->left == nullptr){
                cur->left = P;
                selesai = true;
            } else {
                cur = cur->left;
            }
        } else {
            if (cur->right == nullptr){
                cur->right = P;
                selesai = true;
            } else {
                cur = cur->right;
            }
        }
    }
}

int treeHeight(addressNodePesanan root){
    if (root == nullptr){
        return 0;
    }

    int hKiri = treeHeight(root->left);
    int hKanan = treeHeight(root->right);
    int terbesar;
    if (hKiri > hKanan){
        terbesar = hKiri;
    } else {
        terbesar = hKanan;
    }
    return terbesar + 1;
}
=======

>>>>>>> 49a815b1547a548d5d40dc2d7a129e442b1e9176
