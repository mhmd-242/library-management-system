#include "Book.h"
#include "BorrowRecord.h"
#include "Library.h"
#include <vector>

using namespace std;

int main() {
    vector<Books> booksList = {
        Books(101, "The C++ Programming Language", "Bjarne Stroustrup", 5),
        Books(102, "Clean Code", "Robert C. Martin", 3),
        Books(103, "Introduction to Algorithms", "Thomas H. Cormen", 2),
        Books(104, "Design Patterns", "Erich Gamma", 0)
    };
    vector<BorrowRecord> borrowRecords;

    loadBooks(booksList);
    loadBorrowRecords(borrowRecords);

    mainMenu(booksList, borrowRecords);

    return 0;
}
