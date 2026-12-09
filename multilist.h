#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED
#include <iostream>
using namespace std;

struct infotypeparent {
    string namaTrip;
    string negara;
    int tahun;
};

struct infotypechild {
    string namaTempat;
    float rating;
    int biaya;
};

typedef struct elemen_list_parent *address_parent;
typedef struct elemen_list_child *address_child;

struct elemen_list_child {
    infotypechild info;
    address_child next;
    address_child prev;
};

struct listchild {
    address_child first;
    address_child last;
};

struct elemen_list_parent {
    infotypeparent info;
    listchild lchild;
    address_parent next;
    address_parent prev;
};

struct listparent {
    address_parent first;
    address_parent last;
};

bool ListEmpty(listparent L);
bool ListEmptyChild(listchild L);
void CreateList(listparent &L);
void CreateListChild(listchild &L);

address_parent createParent(infotypeparent X);
address_child createChild(infotypechild X);
void dealokasiParent(address_parent &P);
/* I.S. P terdefinisi
   F.S. seluruh elemen anak dan memori P dikembalikan ke sistem */
void dealokasiChild(address_child &P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */

address_parent findParent(listparent L, string namaTrip);
address_child findChild(address_parent P, string namaTempat);

void insertLast(listparent &L, address_parent P);
void insertLastChild(listchild &L, address_child P);
bool insertParent(listparent &L, address_parent P);
bool insertChild(address_parent P, address_child C);

void delFirst(listparent &L, address_parent &P);
void delLast(listparent &L, address_parent &P);
void delAfter(listparent &L, address_parent &P, address_parent Prec);
void delFirstChild(listchild &L, address_child &P);
void delLastChild(listchild &L, address_child &P);
void delAfterChild(listchild &L, address_child &P, address_child Prec);
bool deleteParent(listparent &L, string namaTrip, address_parent &P);
bool deleteChild(address_parent P, string namaTempat, address_child &C);

bool updateChild(address_parent P, string namaTempat, float ratingBaru, int biayaBaru);

void printParent(listparent L);
void printChild(address_parent P);
void printAll(listparent L);

int nbListChild(listchild L);
int totalBiaya(address_parent P);
float avgRating(address_parent P);
void destinasiTerbaik(listparent L);
void destinasiTerendah(listparent L);
void destinasiTermahal(listparent L);
void destinasiTermurah(listparent L);
void tripTermahal(listparent L);
void tripTermurah(listparent L);
void cariDestinasiDiSemuaTrip(listparent L, string namaTempat);
void tambahDestinasi(address_parent P, string namaTempat, float rating, int biaya);
void isiDataDummy(listparent &L);

#endif
