#include <iostream>
using namespace std;

int Tampilan(int nomerIndeks) {
    cout << "=== SISTEM ANTREAN RUMAH SAKIT \n";
    cout << "1. Register (Admin / Pasien) \n";
    cout << "2. Login Admin \n";
    cout << "3. Login Pasien \n";
    cout << "4. Exit\n";
    cout << "Pilih: ";

    cin >> nomerIndeks;
    return nomerIndeks;
}

string registerAdmin(string &Username, string &Password) {
    bool Indeks3 = false;
    bool Indeks4 = false;
    string konfirmasiPassword;

    cout << "Username: ";
    cin >> Username;

    while (Indeks3 != true) {
        cout << "Password (min 5 karakter & 1 huruf besar): ";
        cin >> Password;

        for (int i = 0; i < Password.length(); i++) {
            if ((Password[i] >= 'A') && (Password[i] <= 'Z')) {
                Indeks4 = true;
            }else {
                Indeks4 = false;
            }
        }

        cout << "Konfirmasi Password: ";
        cin >> konfirmasiPassword;

        if (((Password.length() >= 5) && (Indeks4 = true)) && (konfirmasiPassword == Password)) {
            Indeks3 = true;
        }else {
            Indeks3 = false;
        }
    }  

    return Username, Password;
}

string registerPasien(string &Username, string &Password, string &ID_Pasien) {
    bool Indeks3 = false;
    bool Indeks4 = false;
    string konfirmasiPassword;

    cout << "Username: ";
    cin >> Username;

    while (Indeks3 != true) {
        cout << "Password (min 5 karakter & 1 huruf besar): ";
        cin >> Password;

        for (int i = 0; i < Password.length(); i++) {
            if ((Password[i] >= 'A') && (Password[i] <= 'Z')) {
                Indeks4 = true;
            }else {
                Indeks4 = false;
            }
        }

        cout << "Konfirmasi Password: ";
        cin >> konfirmasiPassword;

        if (((Password.length() >= 5) && (Indeks4 = true)) && (konfirmasiPassword == Password)) {
            Indeks3 = true;
        }else {
            Indeks3 = false;
        }
    }  

    cout << "ID Pasien: ";
    cin >> ID_Pasien;

    return Username, Password, ID_Pasien;
}

int main() {
    int nomerIndeks, Indeks1;
    string Role, Username, Password, ID_Pasien;

    Indeks1 = Tampilan(nomerIndeks);

    switch (Indeks1) {
        case 1: {
            int Indeks2;
            cout << "\n=== REGISTER USER ===\n";
            cout << "Role (Admin / Pasien): ";

            cin >> Role;

            if (Role == "Admin") {
                Indeks2 = 1;
            }else {
                Indeks1 = 2;
            }

            switch (Indeks2) {
                case 1: {
                    registerAdmin(Username, Password);
                }
                case 2: {
                    string Username, Password, ID_Pasien;
                    registerPasien(Username, Password, ID_Pasien);
                }
                  
            }
        }
        // case 2:
        // case 3:
        // case 4:
    }

    return 0;
}