# 📚 Library Management System (CRUD)

A console-based **Library Management System** built in **C++** that manages **Students, Books, and Issue records** using binary file handling. The system includes a **role-based login system** for secure access.

---

## 🚀 Features

### 🔐 Role-Based Login System

* **Admin** — Full access (Insert, Update, Delete, Search, Show, Manage Users)
* **Librarian** — Manage issues, Search and View records
* **Guest** — Search and View only

---

### 👨‍🎓 Student Management

* Add student records
* Update student details
* Delete student records
* Search student
* Display all students

---

### 📖 Book Management

* Add book records
* Update book details
* Delete books
* Search books
* Display all books

---

### 📋 Issue Management

* Issue books to students
* Validation checks (student & book existence)
* Update/Delete issue records
* Search and display issue records

---

### 💾 File Handling

* Data stored in **binary `.txt` files**
* Uses `fstream` with `ios::binary`
* Safe update/delete using **temporary files**

Files used:

* `Student.txt`
* `Book.txt`
* `Issue.txt`
* `Users.dat`

---

## 🗂️ Project Structure

```
CRUD-libraryManagementSystem/
├── Auth.h               # Login system (Admin, Librarian, Guest)
├── Book.h               # Book class with CRUD operations
├── Issue.h              # Issue class with CRUD operations
├── student.h            # Student class with CRUD operations
├── CRUD_APP_Main.cpp    # Main application (menu-driven)
├── CRUD_APP_Demo.cpp    # Demo/testing file
└── .gitignore           # Ignores data & temp files
```

---

## ⚙️ How It Works

* Data is stored as **raw structs in binary files**
* Insert/Update/Delete operations:

  * Data is written to a **temporary file**
  * Then replaces original file

Temporary files:

* `Student_tmp.txt`
* `Book_tmp.txt`
* `Issue_tmp.txt`

---

## 💻 How to Run

### 🔧 Prerequisites

* C++ Compiler (**g++ recommended**)
* Any IDE (VS Code, Code::Blocks, Dev-C++) or terminal

---

### ▶️ Compile & Run

```bash
g++ CRUD_APP_Main.cpp -o library
./library
```

---

## 🔑 Default Login Credentials

| Username  | Password | Role      |
| --------- | -------- | --------- |
| admin     | admin123 | Admin     |
| librarian | lib123   | Librarian |
| guest     | guest123 | Guest     |

👉 Admin can:

* Add new users
* Change passwords

---

## 📋 Menu Overview

```
Main Menu
├── 1. Student
│     ├── Insert / Update / Delete / Show All / Search
├── 2. Book
│     ├── Insert / Update / Delete / Show All / Search
├── 3. Issue
│     ├── Insert / Update / Delete / Show All / Search
└── 4. Add User        (Admin only)
    5. Change Password (Admin only)
```

---

## 📁 Data Files

These files are **auto-generated at runtime**:

| File        | Description      |
| ----------- | ---------------- |
| Student.txt | Student records  |
| Book.txt    | Book records     |
| Issue.txt   | Issue records    |
| Users.dat   | User credentials |

> ⚠️ These files are excluded from Git using `.gitignore`

---

## 🛠️ Tech Stack

* **Language:** C++
* **Concepts Used:**

  * Object-Oriented Programming (OOP)
  * File Handling (Binary Files)
  * Struct-based Storage
  * Menu-driven CLI Design

---

## 📌 Future Improvements

* Add GUI (using Qt / Web interface)
* Add return book functionality
* Fine calculation system
* Database integration (MySQL / MongoDB)

---

## 👨‍💻 Author

**Rahul Kumar Goyal**
GitHub: [@rahulgoyal1509](https://github.com/rahulgoyal1509)

---

## ⭐ Support

If you found this project helpful:

* ⭐ Star the repository
* 🍴 Fork it
* 🛠️ Contribute

---
