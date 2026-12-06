#include <iostream>
#include "interface.h"
#include "dummy.h"

using namespace std;

int main()
/* I.S. program mulai dijalankan
   F.S. data dummy dimuat dan menu utama dijalankan */
{
    ListDriver LD = {};
    ListPenumpang LP = {};
    BST T = {};

    CreateList(LD);
    CreateList(LP);
    CreateBST(T);

    loadDummy(LD, LP);
    dummyPesanan(LD, T);

    menu(LD, LP, T);
}
