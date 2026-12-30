#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "BorrowRecord.h"
#include <string>
#include <vector>

int getIntInput();
std::string getLineInput(const std::string& prompt);
std::string toLowerCase(std::string text);

void mainMenu(std::vector<Books>& list, std::vector<BorrowRecord>& records);
void librarian(std::vector<Books>& list, std::vector<BorrowRecord>& records);
bool librarianLogin();
void student(std::vector<Books>& list, std::vector<BorrowRecord>& records);
void displayBooks(const std::vector<Books>& list);
void addBook(std::vector<Books>& list);
void deleteBook(std::vector<Books>& list, const std::vector<BorrowRecord>& records);
void searchBooks(const std::vector<Books>& list);
void borrowBook(std::vector<Books>& list, std::vector<BorrowRecord>& records);
void returnBook(std::vector<Books>& list, std::vector<BorrowRecord>& records);
void displayBorrowRecords(const std::vector<BorrowRecord>& records);
void saveBooks(const std::vector<Books>& list);
void loadBooks(std::vector<Books>& list);
void saveBorrowRecords(const std::vector<BorrowRecord>& records);
void loadBorrowRecords(std::vector<BorrowRecord>& records);

#endif
