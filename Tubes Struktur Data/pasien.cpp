#include "pasien.h"
#include <iostream>
#include <fstream>
using namespace std;

NodePasien* headPasien = nullptr;
NodeAntrian* antrianDepan = nullptr;
NodeAntrian* antrianBelakang = nullptr;
NodeStack* topRiwayat = nullptr;

// ================= STACK (LIFO) ================= //
void pushRiwayat(string aksi) {
    NodeStack* baru = new NodeStack{aksi, topRiwayat};
    topRiwayat = baru;
}

void popRiwayat() {
    if (topRiwayat == nullptr) {
        cout << "Riwayat kosong.\n";
        return;
    }
    NodeStack* hapus = topRiwayat;
    cout << "Menghapus riwayat teratas: " << hapus->aksi << endl;
    topRiwayat = topRiwayat->next;
    delete hapus;
}

void tampilRiwayat() {
    if (topRiwayat == nullptr) {
        cout << "Belum ada riwayat aktivitas.\n";
        return;
    }
    cout << "\n=== RIWAYAT AKTIVITAS (TERBARU KE LAMA / LIFO) ===\n";
    NodeStack* pointerSekarang = topRiwayat;
    int no = 1;
    while (pointerSekarang != nullptr) {
        cout << no++ << ". " << pointerSekarang->aksi << endl;
        pointerSekarang = pointerSekarang->next;
    }
}

// ================= QUEUE (FIFO PER ADMIN) ================= //
void enqueueAntrian(string id, string nama, string admin) {
    NodeAntrian* baru = new NodeAntrian{id, nama, admin, nullptr};
    if (antrianBelakang == nullptr) {
        antrianDepan = antrianBelakang = baru;
    } else {
        antrianBelakang->next = baru;
        antrianBelakang = baru;
    }
    pushRiwayat("Masuk antrian [" + admin + "]: " + nama + " (" + id + ")");
}

void dequeueAntrian(string admin) {
    if (antrianDepan == nullptr) {
        cout << "Antrian kosong, tidak ada pasien yang dipanggil.\n";
        return;
    }

    NodeAntrian* pointerSekarang = antrianDepan;
    NodeAntrian* pointerSebelumnya = nullptr;

    while (pointerSekarang != nullptr && pointerSekarang->adminUsername != admin) {
        pointerSebelumnya = pointerSekarang;
        pointerSekarang = pointerSekarang->next;
    }

    if (pointerSekarang == nullptr) {
        cout << "Tidak ada antrian pasien untuk admin " << admin << ".\n";
        return;
    }

    cout << "Memanggil pasien: " << pointerSekarang->namaPasien
         << " [ID: " << pointerSekarang->pasienID << "] (Admin: " << admin << ")\n";
    pushRiwayat("Dilayani [" + admin + "]: " + pointerSekarang->namaPasien + " (" + pointerSekarang->pasienID + ")");

    if (pointerSebelumnya == nullptr) {
        antrianDepan = pointerSekarang->next;
    } else {
        pointerSebelumnya->next = pointerSekarang->next;
    }

    if (pointerSekarang == antrianBelakang) {
        antrianBelakang = pointerSebelumnya;
    }

    delete pointerSekarang;
}

void tampilAntrianQueue(string admin) {
    if (antrianDepan == nullptr) {
        cout << "Antrian saat ini kosong.\n";
        return;
    }

    cout << "\n=== DAFTAR ANTRIAN PASIEN (FIFO - ADMIN: " << admin << ") ===\n";
    NodeAntrian* pointerSekarang = antrianDepan;
    int no = 1;
    bool ada = false;

    while (pointerSekarang != nullptr) {
        if (pointerSekarang->adminUsername == admin) {
            cout << no++ << ". ID: " << pointerSekarang->pasienID
                 << " | Nama: " << pointerSekarang->namaPasien << endl;
            ada = true;
        }
        pointerSekarang = pointerSekarang->next;
    }

    if (!ada) {
        cout << "Belum ada antrian untuk admin " << admin << ".\n";
    }
}

void tampilPosisiAntrianByID(string id) {
    NodeAntrian* pointerSekarang = antrianDepan;
    string adminTarget = "";

    while (pointerSekarang != nullptr) {
        if (pointerSekarang->pasienID == id) {
            adminTarget = pointerSekarang->adminUsername;
            break;
        }
        pointerSekarang = pointerSekarang->next;
    }

    if (adminTarget == "") {
        cout << "ID anda tidak sedang berada dalam antrian aktif.\n";
        return;
    }

    int pos = 1;
    pointerSekarang = antrianDepan;
    while (pointerSekarang != nullptr) {
        if (pointerSekarang->adminUsername == adminTarget) {
            if (pointerSekarang->pasienID == id) {
                cout << "Posisi antrian anda (Admin " << adminTarget << "): ke-" << pos << endl;
                return;
            }
            pos++;
        }
        pointerSekarang = pointerSekarang->next;
    }
}

// ================= SINGLE LINKED LIST & FILE ================= //
void insertPasienInternal(const Pasien& pBaru, bool masukAntrian, bool catatLog) {
    NodePasien* baru = new NodePasien{pBaru, nullptr};
    if (headPasien == nullptr) {
        headPasien = baru;
    } else {
        NodePasien* pointerSekarang = headPasien;
        while (pointerSekarang->next != nullptr) {
            pointerSekarang = pointerSekarang->next;
        }
        pointerSekarang->next = baru;
    }

    if (masukAntrian) {
        enqueueAntrian(pBaru.id, pBaru.nama, pBaru.adminUsername);
    }
    if (catatLog) {
        pushRiwayat("Tambah pasien [" + pBaru.adminUsername + "]: " + pBaru.nama + " (" + pBaru.id + ")");
    }
}

void loadPasien() {
    ifstream f("pasien.txt");
    if (!f.is_open()) return;

    Pasien temp;
    while (getline(f, temp.id, '|') &&
           getline(f, temp.nama, '|') &&
           (f >> temp.umur) &&
           f.get() &&
           getline(f, temp.alamat, '|') &&
           getline(f, temp.telp, '|') &&
           getline(f, temp.keluhan, '|') &&
           getline(f, temp.adminUsername)) {
        insertPasienInternal(temp, true, false);
    }
    f.close();
}

void simpanPasien() {
    ofstream f("pasien.txt");
    NodePasien* pointerSekarang = headPasien;
    while (pointerSekarang != nullptr) {
        f << pointerSekarang->data.id << "|"
          << pointerSekarang->data.nama << "|"
          << pointerSekarang->data.umur << "|"
          << pointerSekarang->data.alamat << "|"
          << pointerSekarang->data.telp << "|"
          << pointerSekarang->data.keluhan << "|"
          << pointerSekarang->data.adminUsername << endl;
        pointerSekarang = pointerSekarang->next;
    }
    f.close();
}

void tambahPasien(string adminAktif) {
    Pasien pBaru;
    cout << "ID Pasien   : ";
    cin >> pBaru.id;

    NodePasien* cek = headPasien;
    while (cek != nullptr) {
        if (cek->data.id == pBaru.id) {
            cout << "ID Pasien sudah terdaftar!\n";
            return;
        }
        cek = cek->next;
    }

    cout << "Nama        : ";
    cin.ignore();
    getline(cin, pBaru.nama);

    cout << "Umur        : ";
    cin >> pBaru.umur;
    cin.ignore();

    cout << "Alamat      : ";
    getline(cin, pBaru.alamat);

    cout << "Telepon     : ";
    getline(cin, pBaru.telp);

    cout << "Keluhan     : ";
    getline(cin, pBaru.keluhan);

    pBaru.adminUsername = (adminAktif != "") ? adminAktif : "admin";

    insertPasienInternal(pBaru, true, true);
    simpanPasien();
    cout << "Pasien berhasil ditambahkan ke antrian admin " << pBaru.adminUsername << ".\n";
}

void tampilSemuaPasien() {
    if (headPasien == nullptr) {
        cout << "Belum ada data pasien.\n";
        return;
    }

    cout << "\n=== DATA SEMUA PASIEN ===\n";
    NodePasien* pointerSekarang = headPasien;
    int idx = 1;
    while (pointerSekarang != nullptr) {
        cout << "\n-------------------------\n";
        cout << "Pasien ke-" << idx++ << endl;
        cout << "ID      : " << pointerSekarang->data.id << endl;
        cout << "Nama    : " << pointerSekarang->data.nama << endl;
        cout << "Umur    : " << pointerSekarang->data.umur << endl;
        cout << "Alamat  : " << pointerSekarang->data.alamat << endl;
        cout << "Telepon : " << pointerSekarang->data.telp << endl;
        cout << "Keluhan : " << pointerSekarang->data.keluhan << endl;
        cout << "Admin   : " << pointerSekarang->data.adminUsername << endl;
        pointerSekarang = pointerSekarang->next;
    }
}

void tampilPasienByID(string id) {
    NodePasien* pointerSekarang = headPasien;
    while (pointerSekarang != nullptr) {
        if (pointerSekarang->data.id == id) {
            cout << "Nama    : " << pointerSekarang->data.nama << endl;
            cout << "Umur    : " << pointerSekarang->data.umur << endl;
            cout << "Alamat  : " << pointerSekarang->data.alamat << endl;
            cout << "Telp    : " << pointerSekarang->data.telp << endl;
            cout << "Keluhan : " << pointerSekarang->data.keluhan << endl;
            return;
        }
        pointerSekarang = pointerSekarang->next;
    }
    cout << "Data pasien tidak ditemukan.\n";
}

void editProfilPasien(string id) {
    NodePasien* pointerSekarang = headPasien;
    while (pointerSekarang != nullptr) {
        if (pointerSekarang->data.id == id) {
            cin.ignore();
            cout << "Alamat baru  : ";
            getline(cin, pointerSekarang->data.alamat);

            cout << "Telepon baru : ";
            getline(cin, pointerSekarang->data.telp);

            simpanPasien();
            pushRiwayat("Edit profil pasien ID: " + id);
            cout << "Profil berhasil diperbarui.\n";
            return;
        }
        pointerSekarang = pointerSekarang->next;
    }
    cout << "Data pasien tidak ditemukan.\n";
}

void hapusPasienByID(string id) {
    if (headPasien == nullptr) {
        cout << "Data pasien kosong.\n";
        return;
    }

    NodePasien* pointerSekarang = headPasien;
    NodePasien* pointerSebelumnya = nullptr;

    while (pointerSekarang != nullptr && pointerSekarang->data.id != id) {
        pointerSebelumnya = pointerSekarang;
        pointerSekarang = pointerSekarang->next;
    }

    if (pointerSekarang == nullptr) {
        cout << "Data pasien dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    string namaHapus = pointerSekarang->data.nama;
    if (pointerSebelumnya == nullptr) {
        headPasien = pointerSekarang->next;
    } else {
        pointerSebelumnya->next = pointerSekarang->next;
    }

    delete pointerSekarang;
    simpanPasien();
    pushRiwayat("Hapus pasien: " + namaHapus + " (" + id + ")");
    cout << "Data pasien berhasil dihapus.\n";
}

// ================= STATISTIKA DASAR ================= //
int hitungTotalPasien() {
    int count = 0;
    NodePasien* pointerSekarang = headPasien;
    while (pointerSekarang != nullptr) {
        count++;
        pointerSekarang = pointerSekarang->next;
    }
    return count;
}

int cariMinUmur() {
    if (headPasien == nullptr) return 0;
    int minU = headPasien->data.umur;
    NodePasien* pointerSekarang = headPasien->next;
    while (pointerSekarang != nullptr) {
        if (pointerSekarang->data.umur < minU) {
            minU = pointerSekarang->data.umur;
        }
        pointerSekarang = pointerSekarang->next;
    }
    return minU;
}

int cariMaxUmur() {
    if (headPasien == nullptr) return 0;
    int maxU = headPasien->data.umur;
    NodePasien* pointerSekarang = headPasien->next;
    while (pointerSekarang != nullptr) {
        if (pointerSekarang->data.umur > maxU) {
            maxU = pointerSekarang->data.umur;
        }
        pointerSekarang = pointerSekarang->next;
    }
    return maxU;
}

double hitungRataRataUmur() {
    int total = hitungTotalPasien();
    if (total == 0) return 0.0;

    long long sum = 0;
    NodePasien* pointerSekarang = headPasien;
    while (pointerSekarang != nullptr) {
        sum += pointerSekarang->data.umur;
        pointerSekarang = pointerSekarang->next;
    }
    return static_cast<double>(sum) / total;
}

void tampilStatistikPasien() {
    int total = hitungTotalPasien();
    if (total == 0) {
        cout << "Belum ada data pasien untuk dihitung statistiknya.\n";
        return;
    }

    cout << "\n=== STATISTIKA DASAR UMUR PASIEN ===\n";
    cout << "Counting (Total Pasien) : " << total << " orang\n";
    cout << "Min (Umur Termuda)      : " << cariMinUmur() << " tahun\n";
    cout << "Max (Umur Tertua)       : " << cariMaxUmur() << " tahun\n";
    cout << "Average (Rata-rata Umur): " << hitungRataRataUmur() << " tahun\n";
}

