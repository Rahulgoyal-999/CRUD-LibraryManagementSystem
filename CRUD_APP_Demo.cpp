#include <iostream>
using namespace std;

#include <fstream>
#include <string.h>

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
    Student getObject(Student s){
        cout<<"Enter name,class and roll number of a student";
        cin >> s.name >> s.clas >> s.roll_no;
        return s;
    }
    void display(){
        cout << "Name of the student is : " << name << endl;
        cout << "Class of the student is : " << clas << endl;
        cout << "Roll number of the student is : " << roll_no << endl;
    }
};

void read(){
    ifstream fin("4.txt");
    Student s;
    while (fin.read((char *)&s, sizeof(s))){
        s.display();
    }
    fin.close();
}

void write(){
    char check;
    ofstream fout("4.txt");
    Student s;
    do{
        s = s.getObject(s);
        fout.write((char *)&s, sizeof(s));
        cout << "Do you want to continue further ? {y/n} : ";
        cin >> check;
    } while (check == 'y');
    fout.close();
}

void readcopy()
{
    ifstream fin("5.txt");
    Student s;
    while (fin.read((char *)&s, sizeof(s))){
        s.display();
    }
    fin.close();
}

bool search(int roll,bool flag){
    Student s;
    // bool found=false;
    ifstream fin("4.txt");
    while(fin.read((char *)&s,sizeof(s))){
        if (s.roll_no==roll){
            if (flag){
                s.display();
            }
            // found=true;
            return true;
            break;
        }
    }
    if (s.roll_no!=roll){
        return false;
    }
    // if (!found){
    //     cout<<"Data not found"<<endl;
    // }
    fin.close();
}

void insert(){
    ifstream fin("4.txt");
    ofstream fout("5.txt");
    Student s;
    while (fin.read((char *)&s, sizeof(s))){
        fout.write((char *)&s, sizeof(s));
    }
    s = s.getObject(s);
    if (search(s.roll_no,false)){
        cout<<"Student with this  roll number alrady exists . please assign a new roll number."<<endl;
    }
    else{
        fout.write((char *)&s, sizeof(s));
    }
    fout.close();
    fin.close();
}

void update()
{
    int roll;
    ifstream fin("4.txt");
    ofstream fout("5.txt");
    Student s;
    cout << "Enter the roll number to check" << endl;
    cin >> roll;
    while (fin.read((char *)&s, sizeof(s))){
        if (s.roll_no!=roll){
            fout.write((char *)&s, sizeof(s));
        }
        else{
            cout << "Enter the updated info" << endl;
            s = s.getObject(s);
            if (search(s.roll_no,false)){
                cout<<"Student with this  roll number alrady exists . please assign a new roll number."<<endl;
            }
            else{
                fout.write((char *)&s, sizeof(s));
            }
        }
    }
    fout.close();
}

void delet()
{
    int roll;
    ifstream fin("4.txt");
    ofstream fout("5.txt");
    Student s;
    cout << "Enter the roll number to check" << endl;
    cin >> roll;
    if (!search(roll,false)){
        cout<<"This roll number does not exists."<<endl;
        return;
    }
    while (fin.read((char *)&s, sizeof(s))){
        if (s.roll_no!=roll){
            fout.write((char *)&s, sizeof(s));
        }
        else{

        }
    }
    fout.close();
}


void writ()
{
    ifstream fin("5.txt");
    Student s;
    while (fin.read((char *)&s, sizeof(s))){
        s.display();
    }
    fin.close();
}


void writecopy(){
    char check;
    int roll;
    do{
        int option;
        cout << "Enter the option number to perform somme task" << endl;
        cout<<"1. insert"<<endl;
        cout<<"2. update"<<endl;
        cout<<"3. delete"<<endl;
        cout<<"4. display"<<endl;
        cout<<"5. search"<<endl;
        cin >> option;
        switch (option)
        {
        case 1:
            insert();
            break;
        case 2:
            update();
            break;
        case 3:
            delet();
            break;
        case 4:
            writ();
            break;
        case 5:
            cout<<"Enter the roll number : ";
            cin>>roll;
            bool x;
            bool flag;
            flag=true;
            x=search(roll,flag);
            if (!x){
                cout<<"Data not found"<<endl;
            }
            break;
        default:
            cout << "Invalid option!" << endl;
        }
        cout<<"Do you want to continue further (y/n)";
        cin>>check;
    }
    while(check=='y');
}

int main(){
    write();
    // writecopy();
    // write();
    // read();
    // writecopy();
    // readcopy();
}