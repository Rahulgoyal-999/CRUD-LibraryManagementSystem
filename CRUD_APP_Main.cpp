#include <iostream>
#include <fstream>
#include <string.h>
#include <ctime>
#include <iomanip>
using namespace std;

#include "Auth.h"
#include "Issue.h"

// Global role set after login
Role currentRole = NONE;

class Menu{
    int option;
    char check;
    public:
    void menu(){
        do{
            cout << "\n===== Library Management System — Main Menu =====" << endl;
            cout << "1. Student" << endl;
            cout << "2. Book"    << endl;
            cout << "3. Issue"   << endl;
            if (currentRole == ADMIN) {
                cout << "4. Add User"       << endl;
                cout << "5. Change Password" << endl;
            }
            cout << "Enter option: ";
            cin>>option;
            switch (option){
                case 1:
                    if (!canRead(currentRole)) {
                        cout << "Access denied." << endl;
                    } else {
                        StudentMenu();
                    }
                    break;
                case 2:
                    if (!canRead(currentRole)) {
                        cout << "Access denied." << endl;
                    } else {
                        BookMenu();
                    }
                    break;
                case 3:
                    if (!canRead(currentRole)) {
                        cout << "Access denied." << endl;
                    } else {
                        IssueMenu();
                    }
                    break;
                case 4:
                    if (currentRole == ADMIN) addUser();
                    else cout << "Invalid option!" << endl;
                    break;
                case 5:
                    if (currentRole == ADMIN) changePassword();
                    else cout << "Invalid option!" << endl;
                    break;
                default:
                    cout<<"Invalid option"<<endl;
            }
            cout<<"Do you want to continue further to show main menu (y/n) : ";
            cin>>check;
        }
        while (check=='y');
    }
};

int main(){
    currentRole = login();
    if (currentRole == NONE) return 1;

    Menu m;
    m.menu();
    return 0;
}