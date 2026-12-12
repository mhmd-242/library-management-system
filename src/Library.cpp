#include "Library.h"
#include <iomanip>
#include <iostream>

using namespace std;

int getIntInput() {
    string input;
    while (true) {
        if (!getline(cin, input)) {
            return -1;
        }
        try {
            size_t pos = 0;
            int value = stoi(input, &pos);
            if (pos == input.length()) {
                return value;
            }
        } catch (...) {
            // Fall through to invalid input message
        }
        cout << "Invalid input! Please enter a valid number: ";
    }
}

string getLineInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

void mainMenu(vector<Books>& list) {
    int mainMenuChoice = 0;

    do {
        cout << "==============================" << endl;
        cout << "Main Menu" << endl;
        cout << "Please choose your service" << endl;
        cout << "1. Librarian" << endl;
        cout << "2. Student" << endl;
        cout << "3. Exit system" << endl;
        mainMenuChoice = getIntInput();

        switch (mainMenuChoice) {
            case 1:
                librarian(list);
                break;
            case 2:
                student(list);
                break;
            case 3:
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
                break;
        }
    } while (mainMenuChoice != 3);
}

void librarian(vector<Books>& list) {
    int librarianMenuChoice = 0;

    do {
        cout << "==============================" << endl;
        cout << "Librarian Menu" << endl;
        cout << "Please choose your service" << endl;
        cout << "1. Add book" << endl;
        cout << "2. Delete book" << endl;
        cout << "3. Display all books" << endl;
        cout << "4. View borrow records" << endl;
        cout << "5. Log out" << endl;
        librarianMenuChoice = getIntInput();

        switch (librarianMenuChoice) {
            case 1:
                cout << "Add book" << endl;
                break;
            case 2:
                cout << "Delete book" << endl;
                break;
            case 3:
                displayBooks(list);
                break;
            case 4:
                cout << "View borrow records" << endl;
                break;
            case 5:
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
                break;
        }
    } while (librarianMenuChoice != 5);
}

void student(vector<Books>& list) {
    int studentMenuChoice = 0;

    do {
        cout << "==============================" << endl;
        cout << "Student Menu" << endl;
        cout << "Please choose your service." << endl;
        cout << "1. Display all books" << endl;
        cout << "2. Search for a book" << endl;
        cout << "3. Borrow a book" << endl;
        cout << "4. Return a book" << endl;
        cout << "5. Back to main menu" << endl;
        studentMenuChoice = getIntInput();

        switch (studentMenuChoice) {
            case 1:
                displayBooks(list);
                break;
            case 2:
                cout << "Search for a book" << endl;
                break;
            case 3:
                cout << "Borrow a book" << endl;
                break;
            case 4:
                cout << "Return a book" << endl;
                break;
            case 5:
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
                break;
        }
    } while (studentMenuChoice != 5);
}

void displayBooks(const vector<Books>& list) {
    cout << string(85, '=') << endl;
    cout << left << setw(6) << "ID"
         << left << setw(32) << "Title"
         << left << setw(22) << "Author"
         << left << setw(10) << "Quantity"
         << left << setw(15) << "Status"
         << endl;
    cout << string(85, '-') << endl;

    for (size_t i = 0; i < list.size(); i++) {
        cout << left << setw(6) << list[i].getId()
             << left << setw(32) << list[i].getTitle()
             << left << setw(22) << list[i].getAuthor()
             << left << setw(10) << list[i].getQuantity();

        if (list[i].getQuantity() > 0) {
            cout << left << setw(15) << "Available" << endl;
        } else {
            cout << left << setw(15) << "Not available" << endl;
        }
    }
    cout << string(85, '=') << endl;
}
