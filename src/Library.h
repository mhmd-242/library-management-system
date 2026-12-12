#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include <string>
#include <vector>

int getIntInput();
std::string getLineInput(const std::string& prompt);

void mainMenu(std::vector<Books>& list);
void librarian(std::vector<Books>& list);
void student(std::vector<Books>& list);
void displayBooks(const std::vector<Books>& list);

#endif
