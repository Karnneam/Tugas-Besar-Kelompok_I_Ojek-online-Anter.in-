#include "../header/pesananBST.h"

void printInfo(addressNodePesanan P){
    if (P != nullptr){
        cout << "Jarak " << P->info.jarak << " km"
             << " | " << P->info.idDriver << " -> " << P->info.idPenumpang
             << " | " << P->info.tanggal
             << " | " << P->info.lokasiJemput << " -> " << P->info.lokasiTujuan
             << " | Rp " << P->info.tarif
             << " | rating " << P->info.ratingPerjalanan << "\n";
    }
}

void deleteNode(BST &T, addressNodePesanan &P){
    addressNodePesanan par = nullptr;
    addressNodePesanan cur = nullptr;
    if (P != nullptr){
        cur = T.root;
    }

    while (cur != nullptr && cur != P){
        par = cur;
        if (isBefore(P->info, cur->info)){
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }

    if (cur != nullptr){
        addressNodePesanan pengganti;
        if (P->left == nullptr){
            pengganti = P->right;
        } else if (P->right == nullptr){
            pengganti = P->left;
        } else {
            addressNodePesanan parSucc = P;
            addressNodePesanan succ = P->right;
            while (succ->left != nullptr){
                parSucc = succ;
                succ = succ->left;
            }
            if (parSucc != P){
                parSucc->left = succ->right;
                succ->right = P->right;
            }
            succ->left = P->left;
            pengganti = succ;
        }

        if (par == nullptr){
            T.root = pengganti;
        } else if (par->left == P){
            par->left = pengganti;
        } else {
            par->right = pengganti;
        }

        P->left = nullptr;
        P->right = nullptr;
    }
}

void deleteNodeByKey(BST &T, float jarak){
    addressNodePesanan P = findNode(T, jarak);
    if (P != nullptr){
        deleteNode(T, P);
        dealokasi(P);
    }
}

void inOrder(addressNodePesanan root){
    if (root != nullptr){
        inOrder(root->left);
        printInfo(root);
        inOrder(root->right);
    }
}

void preOrder(addressNodePesanan root){
    if (root != nullptr){
        printInfo(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(addressNodePesanan root){
    if (root != nullptr){
        postOrder(root->left);
        postOrder(root->right);
        printInfo(root);
    }
}

addressNodePesanan findMin(BST T){
    addressNodePesanan cur = T.root;
    while (cur != nullptr && cur->left != nullptr){
        cur = cur->left;
    }
    return cur;
}

addressNodePesanan findMax(BST T){
    addressNodePesanan cur = T.root;
    while (cur != nullptr && cur->right != nullptr){
        cur = cur->right;
    }
    return cur;
}

int countNode(addressNodePesanan root){
    if (root == nullptr){
        return 0;
    }
    return 1 + countNode(root->left) + countNode(root->right);
}

void inputData(infotypeBST &data){
    cout << "ID driver               : ";
    cin >> data.idDriver;
    cout << "ID penumpang            : ";
    cin >> data.idPenumpang;
    cout << "Tanggal (DD-MM-YYYY)    : ";
    cin >> data.tanggal;
    cout << "Lokasi penjemputan      : ";
    cin >> data.lokasiJemput;
    cout << "Lokasi tujuan           : ";
    cin >> data.lokasiTujuan;
    cout << "Jarak (km)              : ";
    cin >> data.jarak;
    data.tarif = hitungTarif(data.jarak);
    cout << "Tarif (otomatis)        : Rp " << data.tarif << "\n";
    cout << "Rating perjalanan (0-5) : ";
    cin >> data.ratingPerjalanan;
}
