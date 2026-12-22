#ifndef PASIEN_H
#define PASIEN_H

#include <string>
using namespace std;

struct Pasien {
    string id, nama, alamat, telp, keluhan, adminUsername;
    int umur;
};

struct NodePasien {
    Pasien data;
    NodePasien* next;
};

struct NodeAntrian {
    string pasienID;
    string namaPasien;
    string adminUsername;
    NodeAntrian* next;
};

struct NodeStack {
    string aksi;
    NodeStack* next;
};

// Single Linked List (Pasien)
void loadPasien();
void simpanPasien();
void tambahPasien(string adminAktif);
void tampilSemuaPasien();
void tampilPasienByID(string id);
void editProfilPasien(string id);
void hapusPasienByID(string id);

// Queue (Antrian FIFO per Admin)
void enqueueAntrian(string id, string nama, string admin);
void dequeueAntrian(string admin);
void tampilAntrianQueue(string admin);
void tampilPosisiAntrianByID(string id);

// Stack (Riwayat LIFO)
void pushRiwayat(string aksi);
void popRiwayat();
void tampilRiwayat();

// Pengolahan Dasar Statistika (Umur Pasien)
int hitungTotalPasien();
int cariMinUmur();
int cariMaxUmur();
double hitungRataRataUmur();
void tampilStatistikPasien();

#endif

