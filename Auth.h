#pragma once
#include <iostream>
#include <fstream>
#include <string.h>
using namespace std;

// ─── Roles ────────────────────────────────────────────────────────────────────
// ADMIN     : full access (insert / update / delete / search / show)
// LIBRARIAN : insert issues, search, show — cannot modify Student or Book records
// GUEST     : search and show only
// ─────────────────────────────────────────────────────────────────────────────

enum Role { NONE, GUEST, LIBRARIAN, ADMIN };

// ─── User record stored in Users.dat ─────────────────────────────────────────
struct UserRecord {
    char username[30];
    char password[30];   // plain-text for simplicity (fine for academic project)
    Role role;
};

// ─── Seed default accounts if file is missing ────────────────────────────────
void seedUsers() {
    ifstream check("Users.dat");
    if (check.good()) { check.close(); return; }   // file already exists
    check.close();

    ofstream fout("Users.dat", ios::binary);
    UserRecord users[] = {
        {"admin",     "admin123",  ADMIN},
        {"librarian", "lib123",    LIBRARIAN},
        {"guest",     "guest123",  GUEST}
    };
    for (auto &u : users)
        fout.write((char *)&u, sizeof(u));
    fout.close();
    cout << "[INFO] Default accounts created (admin / librarian / guest).\n";
}

// ─── Login — returns logged-in role (NONE = failed) ──────────────────────────
Role login() {
    seedUsers();
    char uname[30], pwd[30];
    int attempts = 3;

    while (attempts--) {
        cout << "\n===== Library Management System — Login =====\n";
        cout << "Username : "; cin >> uname;
        cout << "Password : "; cin >> pwd;

        ifstream fin("Users.dat", ios::binary);
        UserRecord u;
        while (fin.read((char *)&u, sizeof(u))) {
            if (strcmp(u.username, uname) == 0 && strcmp(u.password, pwd) == 0) {
                fin.close();
                cout << "\nWelcome, " << uname << "!  (Role: ";
                if (u.role == ADMIN)     cout << "Admin)\n";
                else if (u.role == LIBRARIAN) cout << "Librarian)\n";
                else                     cout << "Guest)\n";
                return u.role;
            }
        }
        fin.close();
        cout << "Invalid credentials. Attempts left: " << attempts << "\n";
    }
    cout << "Too many failed attempts. Exiting.\n";
    return NONE;
}

// ─── Permission helpers ───────────────────────────────────────────────────────
bool canWrite(Role r)        { return r == ADMIN || r == LIBRARIAN; }
bool canModifyMaster(Role r) { return r == ADMIN; }   // Student & Book tables
bool canRead(Role r)         { return r != NONE; }

// ─── Admin-only: add a new user ───────────────────────────────────────────────
void addUser() {
    UserRecord u;
    cout << "New username  : "; cin >> u.username;
    cout << "New password  : "; cin >> u.password;
    int r;
    cout << "Role (1=Guest, 2=Librarian, 3=Admin) : "; cin >> r;
    u.role = (r == 3) ? ADMIN : (r == 2) ? LIBRARIAN : GUEST;

    // check duplicate
    ifstream fin("Users.dat", ios::binary);
    UserRecord tmp;
    while (fin.read((char *)&tmp, sizeof(tmp))) {
        if (strcmp(tmp.username, u.username) == 0) {
            cout << "Username already exists.\n";
            fin.close(); return;
        }
    }
    fin.close();

    ofstream fout("Users.dat", ios::binary | ios::app);
    fout.write((char *)&u, sizeof(u));
    fout.close();
    cout << "User '" << u.username << "' added successfully.\n";
}

// ─── Admin-only: change another user's password ──────────────────────────────
void changePassword() {
    char uname[30], newpwd[30];
    cout << "Username to update : "; cin >> uname;
    cout << "New password       : "; cin >> newpwd;

    ifstream fin("Users.dat", ios::binary);
    ofstream fout("Users_tmp.dat", ios::binary);
    UserRecord u;
    bool found = false;
    while (fin.read((char *)&u, sizeof(u))) {
        if (strcmp(u.username, uname) == 0) {
            strcpy(u.password, newpwd);
            found = true;
        }
        fout.write((char *)&u, sizeof(u));
    }
    fin.close(); fout.close();
    remove("Users.dat");
    rename("Users_tmp.dat", "Users.dat");
    cout << (found ? "Password updated.\n" : "User not found.\n");
}