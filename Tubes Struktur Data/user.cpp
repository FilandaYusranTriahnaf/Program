#include "user.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

User users[50];
int totalUser = 0;

// ================= VALIDASI PASSWORD ================= //
bool validPassword(string pass) {
    if (pass.length() < 8) return false;

    bool capital = false;
    for (int i = 0; i < (int)pass.length(); i++) {
        char c = pass[i];
        if (c >= 'A' && c <= 'Z') {
            capital = true;
        }
    }

    return capital;
}

// ================= REGISTER ================= //
void registerUser() {
    string confirm;

    cout << "\n=== REGISTER USER ===\n";
    cout << "Role (ADMIN/PASIEN): ";
    cin >> users[totalUser].role;

    cout << "Username: ";
    cin >> users[totalUser].username;

    do {
        cout << "Password (min 8 & 1 huruf besar): ";
        cin >> users[totalUser].password;
        cout << "Konfirmasi Password: ";
        cin >> confirm;

        if (users[totalUser].password != confirm ||
            !validPassword(users[totalUser].password)) {
            cout << "Password tidak valid!\n";
        }

    } while (users[totalUser].password != confirm ||
             !validPassword(users[totalUser].password));

    if (users[totalUser].role == "PASIEN") {
        cout << "ID Pasien: ";
        cin >> users[totalUser].pasienID;
    } else {
        users[totalUser].pasienID = "-";
    }

    totalUser++;
    simpanUserKeFile();

    cout << "Registrasi berhasil!\n";
}

// ================= LOGIN ================= //
bool login(string role, string& loggedInUser, string& loggedInPasienID) {
    string u, p;

    while (true) {
        cout << "\n=== LOGIN " << role << " ===\n";
        cout << "Username: ";
        cin >> u;
        cout << "Password: ";
        cin >> p;

        for (int i = 0; i < totalUser; i++) {
            if (users[i].username == u &&
                users[i].password == p &&
                users[i].role == role) {

                loggedInUser = u;
                loggedInPasienID = users[i].pasienID;

                cout << "Login berhasil!\n";
                return true;
            }
        }

        cout << "Login gagal! Silakan coba lagi.\n";
    }
}

// ================= FILE ================= //
void simpanUserKeFile() {
    ofstream file("user.txt");
    for (int i = 0; i < totalUser; i++) {
        file << users[i].username << " "
             << users[i].password << " "
             << users[i].role << " "
             << users[i].pasienID << endl;
    }
    file.close();
}

void loadUserDariFile() {
    ifstream file("user.txt");
    totalUser = 0;

    while (file >> users[totalUser].username
                >> users[totalUser].password
                >> users[totalUser].role
                >> users[totalUser].pasienID) {
        totalUser++;
    }

    file.close();
}

void gantiPassword(string activeUser) {
    string passLama, passBaru, konfirmasi;

    cout << "\n=== GANTI PASSWORD ===\n";
    cout << "Password lama: ";
    cin >> passLama;

    for (int i = 0; i < totalUser; i++) {
        if (users[i].username == activeUser &&
            users[i].password == passLama) {

            do {
                cout << "Password baru: ";
                cin >> passBaru;
                cout << "Konfirmasi password: ";
                cin >> konfirmasi;

                if (passBaru != konfirmasi || !validPassword(passBaru)) {
                    cout << "Password tidak valid!\n";
                }

            } while (passBaru != konfirmasi || !validPassword(passBaru));

            users[i].password = passBaru;
            simpanUserKeFile();

            cout << "Password berhasil diubah.\n";
            return;
        }
    }

    cout << "Password lama salah!\n";
}
