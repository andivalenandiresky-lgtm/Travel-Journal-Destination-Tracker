#include "multilist.h"
#include <cctype>
#include <cstdlib>

// ===================== VALIDASI INPUT =====================

// membaca satu kata dari keyboard, program ditutup jika input habis
string bacaToken() {
    string s;
    if (!(cin >> s)) {
        cout << endl << "Input berakhir, program ditutup." << endl;
        exit(0);
    }
    return s;
}

// true jika s berupa bilangan bulat (boleh diawali tanda minus, maksimal 9 digit)
bool adalahInteger(string s) {
    bool valid = true;
    int mulai = 0;
    if (s.size() == 0 || s.size() > 9) {
        valid = false;
    } else {
        if (s[0] == '-') {
            mulai = 1;
        }
        if (mulai == (int)s.size()) {
            valid = false;
        }
        for (int i = mulai; i < (int)s.size() && valid; i++) {
            if (!isdigit((unsigned char)s[i])) {
                valid = false;
            }
        }
    }
    return valid;
}

// true jika s berupa bilangan desimal, contoh: 4.5 atau 5
bool adalahDesimal(string s) {
    bool valid = true;
    int mulai = 0;
    int titik = 0;
    int digit = 0;
    if (s.size() == 0 || s.size() > 8) {
        valid = false;
    } else {
        if (s[0] == '-') {
            mulai = 1;
        }
        for (int i = mulai; i < (int)s.size() && valid; i++) {
            if (s[i] == '.') {
                titik++;
                if (titik > 1) {
                    valid = false;
                }
            } else if (isdigit((unsigned char)s[i])) {
                digit++;
            } else {
                valid = false;
            }
        }
        if (digit == 0) {
            valid = false;
        }
    }
    return valid;
}

// true jika s memuat minimal satu huruf (tidak boleh angka saja)
bool adaHuruf(string s) {
    bool ada = false;
    for (int i = 0; i < (int)s.size(); i++) {
        if (isalpha((unsigned char)s[i])) {
            ada = true;
        }
    }
    return ada;
}

// true jika s hanya berisi huruf dan underscore, minimal ada satu huruf
bool hanyaHuruf(string s) {
    bool valid = adaHuruf(s);
    for (int i = 0; i < (int)s.size(); i++) {
        if (!isalpha((unsigned char)s[i]) && s[i] != '_') {
            valid = false;
        }
    }
    return valid;
}

// membaca bilangan bulat, ulangi sampai input benar-benar angka
int bacaInteger() {
    string s;
    bool valid = false;
    while (!valid) {
        s = bacaToken();
        valid = adalahInteger(s);
        if (!valid) {
            cout << "Input harus berupa angka, ulangi: ";
        }
    }
    return atoi(s.c_str());
}

// membaca bilangan desimal (koma otomatis dianggap titik)
float bacaDesimal() {
    string s;
    bool valid = false;
    while (!valid) {
        s = bacaToken();
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == ',') {
                s[i] = '.';
            }
        }
        valid = adalahDesimal(s);
        if (!valid) {
            cout << "Input harus berupa angka, ulangi: ";
        }
    }
    return (float)atof(s.c_str());
}

// membaca nama trip / nama tempat, tidak boleh angka saja
string bacaNama() {
    string s = bacaToken();
    while (!adaHuruf(s)) {
        cout << "Nama harus memuat huruf, tidak boleh angka saja, ulangi: ";
        s = bacaToken();
    }
    return s;
}

// membaca nama negara, hanya huruf dan underscore
string bacaNegara() {
    string s = bacaToken();
    while (!hanyaHuruf(s)) {
        cout << "Negara hanya boleh berisi huruf, ulangi: ";
        s = bacaToken();
    }
    return s;
}

// ===================== PROGRAM UTAMA =====================

int main() {
    listparent L;
    CreateList(L);
    isiDataDummy(L);
    int pilih = -1;

    while (pilih != 0) {
        cout << endl;
        cout << "===== TRAVEL JOURNAL & DESTINATION TRACKER =====" << endl;
        cout << " 1. Tambah perjalanan" << endl;
        cout << " 2. Hapus perjalanan" << endl;
        cout << " 3. Cari perjalanan" << endl;
        cout << " 4. Tampilkan semua perjalanan" << endl;
        cout << " 5. Tambah destinasi" << endl;
        cout << " 6. Hapus destinasi" << endl;
        cout << " 7. Cari destinasi pada satu perjalanan" << endl;
        cout << " 8. Cari destinasi di semua perjalanan" << endl;
        cout << " 9. Tampilkan destinasi satu perjalanan" << endl;
        cout << "10. Ubah rating / biaya destinasi" << endl;
        cout << "11. Tampilkan seluruh data" << endl;
        cout << "12. Rekap satu perjalanan" << endl;
        cout << "13. Destinasi dengan rating tertinggi" << endl;
        cout << "14. Destinasi dengan rating terendah" << endl;
        cout << "15. Destinasi dengan biaya terbesar" << endl;
        cout << "16. Destinasi dengan biaya terkecil" << endl;
        cout << "17. Perjalanan dengan biaya terbesar" << endl;
        cout << "18. Perjalanan dengan biaya termurah" << endl;
        cout << " 0. Keluar" << endl;
        cout << "================================================" << endl;
        cout << "Catatan: nama lebih dari satu kata pakai underscore (_)," << endl;
        cout << "         contoh: Bali_Trip, Tanah_Lot" << endl;
        cout << "Pilih menu: ";
        pilih = bacaInteger();
        cout << endl;

        if (pilih == 1) {
            infotypeparent info;
            cout << "Nama trip : ";
            info.namaTrip = bacaNama();
            cout << "Negara    : ";
            info.negara = bacaNegara();
            cout << "Tahun     : ";
            info.tahun = bacaInteger();
            while (info.tahun < 1900 || info.tahun > 2100) {
                cout << "Tahun harus 1900 sampai 2100, ulangi: ";
                info.tahun = bacaInteger();
            }
            if (insertParent(L, createParent(info))) {
                cout << "Perjalanan berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal, nama trip sudah ada." << endl;
            }

        } else if (pilih == 2) {
            string nama;
            address_parent hapus;
            cout << "Nama trip yang dihapus: ";
            nama = bacaToken();
            if (deleteParent(L, nama, hapus)) {
                cout << "Perjalanan " << hapus->info.namaTrip
                     << " beserta destinasinya berhasil dikeluarkan dari list." << endl;
            } else if (ListEmpty(L)) {
                cout << "Data masih kosong." << endl;
            } else {
                cout << "Trip tidak ditemukan." << endl;
            }

        } else if (pilih == 3) {
            string nama;
            cout << "Nama trip yang dicari: ";
            nama = bacaToken();
            address_parent P = findParent(L, nama);
            if (P != nullptr) {
                cout << "Ditemukan: " << P->info.namaTrip << " | "
                     << P->info.negara << " | " << P->info.tahun << endl;
            } else {
                cout << "Trip tidak ditemukan." << endl;
            }

        } else if (pilih == 4) {
            printParent(L);

        } else if (pilih == 5) {
            string nama;
            cout << "Nama trip tujuan: ";
            nama = bacaToken();
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                infotypechild info;
                cout << "Nama tempat  : ";
                info.namaTempat = bacaNama();
                cout << "Rating (1-5) : ";
                info.rating = bacaDesimal();
                while (info.rating < 1 || info.rating > 5) {
                    cout << "Rating harus 1 sampai 5, ulangi: ";
                    info.rating = bacaDesimal();
                }
                cout << "Biaya (Rp)   : ";
                info.biaya = bacaInteger();
                while (info.biaya < 0) {
                    cout << "Biaya tidak boleh negatif, ulangi: ";
                    info.biaya = bacaInteger();
                }
                if (insertChild(P, createChild(info))) {
                    cout << "Destinasi berhasil ditambahkan." << endl;
                } else {
                    cout << "Gagal, destinasi " << info.namaTempat << " sudah ada pada trip "
                         << P->info.namaTrip << "." << endl;
                    cout << "Nama tempat tidak boleh sama dalam satu trip." << endl;
                    cout << "Pakai nama lain atau ubah datanya lewat menu 10." << endl;
                }
            }

        } else if (pilih == 6) {
            string nama;
            cout << "Nama trip: ";
            nama = bacaToken();
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else if (ListEmptyChild(P->lchild)) {
                cout << "Trip ini belum punya destinasi." << endl;
            } else {
                string tempat;
                address_child hapus;
                cout << "Nama tempat yang dihapus: ";
                tempat = bacaToken();
                if (deleteChild(P, tempat, hapus)) {
                    cout << "Destinasi " << hapus->info.namaTempat
                         << " berhasil dikeluarkan dari trip." << endl;
                } else {
                    cout << "Destinasi tidak ditemukan." << endl;
                }
            }

        } else if (pilih == 7) {
            string nama;
            cout << "Nama trip: ";
            nama = bacaToken();
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                string tempat;
                cout << "Nama tempat yang dicari: ";
                tempat = bacaToken();
                address_child C = findChild(P, tempat);
                if (C != nullptr) {
                    cout << "Ditemukan: " << C->info.namaTempat << " | rating "
                         << C->info.rating << " | biaya Rp" << C->info.biaya << endl;
                } else {
                    cout << "Destinasi tidak ditemukan pada trip ini." << endl;
                }
            }

        } else if (pilih == 8) {
            if (ListEmpty(L)) {
                cout << "Data masih kosong." << endl;
            } else {
                string tempat;
                cout << "Nama tempat yang dicari: ";
                tempat = bacaToken();
                cariDestinasiDiSemuaTrip(L, tempat);
            }

        } else if (pilih == 9) {
            string nama;
            cout << "Nama trip: ";
            nama = bacaToken();
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                printChild(P);
            }

        } else if (pilih == 10) {
            string nama;
            cout << "Nama trip: ";
            nama = bacaToken();
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                string tempat;
                cout << "Nama tempat yang diubah: ";
                tempat = bacaToken();
                address_child C = findChild(P, tempat);
                if (C == nullptr) {
                    cout << "Destinasi tidak ditemukan pada trip ini." << endl;
                } else {
                    int ubah;
                    float ratingBaru = C->info.rating;
                    int biayaBaru = C->info.biaya;
                    cout << "1. Ubah rating" << endl;
                    cout << "2. Ubah biaya" << endl;
                    cout << "Pilih: ";
                    ubah = bacaInteger();
                    if (ubah == 1) {
                        cout << "Rating baru (1-5): ";
                        ratingBaru = bacaDesimal();
                        while (ratingBaru < 1 || ratingBaru > 5) {
                            cout << "Rating harus 1 sampai 5, ulangi: ";
                            ratingBaru = bacaDesimal();
                        }
                        updateChild(P, tempat, ratingBaru, biayaBaru);
                        cout << "Data destinasi berhasil diubah." << endl;
                    } else if (ubah == 2) {
                        cout << "Biaya baru (Rp): ";
                        biayaBaru = bacaInteger();
                        while (biayaBaru < 0) {
                            cout << "Biaya tidak boleh negatif, ulangi: ";
                            biayaBaru = bacaInteger();
                        }
                        updateChild(P, tempat, ratingBaru, biayaBaru);
                        cout << "Data destinasi berhasil diubah." << endl;
                    } else {
                        cout << "Pilihan tidak tersedia." << endl;
                    }
                }
            }

        } else if (pilih == 11) {
            printAll(L);

        } else if (pilih == 12) {
            string nama;
            cout << "Nama trip: ";
            nama = bacaToken();
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                cout << "Jumlah destinasi : " << nbListChild(P->lchild) << endl;
                cout << "Total biaya      : Rp" << totalBiaya(P) << endl;
                cout << "Rata-rata rating : " << avgRating(P) << endl;
            }

        } else if (pilih == 13) {
            destinasiTerbaik(L);

        } else if (pilih == 14) {
            destinasiTerendah(L);

        } else if (pilih == 15) {
            destinasiTermahal(L);

        } else if (pilih == 16) {
            destinasiTermurah(L);

        } else if (pilih == 17) {
            tripTermahal(L);

        } else if (pilih == 18) {
            tripTermurah(L);

        } else if (pilih == 0) {
            cout << "Terima kasih." << endl;

        } else {
            cout << "Menu tidak tersedia." << endl;
        }
    }

    return 0;
}
