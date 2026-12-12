#include "Book.h"
#include <iostream>

using namespace std;

Books::Books() {
    ID = 0;
    bookTitle = "";
    bookAuthor = "";
    quantity = 0;
}

Books::Books(int id, string bkTitle, string bkAuthor, int qtty) {
    ID = id;
    bookTitle = bkTitle;
    bookAuthor = bkAuthor;
    setQuantity(qtty);
}

int Books::getId() const {
    return ID;
}

string Books::getTitle() const {
    return bookTitle;
}

string Books::getAuthor() const {
    return bookAuthor;
}

int Books::getQuantity() const {
    return quantity;
}

void Books::setId(int id) {
    ID = id;
}

void Books::setTitle(string bkTitle) {
    bookTitle = bkTitle;
}

void Books::setAuthor(string bkAuthor) {
    bookAuthor = bkAuthor;
}

void Books::setQuantity(int qtty) {
    if (qtty >= 0) {
        quantity = qtty;
    } else {
        cout << "Invalid quantity number for the book " << bookTitle
             << ". The quantity is set to 0." << endl;
        quantity = 0;
    }
}
