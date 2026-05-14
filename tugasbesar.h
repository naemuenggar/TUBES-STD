#ifndef TUGASBESAR_H_INCLUDED
#define TUGASBESAR_H_INCLUDED

#ifndef KLINIK_H_INCLUDED
#define KLINIK_H_INCLUDED

#include <iostream>
#include <string>
#define first(L) L.first
#define last(L) L.last
#define next(P) P->next
#define prev(P) P->prev
#define info(P) P->info
#define Relasi(P) P->Relasi

using namespace std;

// Struct untuk Pasien
struct Pasien {
    string nama;
    int ID;
};

struct elmPasien {
    Pasien info;
    elmPasien *next;
};

struct ListPasien {
    elmPasien *first;
};

// Struct untuk Dokter
struct Dokter {
    string nama;
    int ID;
    string spesialis;
    string status; // available atau unavailable
};

struct elmDokter {
    Dokter info;
    elmDokter *next;
    elmDokter *prev;
    elmRelasi *Relasi;
};

struct ListDokter {
    elmDokter *first;
    elmDokter *last;
};

// Struct untuk Relasi
struct Relasi {
    elmPasien *pasien;
    elmDokter *dokter;
};

struct elmRelasi {
    Relasi info;
    elmRelasi *next;
};

struct ListRelasi {
    elmRelasi *first;
};

// Prototipe fungsi
void createListPasien(ListPasien &L);
void createListDokter(ListDokter &L);
void createListRelasi(ListRelasi &L);


void insertPasien(ListPasien &L, elmPasien* P);

void insertDokter(ListDokter &L, elmDokter* D);

void insertRelasi(ListRelasi &L, elmRelasi* R);

void deletefirstPasien(ListPasien &L, elmPasien* &P);
void deletelastPasien(ListPasien &L, elmPasien* &P);
void deleteafterPasien(ListPasien &L, elmPasien* prec, elmPasien* &P);

void deletefirstDokter(ListDokter &L, elmDokter* &P);
void deletelastDokter(ListDokter &L, elmDokter* &P);
void deleteafterDokter(ListDokter &L, elmDokter* prec, elmDokter* &P);

void deletefirstRelasi(ListRelasi &L, elmRelasi* &R);
void deletelastRelasi(ListRelasi &L, elmRelasi* &R);
void deleteafterRelasi(ListRelasi &L, elmRelasi* prec, elmRelasi* &R);

void findDokter(ListDokter &L, elmDokter* &D, int ID);
void findPasien(ListPasien &L, elmPasien* &P, int ID);
void findRelasi(ListRelasi &L, elmRelasi* &R, int pasienID, int dokterID);

void showDataListDokter(ListDokter L);
void showDataListPasien(ListPasien L);
void showDataPasienDariDokter(ListDokter L, int id);
void showDataDokterBesertaPasien(ListDokter L);
void showDataPasienBesertaDokter(ListPasien &LP, ListDokter &LD);
void showDataDokterDariPasien (ListPasien &LP, ListDokter &LD, int id);


void HitungRelasiDariSetiapDokter(ListDokter L);
void HtiungRelasiYangDimilikiPasien(ListPasien LP, ListDokter LD, int id);
void HitungPasienYangTidakBerelasi(ListPasien LP, ListDokter LB);
void EditRelasiDariParent (ListDokter &LD, ListPasien &LP, int Dokter, int Pasien);

void printListPasien(ListPasien L);
void printListDokter(ListDokter L);
void printListRelasi(ListRelasi L);
void MenuUtama (ListDokter &ListDokter, ListPasien &ListPasien, ListRelasi &ListRelasi);

#endif // KLINIK_H_INCLUDED


#endif // TUGASBESAR_H_INCLUDED
