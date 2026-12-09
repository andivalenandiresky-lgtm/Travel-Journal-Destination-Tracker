#include <iostream>
#include "multilist.h"

bool cekHuruf(string s) {
    bool adaHuruf = false;
    for (int i = 0; s[i] != '\0'; i++) {
        if ((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z')) {
            adaHuruf = true;
        } else if (s[i] != '_') {
            return false;
        }
    }
    return adaHuruf;
}

bool cekAngka(string s) {
    if (s == "") {
        return false;
    }
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

int keAngka(string s) {
    int hasil = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        hasil = hasil * 10 + (s[i] - '0');
        if (hasil > 2100) {
            return hasil;
        }
    }
    return hasil;
}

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
        cin >> pilih;
        cout << endl;

        if (pilih == 1) {
            infotypeparent info;
            cout << "Nama trip : ";
            cin >> info.namaTrip;
            while (!cekHuruf(info.namaTrip)) {
                cout << "Nama trip harus berupa huruf (boleh pakai '_'), ulangi: ";
                cin >> info.namaTrip;
            }
            cout << "Negara    : ";
            cin >> info.negara;
            while (!cekHuruf(info.negara)) {
                cout << "Negara harus berupa huruf (boleh pakai '_'), ulangi: ";
                cin >> info.negara;
            }
            string inputTahun;
            cout << "Tahun     : ";
            cin >> inputTahun;
            while (!cekAngka(inputTahun) || keAngka(inputTahun) < 1900 || keAngka(inputTahun) > 2100) {
                cout << "Tahun harus berupa angka 1900 sampai 2100, ulangi: ";
                cin >> inputTahun;
            }
            info.tahun = keAngka(inputTahun);
            if (insertParent(L, createParent(info))) {
                cout << "Perjalanan berhasil ditambahkan." << endl;
            } else {
                cout << "Gagal, nama trip sudah ada." << endl;
            }

        } else if (pilih == 2) {
            string nama;
            address_parent hapus;
            cout << "Nama trip yang dihapus: ";
            cin >> nama;
            if (deleteParent(L, nama, hapus)) {
                cout << "Perjalanan " << hapus->info.namaTrip
                     << " beserta destinasinya berhasil dihapus dari list." << endl;
                dealokasiParent(hapus);
            } else if (ListEmpty(L)) {
                cout << "Data masih kosong." << endl;
            } else {
                cout << "Trip tidak ditemukan." << endl;
            }

        } else if (pilih == 3) {
            string nama;
            cout << "Nama trip yang dicari: ";
            cin >> nama;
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
            cin >> nama;
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                infotypechild info;
                cout << "Nama tempat  : ";
                cin >> info.namaTempat;
                cout << "Rating (1-5) : ";
                cin >> info.rating;
                while (info.rating < 1 || info.rating > 5) {
                    cout << "Rating harus 1 sampai 5, ulangi: ";
                    cin >> info.rating;
                }
                cout << "Biaya (Rp)   : ";
                cin >> info.biaya;
                while (info.biaya < 0) {
                    cout << "Biaya tidak boleh negatif, ulangi: ";
                    cin >> info.biaya;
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
            cin >> nama;
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else if (ListEmptyChild(P->lchild)) {
                cout << "Trip ini belum punya destinasi." << endl;
            } else {
                string tempat;
                address_child hapus;
                cout << "Nama tempat yang dihapus: ";
                cin >> tempat;
                if (deleteChild(P, tempat, hapus)) {
                    cout << "Destinasi " << hapus->info.namaTempat
                         << " berhasil dihapus dari trip." << endl;
                    dealokasiChild(hapus);
                } else {
                    cout << "Destinasi tidak ditemukan." << endl;
                }
            }

        } else if (pilih == 7) {
            string nama;
            cout << "Nama trip: ";
            cin >> nama;
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                string tempat;
                cout << "Nama tempat yang dicari: ";
                cin >> tempat;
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
                cin >> tempat;
                cariDestinasiDiSemuaTrip(L, tempat);
            }

        } else if (pilih == 9) {
            string nama;
            cout << "Nama trip: ";
            cin >> nama;
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                printChild(P);
            }

        } else if (pilih == 10) {
            string nama;
            cout << "Nama trip: ";
            cin >> nama;
            address_parent P = findParent(L, nama);
            if (P == nullptr) {
                cout << "Trip tidak ditemukan." << endl;
            } else {
                string tempat;
                cout << "Nama tempat yang diubah: ";
                cin >> tempat;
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
                    cin >> ubah;
                    if (ubah == 1) {
                        cout << "Rating baru (1-5): ";
                        cin >> ratingBaru;
                        while (ratingBaru < 1 || ratingBaru > 5) {
                            cout << "Rating harus 1 sampai 5, ulangi: ";
                            cin >> ratingBaru;
                        }
                        updateChild(P, tempat, ratingBaru, biayaBaru);
                        cout << "Data destinasi berhasil diubah." << endl;
                    } else if (ubah == 2) {
                        cout << "Biaya baru (Rp): ";
                        cin >> biayaBaru;
                        while (biayaBaru < 0) {
                            cout << "Biaya tidak boleh negatif, ulangi: ";
                            cin >> biayaBaru;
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
            cin >> nama;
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
