#include <iostream>
#include <string>
#include "user.h"
#include "pasien.h"

using namespace std;

/* ================= MENU ADMIN ================= */
void menuAdmin() {
    int pilih;
    do {
        cout << "\n=== MENU ADMIN ===\n";
        cout << "1. Tambah Pasien\n";
        cout << "2. Lihat Semua Pasien\n";
        cout << "3. Hapus Pasien (by ID)\n";
        cout << "4. Lihat Antrian (Queue)\n";
        cout << "5. Panggil / Layani Antrian Terdepan (Dequeue)\n";
        cout << "6. Lihat Statistik Umur Pasien\n";
        cout << "7. Lihat Riwayat Aktivitas (Stack)\n";
        cout << "8. Hapus Riwayat Teratas (Pop)\n";
        cout << "9. Ganti Password\n";
        cout << "0. Logout\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                tambahPasien();
                break;
            case 2:
                tampilSemuaPasien();
                break;
            case 3: {
                string idHapus;
                cout << "Masukkan ID Pasien yang akan dihapus: ";
                cin >> idHapus;
                hapusPasienByID(idHapus);
                break;
            }
            case 4:
                tampilAntrianQueue();
                break;
            case 5:
                dequeueAntrian();
                break;
            case 6:
                tampilStatistikPasien();
                break;
            case 7:
                tampilRiwayat();
                break;
            case 8:
                popRiwayat();
                break;
            case 9:
                gantiPassword();
                break;
            case 0:
                cout << "Logout admin...\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
}

/* ================= MENU PASIEN ================= */
void menuPasien() {
    int pilih;
    do {
        cout << "\n=== MENU PASIEN ===\n";
        cout << "1. Lihat Data Saya\n";
        cout << "2. Lihat Posisi Antrian\n";
        cout << "3. Edit Profil\n";
        cout << "4. Ganti Password\n";
        cout << "0. Logout\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                tampilPasienByID(currentPasienID);
                break;
            case 2:
                tampilPosisiAntrianByID(currentPasienID);
                break;
            case 3:
                editProfilPasien(currentPasienID);
                break;
            case 4:
                gantiPassword();
                break;
            case 0:
                cout << "Logout pasien...\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);
}

/* ================= MAIN ================= */
int main() {
    loadUserDariFile();
    loadPasien();

    int menu;
    do {
        cout << "\n=== MENU UTAMA ===\n";
        cout << "1. Register (Admin / Pasien)\n";
        cout << "2. Login Admin\n";
        cout << "3. Login Pasien\n";
        cout << "4. Exit\n";
        cout << "Pilih: ";
        cin >> menu;

        switch (menu) {
            case 1:
                registerUser();
                break;

            case 2:
                if (login("ADMIN"))
                    menuAdmin();
                else
                    cout << "Login admin gagal!\n";
                break;

            case 3:
                if (login("PASIEN"))
                    menuPasien();
                else
                    cout << "Login pasien gagal!\n";
                break;

            case 4:
                cout << "Sampai bertemu lagi. Jangan lupa jaga kesehatan.\n";
                break;

            default:
                cout << "Menu tidak valid!\n";
        }

    } while (menu != 4);

    return 0;
}