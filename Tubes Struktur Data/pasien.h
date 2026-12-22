#ifndef PASIEN_H
#define PASIEN_H

#include <string>
using namespace std;

struct Pasien {
    string id, nama, alamat, telp, keluhan;
    int umur;
};

struct NodePasien {
    Pasien data;
    NodePasien* next;
};

struct NodeAntrian {
    string pasienID;
    string namaPasien;
    NodeAntrian* next;
};

struct NodeStack {
    string aksi;
    NodeStack* next;
};

// Single Linked List (Pasien)
void loadPasien();
void simpanPasien();
void tambahPasien();
void tampilSemuaPasien();
void tampilPasienByID(string id);
void editProfilPasien(string id);
void hapusPasienByID(string id);

// Queue (Antrian FIFO)
void enqueueAntrian(string id, string nama);
void dequeueAntrian();
void tampilAntrianQueue();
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