#include "multilist.h"

bool ListEmpty(listparent L) {
    return (L.first == nullptr);
}

bool ListEmptyChild(listchild L) {
    return (L.first == nullptr);
}

void CreateList(listparent &L) {
    L.first = nullptr;
    L.last = nullptr;
}

void CreateListChild(listchild &L) {
    L.first = nullptr;
    L.last = nullptr;
}

address_parent createParent(infotypeparent X) {
    address_parent P = new elemen_list_parent;
    P->info = X;
    P->next = nullptr;
    P->prev = nullptr;
    CreateListChild(P->lchild);
    return P;
}

address_child createChild(infotypechild X) {
    address_child P = new elemen_list_child;
    P->info = X;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void dealokasiParent(address_parent &P) {
    address_child C;
    while (!ListEmptyChild(P->lchild)) {
        delFirstChild(P->lchild, C);
        dealokasiChild(C);
    }
    P->next = nullptr;
    P->prev = nullptr;
    delete P;
    P = nullptr;
}

void dealokasiChild(address_child &P) {
    P->next = nullptr;
    P->prev = nullptr;
    delete P;
    P = nullptr;
}

address_parent findParent(listparent L, string namaTrip){
    address_parent P = L.first;
    while (P != nullptr && P->info.namaTrip != namaTrip){
        P = P->next;
    }
    return P;
}

address_child findChild(address_parent P, string namaTempat){
    address_child Q = P->lchild.first;
    while (Q != nullptr && Q->info.namaTempat != namaTempat){
        Q = Q->next;
    }
    return Q;
}

void insertLast(listparent &L, address_parent P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertLastChild(listchild &L, address_child P) {
    if (ListEmptyChild(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

bool insertParent(listparent &L, address_parent P) {
    bool berhasil = false;
    if (findParent(L, P->info.namaTrip) == nullptr) {
        insertLast(L, P);
        berhasil = true;
    }
    return berhasil;
}

bool insertChild(address_parent P, address_child C) {
    bool berhasil = false;
    if (findChild(P, C->info.namaTempat) == nullptr) {
        insertLastChild(P->lchild, C);
        berhasil = true;
    }
    return berhasil;
}

void delFirst(listparent &L, address_parent &P) {
    P = L.first;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.first = P->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    }
}

void delLast(listparent &L, address_parent &P) {
    P = L.last;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.last = P->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }
}

void delAfter(listparent &L, address_parent &P, address_parent Prec) {
    P = Prec->next;
    Prec->next = P->next;
    P->next->prev = Prec;
    P->next = nullptr;
    P->prev = nullptr;
}

void delFirstChild(listchild &L, address_child &P) {
    P = L.first;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.first = P->next;
        L.first->prev = nullptr;
        P->next = nullptr;
    }
}

void delLastChild(listchild &L, address_child &P) {
    P = L.last;
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else {
        L.last = P->prev;
        L.last->next = nullptr;
        P->prev = nullptr;
    }
}

void delAfterChild(listchild &L, address_child &P, address_child Prec) {
    P = Prec->next;
    Prec->next = P->next;
    P->next->prev = Prec;
    P->next = nullptr;
    P->prev = nullptr;
}

bool deleteParent(listparent &L, string namaTrip, address_parent &P) {
    bool berhasil = false;
    address_parent Q = findParent(L, namaTrip);

    P = nullptr;
    if (Q != nullptr) {
        if (Q == L.first) {
            delFirst(L, P);
        } else if (Q == L.last) {
            delLast(L, P);
        } else {
            delAfter(L, P, Q->prev);
        }
        berhasil = true;
    }
    return berhasil;
}

bool deleteChild(address_parent P, string namaTempat, address_child &C) {
    bool berhasil = false;
    address_child Q = findChild(P, namaTempat);

    C = nullptr;
    if (Q != nullptr) {
        if (Q == P->lchild.first) {
            delFirstChild(P->lchild, C);
        } else if (Q == P->lchild.last) {
            delLastChild(P->lchild, C);
        } else {
            delAfterChild(P->lchild, C, Q->prev);
        }
        berhasil = true;
    }
    return berhasil;
}

bool updateChild(address_parent P, string namaTempat, float ratingBaru, int biayaBaru) {
    bool berhasil = false;
    address_child C = findChild(P, namaTempat);

    if (C != nullptr) {
        C->info.rating = ratingBaru;
        C->info.biaya = biayaBaru;
        berhasil = true;
    }
    return berhasil;
}

void printParent(listparent L) {
    if (ListEmpty(L)) {
        cout << "Data perjalanan masih kosong." << endl;
    } else {
        address_parent P = L.first;
        int no = 1;
        while (P != nullptr) {
            cout << no << ". " << P->info.namaTrip << " | "
                 << P->info.negara << " | " << P->info.tahun << endl;
            P = P->next;
            no++;
        }
    }
}

void printChild(address_parent P) {
    if (ListEmptyChild(P->lchild)) {
        cout << "   (belum ada destinasi)" << endl;
    } else {
        address_child Q = P->lchild.first;
        int no = 1;
        while (Q != nullptr) {
            cout << "   " << no << ". " << Q->info.namaTempat
                 << " | rating " << Q->info.rating
                 << " | biaya Rp" << Q->info.biaya << endl;
            Q = Q->next;
            no++;
        }
    }
}

void printAll(listparent L) {
    if (ListEmpty(L)) {
        cout << "Data perjalanan masih kosong." << endl;
    } else {
        address_parent P = L.first;
        int no = 1;
        while (P != nullptr) {
            cout << "[" << no << "] " << P->info.namaTrip << " | "
                 << P->info.negara << " | " << P->info.tahun << endl;
            printChild(P);
            P = P->next;
            no++;
        }
    }
}

int nbListChild(listchild L) {
    int jumlah = 0;
    address_child Q = L.first;
    while (Q != nullptr) {
        jumlah++;
        Q = Q->next;
    }
    return jumlah;
}

int totalBiaya(address_parent P) {
    int total = 0;
    address_child Q = P->lchild.first;
    while (Q != nullptr) {
        total = total + Q->info.biaya;
        Q = Q->next;
    }
    return total;
}

float avgRating(address_parent P) {
    float total = 0;
    int jumlah = nbListChild(P->lchild);
    address_child Q = P->lchild.first;
    while (Q != nullptr) {
        total = total + Q->info.rating;
        Q = Q->next;
    }
    if (jumlah == 0) {
        return 0;
    }
    return total / jumlah;
}

void destinasiTerbaik(listparent L) {
    float maks = 0;
    bool ada = false;
    address_parent P = L.first;

    while (P != nullptr) {
        address_child Q = P->lchild.first;
        while (Q != nullptr) {
            if (ada == false || Q->info.rating > maks) {
                maks = Q->info.rating;
                ada = true;
            }
            Q = Q->next;
        }
        P = P->next;
    }

    if (ada == false) {
        cout << "Belum ada destinasi." << endl;
    } else {
        cout << "Destinasi dengan rating tertinggi (" << maks << "):" << endl;
        P = L.first;
        while (P != nullptr) {
            address_child Q = P->lchild.first;
            while (Q != nullptr) {
                if (Q->info.rating == maks) {
                    cout << "- " << Q->info.namaTempat << " pada trip "
                         << P->info.namaTrip << endl;
                }
                Q = Q->next;
            }
            P = P->next;
        }
    }
}

void destinasiTerendah(listparent L) {
    float mini = 0;
    bool ada = false;
    address_parent P = L.first;

    while (P != nullptr) {
        address_child Q = P->lchild.first;
        while (Q != nullptr) {
            if (ada == false || Q->info.rating < mini) {
                mini = Q->info.rating;
                ada = true;
            }
            Q = Q->next;
        }
        P = P->next;
    }

    if (ada == false) {
        cout << "Belum ada destinasi." << endl;
    } else {
        cout << "Destinasi dengan rating terendah (" << mini << "):" << endl;
        P = L.first;
        while (P != nullptr) {
            address_child Q = P->lchild.first;
            while (Q != nullptr) {
                if (Q->info.rating == mini) {
                    cout << "- " << Q->info.namaTempat << " pada trip "
                         << P->info.namaTrip << endl;
                }
                Q = Q->next;
            }
            P = P->next;
        }
    }
}

void destinasiTermahal(listparent L) {
    int maks = 0;
    bool ada = false;
    address_parent P = L.first;

    while (P != nullptr) {
        address_child Q = P->lchild.first;
        while (Q != nullptr) {
            if (ada == false || Q->info.biaya > maks) {
                maks = Q->info.biaya;
                ada = true;
            }
            Q = Q->next;
        }
        P = P->next;
    }

    if (ada == false) {
        cout << "Belum ada destinasi." << endl;
    } else {
        cout << "Destinasi dengan biaya terbesar (Rp" << maks << "):" << endl;
        P = L.first;
        while (P != nullptr) {
            address_child Q = P->lchild.first;
            while (Q != nullptr) {
                if (Q->info.biaya == maks) {
                    cout << "- " << Q->info.namaTempat << " pada trip "
                         << P->info.namaTrip << endl;
                }
                Q = Q->next;
            }
            P = P->next;
        }
    }
}

void destinasiTermurah(listparent L) {
    int mini = 0;
    bool ada = false;
    address_parent P = L.first;

    while (P != nullptr) {
        address_child Q = P->lchild.first;
        while (Q != nullptr) {
            if (ada == false || Q->info.biaya < mini) {
                mini = Q->info.biaya;
                ada = true;
            }
            Q = Q->next;
        }
        P = P->next;
    }

    if (ada == false) {
        cout << "Belum ada destinasi." << endl;
    } else {
        cout << "Destinasi dengan biaya terkecil (Rp" << mini << "):" << endl;
        P = L.first;
        while (P != nullptr) {
            address_child Q = P->lchild.first;
            while (Q != nullptr) {
                if (Q->info.biaya == mini) {
                    cout << "- " << Q->info.namaTempat << " pada trip "
                         << P->info.namaTrip << endl;
                }
                Q = Q->next;
            }
            P = P->next;
        }
    }
}

void tripTermahal(listparent L) {
    if (ListEmpty(L)) {
        cout << "Data perjalanan masih kosong." << endl;
    } else {
        int maks = 0;
        address_parent P = L.first;
        while (P != nullptr) {
            if (totalBiaya(P) > maks) {
                maks = totalBiaya(P);
            }
            P = P->next;
        }

        if (maks == 0) {
            cout << "Belum ada biaya tercatat, total biaya semua perjalanan Rp0." << endl;
        } else {
            cout << "Trip termahal dengan total biaya Rp" << maks << ":" << endl;
            P = L.first;
            while (P != nullptr) {
                if (totalBiaya(P) == maks) {
                    cout << "- " << P->info.namaTrip << endl;
                }
                P = P->next;
            }
        }
    }
}

void tripTermurah(listparent L) {
    int mini = 0;
    bool ada = false;
    address_parent P = L.first;

    while (P != nullptr) {
        if (ListEmptyChild(P->lchild) == false) {
            if (ada == false || totalBiaya(P) < mini) {
                mini = totalBiaya(P);
                ada = true;
            }
        }
        P = P->next;
    }

    if (ada == false) {
        cout << "Belum ada perjalanan yang memiliki destinasi." << endl;
    } else {
        cout << "Trip termurah dengan total biaya Rp" << mini << ":" << endl;
        P = L.first;
        while (P != nullptr) {
            if (ListEmptyChild(P->lchild) == false && totalBiaya(P) == mini) {
                cout << "- " << P->info.namaTrip << endl;
            }
            P = P->next;
        }
    }
}

void cariDestinasiDiSemuaTrip(listparent L, string namaTempat) {
    int ketemu = 0;
    address_parent P = L.first;
    while (P != nullptr) {
        address_child Q = findChild(P, namaTempat);
        if (Q != nullptr) {
            cout << "Ditemukan di trip " << P->info.namaTrip << " | rating "
                 << Q->info.rating << " | biaya Rp" << Q->info.biaya << endl;
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "Destinasi tidak ditemukan di trip manapun." << endl;
    }
}

void tambahDestinasi(address_parent P, string namaTempat, float rating, int biaya) {
    infotypechild a;
    a.namaTempat = namaTempat;
    a.rating = rating;
    a.biaya = biaya;
    insertChild(P, createChild(a));
}

void isiDataDummy(listparent &L) {
    infotypeparent p;

    p.namaTrip = "Bali_Trip";
    p.negara = "Indonesia";
    p.tahun = 2024;
    address_parent A = createParent(p);
    insertParent(L, A);

    p.namaTrip = "Tokyo_Trip";
    p.negara = "Jepang";
    p.tahun = 2025;
    address_parent B = createParent(p);
    insertParent(L, B);

    p.namaTrip = "Seoul_Trip";
    p.negara = "Korea_Selatan";
    p.tahun = 2025;
    address_parent C = createParent(p);
    insertParent(L, C);

    tambahDestinasi(B, "Shibuya", 4.5, 0);
    tambahDestinasi(B, "Asakusa", 4.9, 30000);
    tambahDestinasi(B, "Tokyo_Skytree", 4.7, 200000);
    tambahDestinasi(B, "Museum_Nasional", 4.3, 10000);

    tambahDestinasi(C, "Namsan_Tower", 4.7, 120000);
    tambahDestinasi(C, "Gyeongbokgung", 4.9, 60000);
    tambahDestinasi(C, "Myeongdong", 4.3, 0);
    tambahDestinasi(C, "Lotte_World", 4.6, 450000);
    tambahDestinasi(C, "Museum_Nasional", 4.5, 0);
}
