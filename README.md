# Library Management System

A simple console-based Library Management System written in C++ for our Computer Programming II group assignment.

## Features

### Librarian Menu
- Login-protected librarian access
- Add a new book
- Delete a book (blocked if the book is currently borrowed)
- Display all books
- View borrow records

### Student Menu
- Display all books
- Search for a book by ID, title, or author (case-insensitive)
- Borrow a book
- Return a book with overdue fine calculation (7 days allowed, 5 ETB per overdue day)

## Project Structure

- `src/main.cpp`: Entry point with sample books and borrow records list
- `src/Book.h` / `src/Book.cpp`: `Books` class definition and implementation
- `src/BorrowRecord.h` / `src/BorrowRecord.cpp`: `BorrowRecord` class for tracking borrows and fines
- `src/Library.h` / `src/Library.cpp`: Menus, input helpers, file persistence, and library operations
- `data/books.txt`: Stored book records
- `data/borrow_records.txt`: Stored borrow history records

## How to Compile and Run

Make sure you have a C++ compiler installed (such as `g++` via MinGW on Windows, or `g++` on Linux/macOS). Open a terminal in the project root folder, then run the commands for your system.

### Windows (PowerShell or Command Prompt)
```powershell
g++ -std=c++17 src/main.cpp src/Book.cpp src/BorrowRecord.cpp src/Library.cpp -o library.exe
.\library.exe
```

### Linux / macOS
```bash
g++ -std=c++17 src/main.cpp src/Book.cpp src/BorrowRecord.cpp src/Library.cpp -o library
./library
```

### Using an IDE (Code::Blocks, Dev-C++, or VS Code)
Create a C++ console project, include all `.cpp` and `.h` files from the `src/` folder, and click Build and Run.
