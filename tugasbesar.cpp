#include <iostream>
#include <string>
#include "tugasbesar.h"

void createListPasien(ListPasien &L) {
    first(L) = NULL;
}

void createListDokter(ListDokter &L) {
    first(L) = NULL;
    last(L) = NULL;
}

void createListRelasi(ListRelasi &L) {
    first(L) = NULL;
}

void insertPasien(ListPasien &L, elmPasien* P) {
    next(P) = first(L);
    first(L) = P;
}

void insertDokter(ListDokter &L, elmDokter* D) {
    if (first(L) == NULL) {
        first(L) = D;
        last(L) = D;
        next(D) = NULL;
        prev(D) = NULL;
    } else {
        next(D) = first(L);
        prev(first(L)) = D;
        first(L) = D;
    }
}

void insertRelasi(ListRelasi &L, elmRelasi* R) {
    next(R) = first(L);
    first(L) = R;

    // Update status dokter
    elmDokter* dokter = info(R).dokter;
    int count = 0;
    elmRelasi* temp = first(L);
    while (temp != NULL) {
        if (info(temp).dokter == dokter) {
            count++;
        }
        temp = next(temp);
    }
    if (count > 3) {
        info(dokter).status = "unavailable";
    } else {
        info(dokter).status = "available";
    }
}

void deletefirstPasien(ListPasien &L, elmPasien* &P) {
    if (first(L) == NULL) {
        cout << "DAFTAR PASIEN KOSONG" << endl;
    } else if (next(first(L)) == NULL) {
        P = first(L);
        first(L) = NULL;
    } else {
        P = first(L);
        first(L) = next(first(L));
        next(P) = NULL;
    }
}

void deletelastPasien(ListPasien &L, elmPasien* &P) {
    if (first(L) == NULL) {
        cout << "DAFTAR PASIEN KOSONG" << endl;
    } else {
        elmPasien* Q = first(L);
        if (next(Q) == NULL) {
            P = Q;
            first(L) = NULL;
        } else {
            while (next(next(Q)) != NULL) {
                Q = next(Q);
            }
            P = next(Q);
            next(Q) = NULL;
        }
    }
}

void deleteafterPasien(ListPasien &L, elmPasien* prec, elmPasien* &P) {
    if (first(L) == NULL) {
        cout << "DAFTAR PASIEN KOSONG" << endl;
    } else if (next(prec) == NULL) {
        cout << "DATA PASIEN TIDAK DITEMUKAN" << endl;
    } else if (next(next(prec)) == NULL) {
        P = next(prec);
        next(prec) = NULL;
    } else {
        P = next(prec);
        next(prec) = next(P);
        next(P) = NULL;
    }
}

void deletefirstDokter(ListDokter &L, elmDokter* &P) {
    if (first(L) == NULL) {
        cout << "DAFTAR DOKTER KOSONG" << endl;
    } else if (next(first(L)) == NULL) {
        P = first(L);
        first(L) = NULL;
        last(L) = NULL;
    } else {
        P = first(L);
        first(L) = next(first(L));
        prev(first(L)) = NULL;
        next(P) = NULL;
    }
}

void deletelastDokter(ListDokter &L, elmDokter* &P) {
    if (last(L) == NULL) {
        cout << "DAFTAR DOKTER KOSONG" << endl;
    } else {
        P = last(L);
        if (prev(P) == NULL) {
            first(L) = NULL;
            last(L) = NULL;
        } else {
            last(L) = prev(P);
            next(last(L)) = NULL;
        }
        prev(P) = NULL;
    }
}

void deleteafterDokter(ListDokter &L, elmDokter* prec, elmDokter* &P) {
    if (prec != NULL && next(prec) != NULL) {
        P = next(prec);
        next(prec) = next(P);
        if (next(P) != NULL) {
            prev(next(P)) = prec;
        } else {
            last(L) = prec;
        }
        next(P) = NULL;
        prev(P) = NULL;
    }
}

void deletefirstRelasi(ListRelasi &L, elmRelasi* &R) {
    if (first(L) == NULL) {
        cout << "DAFTAR RELASI KOSONG" << endl;
    } else if (next(first(L)) == NULL) {
        R = first(L);
        first(L) = NULL;
    } else {
        R = first(L);
        first(L) = next(first(L));
        next(R) = NULL;
    }
}

void deletelastRelasi(ListRelasi &L, elmRelasi* &R) {
    if (first(L) == NULL) {
        cout << "DAFTAR RELASI KOSONG" << endl;
    } else {
        elmRelasi* Q = first(L);
        if (next(Q) == NULL) {
            R = Q;
            first(L) = NULL;
        } else {
            while (next(next(Q)) != NULL) {
                Q = next(Q);
            }
            R = next(Q);
            next(Q) = NULL;
        }
    }
}

void deleteafterRelasi(ListRelasi &L, elmRelasi* prec, elmRelasi* &R) {
    if (first(L) == NULL) {
        cout << "DAFTAR RELASI KOSONG" << endl;
    } else if (next(prec) == NULL) {
        cout << "DATA RELASI TIDAK DITEMUKAN" << endl;
    } else if (next(next(prec)) == NULL) {
        R = next(prec);
        next(prec) = NULL;
    } else {
        R = next(prec);
        next(prec) = next(R);
        next(R) = NULL;
    }
}

void findDokter(ListDokter &L, elmDokter* &D, int ID) {
    D = first(L);
    while (D != NULL && info(D).ID != ID) {
        D = next(D);
    }
}

void findPasien(ListPasien &L, elmPasien* &P, int ID) {
    P = first(L);
    while (P != NULL && info(P).ID != ID) {
        P = next(P);
    }
}

void findRelasi(ListRelasi &L, elmRelasi* &R, int pasienID, int dokterID) {
    R = first(L);
    while (R != NULL) {
        if (info(R).pasien->info.ID == pasienID && info(R).dokter->info.ID == dokterID) {
            return;
        }
        R = next(R);
    }
}

void printListPasien(ListPasien L) {
    elmPasien* P = first(L);
    if (P == NULL) {
        cout << "DAFTAR PASIEN KOSONG" << endl;
    } else {
        while (P != NULL) {
            cout << "ID: " << info(P).ID << ", Nama: " << info(P).nama << endl;
            P = next(P);
        }
    }
}

void printListDokter(ListDokter L) {
    elmDokter* D = first(L);
    if (D == NULL) {
        cout << "DAFTAR DOKTER KOSONG" << endl;
    } else {
        while (D != NULL) {
            cout << "ID: " << info(D).ID << ", Nama: " << info(D).nama << ", Spesialis: " << info(D).spesialis << ", Status: " << info(D).status << endl;
            D = next(D);
        }
    }
}

void printListRelasi(ListRelasi L) {
    elmRelasi* R = first(L);
    if (R == NULL) {
        cout << "DAFTAR RELASI KOSONG" << endl;
    } else {
        while (R != NULL) {
            cout << "Pasien: " << info(R).pasien->info.nama << ", Dokter: " << info(R).dokter->info.nama << endl;
            R = next(R);
        }
    }
}


void MenuUtama (ListDokter &ListDokter, ListPasien &ListPasien, ListRelasi &ListRelasi){
    int pilihan = -1;

        while (pilihan != 0) {
                cout << "\nMenu Klinik:\n";
                cout << "1. Tambah Dokter\n";
                cout << "2. Tambah Pasien dan Relasi\n";
                cout << "3. Cari Dokter\n";
                cout << "4. Cari Pasien\n";
                cout << "5. Tampilkan Semua Dokter\n";
                cout << "6. Tampilkan Semua Pasien\n";
                cout << "7. Tampilkan Semua Relasi\n";
                cout << "0. Keluar\n";
                cout << "Pilihan: ";
                cin >> pilihan;
    }
}

void showDataListDokter(ListDokter L){
    if (first(L) == NULL) {
        cout << "List Dokter Kosong!" << endl;
    } else {
        elmDokter* P = first(L);
        cout << "Menampilkan semua data Dokter:" << endl;

        while (P != NULL) {
            cout << "Nama: " << info(P).nama << endl;
            cout << "ID: " << info(P).ID << endl;
            cout << "Spesialis: " << info(P).spesialis << endl;
            cout << "Status: " << info(P).status << endl;
            cout << "---------------------------------" << endl;
            P = next(P);
        }
    }
}

void showDataListPasien(ListPasien L){
    if (first(L) == NULL) {
        cout << "List Pasien kosong!" << endl;
    } else {
        elmPasien* P = first(L);
        cout << "Menampilkan semua data Pasien:" << endl;

        while (P != NULL) {
            cout << "Nama Pasien: " << info(P).nama << endl;
            cout << "ID Pasien: " << info(P).ID << endl;
            cout << "---------------------------------" << endl;
            P = next(P);
        }
    }
}

void showDataPasienDariDokter(ListDokter L, int id){
 if (first(L) == NULL) {
        cout << "List Dokter kosong!" << endl;
    } else {
        // jika judul atau penulis kosong
        if  (id == NULL) {
            cout << "Input tidak valid! nama dan ID harus diisi." << endl;
        } else {
            elmDokter* P = first(L);
            bool foundDokter = false;
            // Mencari buku dengan judul dan penulis yang sesuai
            while (P != NULL) {
                if (info(P).ID == id) {
                    foundDokter = true;
                    cout << "=========================================" << endl;
                    cout << "Nama: " << info(P).nama << endl;
                    cout << "ID: " << info(P).ID << endl;
                    cout << "Spesialis: " << info(P).spesialis << endl;
                    cout << "Status: " << info(P).status << endl;
                    cout << endl;

                    // Menampilkan data peminjam yang berelasi dengan buku
                    elmRelasi* R = Relasi(P).first;
                    bool foundRelasi = false;

                    while (R != NULL) {
                        cout << "Nama Pasien: " << info(info(R)).nama << endl;
                        cout << "ID Pasien: " << info(info(R)).ID << endl;
                        R = nextRelasi(R);
                        foundRelasi = true;
                    }
                    cout << "=========================================" << endl;

                    if (!foundRelasi) {
                        cout << "Tidak ada pasien yang berelasi dengan DOkter ini." << endl;
                    }
                }
                P = next(P);
            }

            if (!foundDokter) {
                cout << "Dokter dengan ID: " << ID << "' dengan Nama: " << nama << " tidak ditemukan." << endl;
            }
        }
    }


}

void showDataDokterBesertaPasien(ListDokter L);
void showDataPasienBesertaDokter(ListPasien &LP, ListDokter &LD);
void showDataDokterDariPasien (ListPasien &LP, ListDokter &LD, int id);


void HitungRelasiDariSetiapDokter(ListDokter L);
void HtiungRelasiYangDimilikiPasien(ListPasien LP, ListDokter LD, string id);
void HitungPasienYangTidakBerelasi(ListPasien LP, ListDokter LB);
void EditRelasiDariParent (ListDokter &LD, ListPasien &LP, int Dokter, int Pasien);

