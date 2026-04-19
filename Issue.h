#pragma once
#include <iostream>
#include <fstream>
#include <string.h>
#include <ctime>
#include <iomanip>
using namespace std;

#include "Student.h"
#include "Book.h"

class Issue{
    public:
    int book_id,roll_no,days,issue_id;

    Issue(int b_id=0,int r=0,int d=0,int i_id=0){
        book_id=b_id;
        roll_no=r;
        days=d;
        issue_id=i_id;      
    }

    Issue getObjectIssue(Issue i){
        cout<<"enter the book ID, student roll number,days for issuing and issue ID"<<endl;
        cin>>i.book_id>>i.roll_no>>i.days>>i.issue_id;
        return i;
    }

    void display(){
        time_t now = time(0);
        tm *ltm = localtime(&now);
        cout<<"Book ID is : "<<book_id<<endl;
        cout<<"Roll number of student is : "<<roll_no<<endl;
        cout<<"days of issuing is : "<<days<<endl;
        cout<<"Issue ID is : "<<issue_id<<endl;
        cout << "Current Date: ";
        cout << setfill('0') << setw(2) << ltm->tm_mday << "-"
            << setfill('0') << setw(2) << ltm->tm_mon + 1 << "-"
            << 1900 + ltm->tm_year << endl;
    }
};

void readIssue(){
    ifstream fin("Issue.txt");
    Issue i;
    while (fin.read((char *)&i, sizeof(i))){
        i.display();
    }
    fin.close();
}

void writeIssue(){
    char check;
    ofstream fout("Issue.txt");
    Issue i;
    do{
        i = i.getObjectIssue(i);
        fout.write((char *)&i, sizeof(i));
        cout << "Do you want to continue further ? {y/n} : ";
        cin >> check;
    } while (check == 'y');
    fout.close();
}

bool searchIssue(int id, bool flag) {
    Issue i;
    ifstream fin("Issue.txt", ios::binary);
    while (fin.read((char *)&i, sizeof(i))) {
        if (i.issue_id == id) {
            fin.close();
            if (flag) i.display();
            return true;
        }
    }
    fin.close();
    return false;
}

void insertIssue(){
    Issue i;
    i = i.getObjectIssue(i);

    if (searchIssue(i.issue_id, false)) {
        cout << "Issue with this ID already exists. Please assign a new Issue ID." << endl;
        return;
    }
    if (!searchBook(i.book_id, false)) {
        cout << "Book ID does not exist. Cannot create issue." << endl;
        return;
    }
    if (!searchStudent(i.roll_no, false)) {
        cout << "Student roll number does not exist. Cannot create issue." << endl;
        return;
    }

    ifstream fin("Issue.txt", ios::binary);
    ofstream fout("Issue_tmp.txt", ios::binary);
    Issue tmp;
    while (fin.read((char *)&tmp, sizeof(tmp)))
        fout.write((char *)&tmp, sizeof(tmp));
    fout.write((char *)&i, sizeof(i));
    fin.close();
    fout.close();
    remove("Issue.txt");
    rename("Issue_tmp.txt", "Issue.txt");
    cout << "Issue inserted successfully." << endl;
}


void updateIssue()
{
    Issue i1,i;
    cout << "Enter the updated info" << endl;
    i1 = i1.getObjectIssue(i1);
    if (!searchIssue(i1.issue_id,false)){
        cout<<"Issue with this id not exists . please try again later."<<endl;
        return;
    }

    ifstream fin("Issue.txt");
    ofstream fout("4.txt");

    while (fin.read((char *)&i, sizeof(i))){
        if (i.issue_id != i1.issue_id){
            fout.write((char *)&i, sizeof(i));
        }
        else{
            fout.write((char *)&i1, sizeof(i1));
        }
    }
    fout.close();
    fin.close();
    remove("Issue.txt");
    rename("Issue_tmp.txt", "Issue.txt");
    cout << "Issue updated successfully." << endl;
}

void deleteIssue(){
    int issue_id;
    cout << "Enter the issue id to check" << endl;
    cin >> issue_id;
    if (!searchIssue(issue_id,false)){
        cout<<"This issue id does not exists."<<endl;
        return;
    }

    Issue i;
    ifstream fin("Issue.txt");
    ofstream fout("4.txt");
    while (fin.read((char *)&i, sizeof(i))){
        if (i.issue_id != issue_id){
            fout.write((char *)&i, sizeof(i));
        }
    }
    fout.close();
    fin.close();
    remove("Issue.txt");
    rename("Issue_tmp.txt", "Issue.txt");
    cout << "Issue deleted successfully." << endl;
}

void showIssue() {
    ifstream fin("Issue.txt", ios::binary);
    Issue i;
    bool any = false;
    while (fin.read((char *)&i, sizeof(i))) {
        i.display();
        any = true;
    }
    fin.close();
    if (!any) cout << "No issue records found." << endl;
}


void IssueMenu(){
    char check;
    int id;
    do{
        int option;
        cout << "\n===== Issue Menu =====" << endl;
        cout << "1. Insert"           << endl;
        cout << "2. Update"           << endl;
        cout << "3. Delete"           << endl;
        cout << "4. Show All Issues"  << endl;
        cout << "5. Search"           << endl;
        cout << "Enter option: ";
        cin >> option;
        switch (option){
            case 1: insertIssue(); break;
            case 2: updateIssue(); break;
            case 3: deleteIssue(); break;
            case 4: showIssue();   break;
            case 5:
                cout << "Enter the Issue ID: ";
                cin >> id;
                if (!searchIssue(id, true))
                    cout << "Issue not found." << endl;
                break;
            default:
                cout << "Invalid option!" << endl;
        }
        cout << "Do you want to continue in Issue menu? (y/n): ";
        cin >> check;
    } while (check == 'y');
}