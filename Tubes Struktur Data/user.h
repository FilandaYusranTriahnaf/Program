#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

struct User {
    string username;
    string password;
    string role;      // ADMIN / PASIEN
    string pasienID;
};

bool login(string role, string& loggedInUser, string& loggedInPasienID);
void registerUser();
void loadUserDariFile();
void simpanUserKeFile();
void gantiPassword(string activeUser);

#endif

