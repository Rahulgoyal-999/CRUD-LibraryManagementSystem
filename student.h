#pragma once
#include <iostream>
#include <fstream>
#include <string.h>
#include <ctime>
#include <iomanip>
using namespace std;

class Student{
    public:
    char name[20];
    int clas;
    int roll_no;

    Student(const char *n = "", int c = 0, int r = 0){
        strcpy(name, n);
        clas = c;
        roll_no = r;
    }

    Student getObjectStudent(Student s){
        cout<<"Enter name,class and roll number of a student"<<endl;
        cin >> s.name >> s.clas >> s.roll_no;
        return s;
    }

    void display(){
        cout << "Name       : " << name    << endl;
        cout << "Class      : " << clas    << endl;
        cout << "Roll Number: " << roll_no << endl;
    }
};

void readStudent(){
    Student s;
    ifstream fin("Student.txt", ios::binary);
    while (fin.read((char *)&s, sizeof(s))){
        s.display();
    }
    fin.close();
}

void writeStudent(){
    char check;
    ofstream fout("Student.txt");
    Student s;
    do{
        s = s.getObjectStudent(s);
        fout.write((char *)&s, sizeof(s));
        cout << "Do you want to continue further ? {y/n} : ";
        cin >> check;
    } while (check == 'y');
    fout.close();
}

void insertStudent() {
    Student s;
    s = s.getObjectStudent(s);

    if (searchStudent(s.roll_no, false)) {
        cout << "Student with this roll number already exists. Please assign a new roll number." << endl;
        return;
    }

    ifstream fin("Student.txt", ios::binary);
    ofstream fout("Student_tmp.txt", ios::binary);
    Student tmp;
    while (fin.read((char *)&tmp, sizeof(tmp)))
        fout.write((char *)&tmp, sizeof(tmp));
    fout.write((char *)&s, sizeof(s));
    fin.close();
    fout.close();
    remove("Student.txt");
    rename("Student_tmp.txt", "Student.txt");
    cout << "Student inserted successfully." << endl;
}

bool searchStudent(int roll,bool flag){
    Student s;
    bool found=false;
    ifstream fin("Student.txt", ios::binary);
    while(fin.read((char *)&s,sizeof(s))){
        if (s.roll_no==roll){
            fin.close();
            if (flag) s.display();
            return true;
        }
    }
    fin.close();
    return false;
}

void updateStudent(){
    Student s1,s;
    cout << "Enter the updated info" << endl;
    s1 = s1.getObjectStudent(s1);
    if (!searchStudent(s1.roll_no,false)){
        cout<<"Student with this roll number not exists . please try again."<<endl;
        return;
    }

    ifstream fin("Student.txt", ios::binary);
    ofstream fout("Student_tmp.txt", ios::binary);   
    while (fin.read((char *)&s, sizeof(s))){
        if (s.roll_no != s1.roll_no){
            fout.write((char *)&s, sizeof(s));
        }
        else{
            fout.write((char *)&s1, sizeof(s1));
        }
    }
    fout.close();
    fin.close();
    remove("Student.txt");
    rename("Student_tmp.txt", "Student.txt");
    cout << "Student updated successfully." << endl;
}

void deleteStudent()
{
    int roll;
    cout << "Enter the roll number to check" << endl;
    cin >> roll;
    if (!searchStudent(roll,false)){
        cout<<"This roll number does not exists."<<endl;
        return;
    }

    Student s;
    ifstream fin("Student.txt", ios::binary);
    ofstream fout("Student_tmp.txt", ios::binary);
    while (fin.read((char *)&s, sizeof(s))){
        if (s.roll_no != roll){
            fout.write((char *)&s, sizeof(s));
        }
    }
    fout.close();
    fin.close();
    remove("Student.txt");
    rename("Student_tmp.txt", "Student.txt");
    cout << "Student deleted successfully." << endl;
}

void showStudent()
{
    ifstream fin("Student.txt", ios::binary);
    Student s;
    bool any = false;
    while (fin.read((char *)&s, sizeof(s))){
        s.display();
        any = true;
    }
    fin.close();
    if (!any) cout << "No student records found." << endl;
}

void StudentMenu(){
    char check;
    int roll;
    do{
        int option;
        cout << "Enter the option number to perform somme task" << endl;
        cout << "\n===== Student Menu =====" << endl;
        cout << "1. Insert"             << endl;
        cout << "2. Update"             << endl;
        cout << "3. Delete"             << endl;
        cout << "4. Show All Students"  << endl;
        cout << "5. Search"             << endl;
        cout << "Enter option: ";
        cin >> option;

        switch (option) {
            case 1: insertStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: showStudent();   break;
            case 5:
                cout << "Enter the roll number: ";
                cin >> roll;
                if (!searchStudent(roll, true))
                    cout << "Data not found." << endl;
                break;
            default:
                cout << "Invalid option!" << endl;
        }
        cout << "Do you want to continue in Student menu? (y/n): ";
        cin >> check;
    } while (check == 'y');
}