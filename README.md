# Library Management System (C++)

A console-based Library Management System built with C++ using object-oriented programming and file handling.

## Features
- Add books with unique IDs
- Display all book records
- Search by book title or author
- Issue available books
- Return issued books
- Persist records in `books.txt`

## Book details
Each record stores a book ID, title, author, and issue status.

## Requirements
- C++ compiler (g++, MinGW, or Code::Blocks)
- C++11 or later

## Compile and run

### Windows
```bash
g++ main.cpp -o library_management
library_management.exe
```

### Linux / macOS
```bash
g++ main.cpp -o library_management
./library_management
```

The program creates `books.txt` in the working directory when records are saved.

## Project structure
```text
Library-Management-System/
├── main.cpp
├── README.md
└── .gitignore
```

## Concepts used
- Classes and objects
- Encapsulation
- Vectors and functions
- Loops and conditional statements
- File handling with `ifstream` and `ofstream`
- Menu-driven programming

## Note
This is an educational demonstration project, not a production library platform.
