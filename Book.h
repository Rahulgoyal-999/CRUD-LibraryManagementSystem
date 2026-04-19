#pragma once
#include <iostream>
#include <fstream>
#include <string.h>
#include <ctime>
#include <iomanip>
using namespace std;

class Book{
    public:
    char book_name[30],book_author[50];
    int book_price,book_id;

    Book(int i=0,const char *n="",const char *a="",int p=0){
        book_id=i;
        strcpy(book_name,n);
        strcpy(book_author,a);
        book_price=p;
    }

    Book getObjectBook(Book b){
        cout<<"Enter the Book id, Book name, Book author and price of the Book"<<endl;
        cin>>b.book_id>>b.book_name>>b.book_author>>b.book_price;
        return b;
    }

    void display(){
        cout << "Book ID    : " << book_id     << endl;
        cout << "Book Name  : " << book_name   << endl;
        cout << "Author     : " << book_author << endl;
        cout << "Price      : " << book_price  << endl;
    }
};

void readBook(){
    ifstream fin("Book.txt");
    Book b;
    while (fin.read((char *)&b, sizeof(b))){
        b.display();
    }
    fin.close();
}

void writeBook(){
    char check;
    ofstream fout("Book.txt");
    Book b;
    do{
        b = b.getObjectBook(b);
        fout.write((char *)&b, sizeof(b));
        cout << "Do you want to continue further ? {y/n} : ";
        cin >> check;
    } while (check == 'y');
    fout.close();
}

bool searchBook(int id,bool flag){
    Book b;
    ifstream fin("Book.txt", ios::binary);
    while(fin.read((char *)&b,sizeof(b))){
        if (b.book_id == id) {
            fin.close();
            if (flag) b.display();
            return true;
        }
    }
    fin.close();
    return false;
}

void insertBook(){
    Book b;
    b = b.getObjectBook(b);
    if (searchBook(b.book_id,false)){
        cout<<"Book with this id alrady exists . please assign a new id."<<endl;
        return;
    }

    ifstream fin("Book.txt", ios::binary);
    ofstream fout("Book_tmp.txt", ios::binary);
    while (fin.read((char *)&b, sizeof(b))){
        fout.write((char *)&b, sizeof(b));
    }
    fout.write((char *)&b, sizeof(b));
    fout.close();
    fin.close();
    remove("Book.txt");
    rename("Book_tmp.txt", "Book.txt");
    cout << "Book inserted successfully." << endl;
}

void updateBook(){
    Book b1,b;
    cout << "Enter the updated info" << endl;
    b1 = b1.getObjectBook(b1);

    if (!searchBook(b1.book_id,false)){
        cout<<"Book with this id not exists . please try again."<<endl;
        return;
    }

    ifstream fin("Book.txt");
    ofstream fout("4.txt");
    while (fin.read((char *)&b, sizeof(b))){
        if (b.book_id != b1.book_id){
            fout.write((char *)&b, sizeof(b));
        }
        else{
            fout.write((char *)&b1, sizeof(b1));
        }
    }
    fout.close();
    fin.close();
    remove("Book.txt");
    rename("4.txt","Book.txt");
    rename("Book_tmp.txt", "Book.txt");
    cout << "Book updated successfully." << endl;
}

void deleteBook()
{
    int book_id;
    cout << "Enter the book id to check" << endl;
    cin >> book_id;
    if (!searchBook(book_id,false)){
        cout<<"This book id does not exists."<<endl;
        return;
    }

    Book b;
    ifstream fin("Book.txt");
    ofstream fout("4.txt");
    while (fin.read((char *)&b, sizeof(b))){
        if (b.book_id != book_id){
            fout.write((char *)&b, sizeof(b));
        }
    }
    fout.close();
    fin.close();
    remove("Book.txt");
    rename("Book_tmp.txt", "Book.txt");
    cout << "Book deleted successfully." << endl;
}

void showBook(){
    ifstream fin("Book.txt", ios::binary);
    Book b;
     bool any = false;
    while (fin.read((char *)&b, sizeof(b))) {
        b.display();
        any = true;
    }
    fin.close();
    if (!any) cout << "No book records found." << endl;
}

void BookMenu(){
    char check;
    int id;
    do{
        int option;
        cout << "\n===== Book Menu =====" << endl;
        cout << "1. Insert"           << endl;
        cout << "2. Update"           << endl;
        cout << "3. Delete"           << endl;
        cout << "4. Show All Books"   << endl;
        cout << "5. Search"           << endl;
        cout << "Enter option: ";
        cin >> option;
        switch (option){
            case 1: insertBook(); break;
            case 2: updateBook(); break;
            case 3: deleteBook(); break;
            case 4: showBook();   break;
            case 5:
                cout << "Enter the Book ID: ";
                cin >> id;
                if (!searchBook(id, true))
                    cout << "Book not found." << endl;
                break;
            default:
                cout << "Invalid option!" << endl;
        }
        cout<<"Do you want to continue further (y/n) : ";
        cin>>check;
    }
    while(check=='y');
}