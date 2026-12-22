#include "pasien.h"
#include <iostream>
#include <fstream>
using namespace std;

NodePasien* headPasien = nullptr;
NodeAntrian* frontAntrian = nullptr;
NodeAntrian* rearAntrian = nullptr;
NodeStack* topRiwayat = nullptr;

/* ================= STACK (LIFO) ================= */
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
    NodeStack* curr = topRiwayat;
    int no = 1;
    while (curr != nullptr) {
        cout << no++ << ". " << curr->aksi << endl;
        curr = curr->next;
    }
}

/* ================= QUEUE (FIFO PER ADMIN) ================= */
void enqueueAntrian(string id, string nama, string admin) {
    NodeAntrian* baru = new NodeAntrian{id, nama, admin, nullptr};
    if (rearAntrian == nullptr) {
        frontAntrian = rearAntrian = baru;
    } else {
        rearAntrian->next = baru;
        rearAntrian = baru;
    }
    pushRiwayat("Masuk antrian [" + admin + "]: " + nama + " (" + id + ")");
}

void dequeueAntrian(string admin) {
    if (frontAntrian == nullptr) {
        cout << "Antrian kosong, tidak ada pasien yang dipanggil.\n";
        return;
    }

    NodeAntrian* curr = frontAntrian;
    NodeAntrian* prev = nullptr;

    while (curr != nullptr && curr->adminUsername != admin) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Tidak ada antrian pasien untuk admin " << admin << ".\n";
        return;
    }

    cout << "Memanggil pasien: " << curr->namaPasien
         << " [ID: " << curr->pasienID << "] (Admin: " << admin << ")\n";
    pushRiwayat("Dilayani [" + admin + "]: " + curr->namaPasien + " (" + curr->pasienID + ")");

    if (prev == nullptr) {
        frontAntrian = curr->next;
    } else {
        prev->next = curr->next;
    }

    if (curr == rearAntrian) {
        rearAntrian = prev;
    }

    delete curr;
}

void tampilAntrianQueue(string admin) {
    if (frontAntrian == nullptr) {
        cout << "Antrian saat ini kosong.\n";
        return;
    }

    cout << "\n=== DAFTAR ANTRIAN PASIEN (FIFO - ADMIN: " << admin << ") ===\n";
    NodeAntrian* curr = frontAntrian;
    int no = 1;
    bool ada = false;

    while (curr != nullptr) {
        if (curr->adminUsername == admin) {
            cout << no++ << ". ID: " << curr->pasienID
                 << " | Nama: " << curr->namaPasien << endl;
            ada = true;
        }
        curr = curr->next;
    }

    if (!ada) {
        cout << "Belum ada antrian untuk admin " << admin << ".\n";
    }
}

void tampilPosisiAntrianByID(string id) {
    NodeAntrian* curr = frontAntrian;
    string adminTarget = "";

    while (curr != nullptr) {
        if (curr->pasienID == id) {
            adminTarget = curr->adminUsername;
            break;
        }
        curr = curr->next;
    }

    if (adminTarget == "") {
        cout << "ID anda tidak sedang berada dalam antrian aktif.\n";
        return;
    }

    int pos = 1;
    curr = frontAntrian;
    while (curr != nullptr) {
        if (curr->adminUsername == adminTarget) {
            if (curr->pasienID == id) {
                cout << "Posisi antrian anda (Admin " << adminTarget << "): ke-" << pos << endl;
                return;
            }
            pos++;
        }
        curr = curr->next;
    }
}

/* ================= SINGLE LINKED LIST & FILE ================= */
void insertPasienInternal(const Pasien& pBaru, bool masukAntrian, bool catatLog) {
    NodePasien* baru = new NodePasien{pBaru, nullptr};
    if (headPasien == nullptr) {
        headPasien = baru;
    } else {
        NodePasien* curr = headPasien;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = baru;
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
    NodePasien* curr = headPasien;
    while (curr != nullptr) {
        f << curr->data.id << "|"
          << curr->data.nama << "|"
          << curr->data.umur << "|"
          << curr->data.alamat << "|"
          << curr->data.telp << "|"
          << curr->data.keluhan << "|"
          << curr->data.adminUsername << endl;
        curr = curr->next;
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
    NodePasien* curr = headPasien;
    int idx = 1;
    while (curr != nullptr) {
        cout << "\n-------------------------\n";
        cout << "Pasien ke-" << idx++ << endl;
        cout << "ID      : " << curr->data.id << endl;
        cout << "Nama    : " << curr->data.nama << endl;
        cout << "Umur    : " << curr->data.umur << endl;
        cout << "Alamat  : " << curr->data.alamat << endl;
        cout << "Telepon : " << curr->data.telp << endl;
        cout << "Keluhan : " << curr->data.keluhan << endl;
        cout << "Admin   : " << curr->data.adminUsername << endl;
        curr = curr->next;
    }
}

void tampilPasienByID(string id) {
    NodePasien* curr = headPasien;
    while (curr != nullptr) {
        if (curr->data.id == id) {
            cout << "Nama    : " << curr->data.nama << endl;
            cout << "Umur    : " << curr->data.umur << endl;
            cout << "Alamat  : " << curr->data.alamat << endl;
            cout << "Telp    : " << curr->data.telp << endl;
            cout << "Keluhan : " << curr->data.keluhan << endl;
            return;
        }
        curr = curr->next;
    }
    cout << "Data pasien tidak ditemukan.\n";
}

void editProfilPasien(string id) {
    NodePasien* curr = headPasien;
    while (curr != nullptr) {
        if (curr->data.id == id) {
            cin.ignore();
            cout << "Alamat baru  : ";
            getline(cin, curr->data.alamat);

            cout << "Telepon baru : ";
            getline(cin, curr->data.telp);

            simpanPasien();
            pushRiwayat("Edit profil pasien ID: " + id);
            cout << "Profil berhasil diperbarui.\n";
            return;
        }
        curr = curr->next;
    }
    cout << "Data pasien tidak ditemukan.\n";
}

void hapusPasienByID(string id) {
    if (headPasien == nullptr) {
        cout << "Data pasien kosong.\n";
        return;
    }

    NodePasien* curr = headPasien;
    NodePasien* prev = nullptr;

    while (curr != nullptr && curr->data.id != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Data pasien dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    string namaHapus = curr->data.nama;
    if (prev == nullptr) {
        headPasien = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    simpanPasien();
    pushRiwayat("Hapus pasien: " + namaHapus + " (" + id + ")");
    cout << "Data pasien berhasil dihapus.\n";
}

/* ================= STATISTIKA DASAR ================= */
int hitungTotalPasien() {
    int count = 0;
    NodePasien* curr = headPasien;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    return count;
}

int cariMinUmur() {
    if (headPasien == nullptr) return 0;
    int minU = headPasien->data.umur;
    NodePasien* curr = headPasien->next;
    while (curr != nullptr) {
        if (curr->data.umur < minU) {
            minU = curr->data.umur;
        }
        curr = curr->next;
    }
    return minU;
}

int cariMaxUmur() {
    if (headPasien == nullptr) return 0;
    int maxU = headPasien->data.umur;
    NodePasien* curr = headPasien->next;
    while (curr != nullptr) {
        if (curr->data.umur > maxU) {
            maxU = curr->data.umur;
        }
        curr = curr->next;
    }
    return maxU;
}

double hitungRataRataUmur() {
    int total = hitungTotalPasien();
    if (total == 0) return 0.0;

    long long sum = 0;
    NodePasien* curr = headPasien;
    while (curr != nullptr) {
        sum += curr->data.umur;
        curr = curr->next;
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