#include "tugasbesar.h"
#include <iostream>
#include <string>

#define first(L) L.first
#define last(L) L.last
#define next(P) P->next
#define prev(P) P->prev
#define info(P) P->info

using namespace std;
int main() {
    ListDokter listDokter;
    ListPasien listPasien;
    ListRelasi listRelasi;

    createListDokter(listDokter);
    createListPasien(listPasien);
    createListRelasi(listRelasi);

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

        if (pilihan == 1) {
            Dokter d;
            cout << "\nMasukkan Nama Dokter: ";
            cin >> d.nama;
            cout << "Masukkan ID Dokter: ";
            cin >> d.ID;
            cout << "Masukkan Spesialis Dokter: ";
            cin >> d.spesialis;
            d.status = "available";

            elmDokter *newDokter = new elmDokter;
            info(newDokter) = d;
            next(newDokter) = NULL;
            prev(newDokter) = NULL;
            insertDokter(listDokter, newDokter);

            cout << "Dokter berhasil ditambahkan!\n";
        } else if (pilihan == 2) {
            Pasien p;
            cout << "\nMasukkan Nama Pasien: ";
            cin >> p.nama;
            cout << "Masukkan ID Pasien: ";
            cin >> p.ID;

            elmPasien *newPasien = new elmPasien;
            info(newPasien) = p;
            next(newPasien) = NULL;
            insertPasien(listPasien, newPasien);

            int idDokter;
            cout << "Masukkan ID Dokter untuk Relasi: ";
            cin >> idDokter;

            elmDokter *dFound;
            findDokter(listDokter, dFound, idDokter);

            if (dFound) {
                elmRelasi *newRelasi = new elmRelasi;
                info(newRelasi).pasien = newPasien;
                info(newRelasi).dokter = dFound;
                next(newRelasi) = NULL;
                insertRelasi(listRelasi, newRelasi);

                cout << "Relasi Pasien ke Dokter berhasil ditambahkan!\n";
            } else {
                cout << "Dokter tidak ditemukan. Relasi gagal.\n";
            }
        } else if (pilihan == 3) {
            int idDokter;
            cout << "\nMasukkan ID Dokter yang ingin dicari: ";
            cin >> idDokter;

            elmDokter *dFound;
            findDokter(listDokter, dFound, idDokter);

            if (dFound) {
                cout << "Dokter ditemukan: " << info(dFound).nama << " (" << info(dFound).spesialis << ")\n";

                cout << "1. Tambah Dokter Baru\n";
                cout << "2. Hapus Dokter Ini\n";
                cout << "3. Ke Menu Utama\n";
                int subPilihan;
                cout << "Pilihan: ";
                cin >> subPilihan;

                if (subPilihan == 1) {
                    pilihan = 1; // Kembali ke menu Tambah Dokter
                } else if (subPilihan == 2) {
                    deletefirstDokter(listDokter, dFound);
                    cout << "Dokter berhasil dihapus.\n";
                }else if (subPilihan == 3) {

                }

            } else {
                cout << "Dokter tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            int idPasien;
            cout << "\nMasukkan ID Pasien yang ingin dicari: ";
            cin >> idPasien;

            elmPasien *pFound;
            findPasien(listPasien, pFound, idPasien);

            if (pFound) {
                cout << "Pasien ditemukan: " << info(pFound).nama << "\n";

                cout << "1. Tambah Pasien Baru\n";
                cout << "2. Hapus Pasien Ini\n";
                cout << "3. Hapus Relasi Pasien dengan Dokter\n";
                int subPilihan;
                cout << "Pilihan: ";
                cin >> subPilihan;

                if (subPilihan == 1) {
                    pilihan = 2; // Kembali ke menu Tambah Pasien
                } else if (subPilihan == 2) {
                    deletefirstPasien(listPasien, pFound);
                    cout << "Pasien berhasil dihapus.\n";
                } else if (subPilihan == 3) {
                    elmRelasi *rFound;
                    findRelasi(listRelasi, rFound, idPasien, 0);
                    if (rFound) {
                        deletefirstRelasi(listRelasi, rFound);
                        cout << "Relasi berhasil dihapus.\n";
                    } else {
                        cout << "Relasi tidak ditemukan.\n";
                    }
                }
            } else {
                cout << "Pasien tidak ditemukan.\n";
            }
        } else if (pilihan == 5) {
            printListDokter(listDokter);
        } else if (pilihan == 6) {
            printListPasien(listPasien);
        } else if (pilihan == 7) {
            printListRelasi(listRelasi);
        } else if (pilihan == 0) {
            cout << "Keluar dari program.\n";
        } else {
            cout << "Pilihan tidak valid. Silakan coba lagi.\n";
            }
        }
    return 0;

}

