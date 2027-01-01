#include "Library.h"
#include <cctype>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <limits>

using namespace std;

const int ALLOWED_BORROW_DAYS = 7;
const double FINE_PER_DAY = 5.0; // 5 ETB per overdue day
const string LIBRARIAN_PASSWORD = "3434";
const int MAX_LOGIN_ATTEMPTS = 3;

int getIntInput()
{
    string input;
    while (true)
    {
        if (!getline(cin, input))
        {
            return -1;
        }
        try
        {
            size_t pos = 0;
            int value = stoi(input, &pos);
            if (pos == input.length())
            {
                return value;
            }
        }
        catch (...)
        {
            // Fall through to invalid input message
        }
        cout << "Invalid input! Please enter a valid number: ";
    }
}

string getLineInput(const string &prompt)
{
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

// Converts a string to lowercase one character at a time
string toLowerCase(string text)
{
    for (size_t i = 0; i < text.length(); i++)
    {
        text[i] = tolower(static_cast<unsigned char>(text[i]));
    }
    return text;
}

bool librarianLogin()
{
    for (int attemptsLeft = MAX_LOGIN_ATTEMPTS; attemptsLeft > 0; attemptsLeft--)
    {
        string input = getLineInput("Enter librarian password: ");

        if (input == LIBRARIAN_PASSWORD)
        {
            cout << "Login successful!" << endl;
            return true;
        }

        int remaining = attemptsLeft - 1;
        if (remaining > 0)
        {
            cout << "Incorrect password! " << remaining << " attempt(s) left." << endl;
        }
    }

    cout << "Too many failed attempts. Returning to main menu." << endl;
    return false;
}

void mainMenu(vector<Books> &list, vector<BorrowRecord> &records)
{
    int mainMenuChoice = 0;

    do
    {
        cout << "==============================" << endl;
        cout << "Main Menu" << endl;
        cout << "Please choose your service" << endl;
        cout << "1. Librarian" << endl;
        cout << "2. Student" << endl;
        cout << "3. Exit system" << endl;
        mainMenuChoice = getIntInput();

        switch (mainMenuChoice)
        {
        case 1:
            if (librarianLogin())
            {
                librarian(list, records);
            }
            break;
        case 2:
            student(list, records);
            break;
        case 3:
            break;
        default:
            cout << "Invalid choice! Please try again." << endl;
            break;
        }
    } while (mainMenuChoice != 3);
}

void librarian(vector<Books> &list, vector<BorrowRecord> &records)
{
    int librarianMenuChoice = 0;

    do
    {
        cout << "==============================" << endl;
        cout << "Librarian Menu" << endl;
        cout << "Please choose your service" << endl;
        cout << "1. Add book" << endl;
        cout << "2. Delete book" << endl;
        cout << "3. Display all books" << endl;
        cout << "4. View borrow records" << endl;
        cout << "5. Log out" << endl;
        librarianMenuChoice = getIntInput();

        switch (librarianMenuChoice)
        {
        case 1:
            addBook(list);
            break;
        case 2:
            deleteBook(list, records);
            break;
        case 3:
            displayBooks(list);
            break;
        case 4:
            displayBorrowRecords(records);
            break;
        case 5:
            break;
        default:
            cout << "Invalid choice! Please try again." << endl;
            break;
        }
    } while (librarianMenuChoice != 5);
}

void student(vector<Books> &list, vector<BorrowRecord> &records)
{
    int studentMenuChoice = 0;

    do
    {
        cout << "==============================" << endl;
        cout << "Student Menu" << endl;
        cout << "Please choose your service." << endl;
        cout << "1. Display all books" << endl;
        cout << "2. Search for a book" << endl;
        cout << "3. Borrow a book" << endl;
        cout << "4. Return a book" << endl;
        cout << "5. Back to main menu" << endl;
        studentMenuChoice = getIntInput();

        switch (studentMenuChoice)
        {
        case 1:
            displayBooks(list);
            break;
        case 2:
            searchBooks(list);
            break;
        case 3:
            borrowBook(list, records);
            break;
        case 4:
            returnBook(list, records);
            break;
        case 5:
            break;
        default:
            cout << "Invalid choice! Please try again." << endl;
            break;
        }
    } while (studentMenuChoice != 5);
}

void displayBooks(const vector<Books> &list)
{
    cout << string(85, '=') << endl;
    cout << left << setw(6) << "ID"
         << left << setw(32) << "Title"
         << left << setw(22) << "Author"
         << left << setw(10) << "Quantity"
         << left << setw(15) << "Status"
         << endl;
    cout << string(85, '-') << endl;

    for (size_t i = 0; i < list.size(); i++)
    {
        cout << left << setw(6) << list[i].getId()
             << left << setw(32) << list[i].getTitle()
             << left << setw(22) << list[i].getAuthor()
             << left << setw(10) << list[i].getQuantity();

        if (list[i].getQuantity() > 0)
        {
            cout << left << setw(15) << "Available" << endl;
        }
        else
        {
            cout << left << setw(15) << "Not available" << endl;
        }
    }
    cout << string(85, '=') << endl;
}

void addBook(vector<Books> &list)
{
    cout << "Enter Book ID: ";
    int id = getIntInput();

    // Make sure the Book ID is not already used
    for (size_t i = 0; i < list.size(); i++)
    {
        if (list[i].getId() == id)
        {
            cout << "A book with this ID already exists." << endl;
            return;
        }
    }

    string title = getLineInput("Enter Book Title: ");
    if (title.empty())
    {
        cout << "Book title cannot be empty." << endl;
        return;
    }

    string author = getLineInput("Enter Author Name: ");
    if (author.empty())
    {
        cout << "Author name cannot be empty." << endl;
        return;
    }

    cout << "Enter Quantity: ";
    int quantity = getIntInput();
    while (quantity < 0)
    {
        cout << "Quantity cannot be negative. Please enter a valid number: ";
        quantity = getIntInput();
    }

    Books newBook(id, title, author, quantity);
    list.push_back(newBook);

    saveBooks(list);

    cout << "Book added successfully!" << endl;
}

void deleteBook(vector<Books> &list, const vector<BorrowRecord> &records)
{
  cout << "Enter Book ID to delete: ";
  int id = getIntInput();

  int bookIndex = -1;
  for (size_t i = 0; i < list.size(); i++)
  {
    if (list[i].getId() == id)
    {
      bookIndex = static_cast<int>(i);
      break;
    }
  }

  if (bookIndex == -1)
  {
    cout << "Book not found." << endl;
    return;
  }

  // Do not delete a book that is currently borrowed and not yet returned
  for (size_t i = 0; i < records.size(); i++)
  {
    if (records[i].getBookId() == id && !records[i].getIsReturned())
    {
      cout << "Cannot delete this book because it is currently borrowed." << endl;
      return;
    }
  }

  cout << "\nBook to delete:" << endl;
  cout << "ID: " << list[bookIndex].getId() << endl;
  cout << "Title: " << list[bookIndex].getTitle() << endl;
  cout << "Author: " << list[bookIndex].getAuthor() << endl;
  cout << "Quantity: " << list[bookIndex].getQuantity() << endl;

  while (true)
  {
    string confirm = toLowerCase(getLineInput("Are you sure you want to delete this book? (y/n): "));

    if (!cin)
    {
      cout << "\nDeletion cancelled." << endl;
      return;
    }

    if (confirm == "y")
    {
      list.erase(list.begin() + bookIndex);
      saveBooks(list);
      cout << "Book deleted successfully!" << endl;
      return;
    }
    else if (confirm == "n")
    {
      cout << "Deletion cancelled." << endl;
      return;
    }
    else
    {
      cout << "Invalid input! Please enter y or n." << endl;
    }
  }
}


void searchBooks(const vector<Books> &list)
{
    int searchChoice = 0;

    do
    {
        cout << "==============================" << endl;
        cout << "Search Book" << endl;
        cout << "1. Search by ID" << endl;
        cout << "2. Search by Title" << endl;
        cout << "3. Search by Author" << endl;
        cout << "4. Back" << endl;
        searchChoice = getIntInput();

        vector<Books> results;

        if (searchChoice == 1)
        {
            cout << "Enter Book ID: ";
            int searchId = getIntInput();

            for (size_t i = 0; i < list.size(); i++)
            {
                if (list[i].getId() == searchId)
                {
                    results.push_back(list[i]);
                }
            }
        }
        else if (searchChoice == 2)
        {
            string query = getLineInput("Enter Book Title: ");
            string queryLower = toLowerCase(query);

            for (size_t i = 0; i < list.size(); i++)
            {
                string titleLower = toLowerCase(list[i].getTitle());
                if (titleLower.find(queryLower) != string::npos)
                {
                    results.push_back(list[i]);
                }
            }
        }
        else if (searchChoice == 3)
        {
            string query = getLineInput("Enter Author Name: ");
            string queryLower = toLowerCase(query);

            for (size_t i = 0; i < list.size(); i++)
            {
                string authorLower = toLowerCase(list[i].getAuthor());
                if (authorLower.find(queryLower) != string::npos)
                {
                    results.push_back(list[i]);
                }
            }
        }
        else if (searchChoice == 4)
        {
            break;
        }
        else
        {
            cout << "Invalid choice! Please try again." << endl;
            continue;
        }

        if (results.empty())
        {
            cout << "No matching books found." << endl;
        }
        else
        {
            displayBooks(results);
        }
    } while (searchChoice != 4);
}

void borrowBook(vector<Books> &list, vector<BorrowRecord> &records)
{
    string studentId = getLineInput("Enter your Student ID: ");
    if (studentId.empty())
    {
        cout << "Student ID cannot be empty." << endl;
        return;
    }

    cout << "Enter Book ID to borrow: ";
    int bookId = getIntInput();

    // Find the book in the library list
    int bookIndex = -1;
    for (size_t i = 0; i < list.size(); i++)
    {
        if (list[i].getId() == bookId)
        {
            bookIndex = static_cast<int>(i);
            break;
        }
    }

    if (bookIndex == -1)
    {
        cout << "Book not found." << endl;
        return;
    }

    if (list[bookIndex].getQuantity() <= 0)
    {
        cout << "Sorry, this book is currently not available." << endl;
        return;
    }

    // Check if the same student already borrowed this book and has not returned it
    string studentIdLower = toLowerCase(studentId);
    for (size_t i = 0; i < records.size(); i++)
    {
        if (toLowerCase(records[i].getStudentId()) == studentIdLower &&
            records[i].getBookId() == bookId &&
            !records[i].getIsReturned())
        {
            cout << "You have already borrowed this book and have not returned it yet." << endl;
            return;
        }
    }

    // Decrease available quantity and save the borrow record
    list[bookIndex].setQuantity(list[bookIndex].getQuantity() - 1);
    BorrowRecord newRecord(studentId, bookId, list[bookIndex].getTitle());
    records.push_back(newRecord);

    saveBooks(list);
    saveBorrowRecords(records);

    cout << "Book borrowed successfully!" << endl;
    cout << "Book: " << list[bookIndex].getTitle() << endl;
    cout << "Please return within " << ALLOWED_BORROW_DAYS
         << " days. Late fine is " << FINE_PER_DAY << " ETB per overdue day." << endl;
}

void returnBook(vector<Books> &list, vector<BorrowRecord> &records)
{
    string studentId = getLineInput("Enter your Student ID: ");
    if (studentId.empty())
    {
        cout << "Student ID cannot be empty." << endl;
        return;
    }

    cout << "Enter Book ID to return: ";
    int bookId = getIntInput();

    // Find the active (unreturned) borrow record for this student and book
    int recordIndex = -1;
    string studentIdLower = toLowerCase(studentId);
    for (size_t i = 0; i < records.size(); i++)
    {
        if (toLowerCase(records[i].getStudentId()) == studentIdLower &&
            records[i].getBookId() == bookId &&
            !records[i].getIsReturned())
        {
            recordIndex = static_cast<int>(i);
            break;
        }
    }

    if (recordIndex == -1)
    {
        cout << "No active borrow record found for this Student ID and Book ID." << endl;
        return;
    }

    cout << "How many days was the book kept? ";
    int daysKept = getIntInput();
    while (daysKept < 0)
    {
        cout << "Days cannot be negative. Please enter a valid number: ";
        daysKept = getIntInput();
    }

    // Calculate overdue days and fine (5 ETB per day after 7 days)
    int overdueDays = 0;
    double fine = 0.0;
    if (daysKept > ALLOWED_BORROW_DAYS)
    {
        overdueDays = daysKept - ALLOWED_BORROW_DAYS;
        fine = overdueDays * FINE_PER_DAY;
    }

    // Update the borrow record
    records[recordIndex].setDaysKept(daysKept);
    records[recordIndex].setFine(fine);
    records[recordIndex].setIsReturned(true);

    // Increase the book quantity back by 1
    for (size_t i = 0; i < list.size(); i++)
    {
        if (list[i].getId() == bookId)
        {
            list[i].setQuantity(list[i].getQuantity() + 1);
            break;
        }
    }

    saveBooks(list);
    saveBorrowRecords(records);

    cout << "Book returned successfully!" << endl;
    if (overdueDays > 0)
    {
        cout << "Overdue by " << overdueDays << " day(s)." << endl;
        cout << "Total fine: " << fixed << setprecision(2) << fine << " ETB" << endl;
    }
    else
    {
        cout << "Returned on time. No fine!" << endl;
    }
}

void displayBorrowRecords(const vector<BorrowRecord> &records)
{
    if (records.empty())
    {
        cout << "No borrow records found." << endl;
        return;
    }

    cout << string(90, '=') << endl;
    cout << left << setw(16) << "Student ID"
         << left << setw(10) << "Book ID"
         << left << setw(30) << "Title"
         << left << setw(11) << "Status"
         << left << setw(11) << "Days Kept"
         << left << setw(12) << "Fine (ETB)"
         << endl;
    cout << string(90, '-') << endl;

    for (size_t i = 0; i < records.size(); i++)
    {
        cout << left << setw(16) << records[i].getStudentId()
             << left << setw(10) << records[i].getBookId()
             << left << setw(30) << records[i].getBookTitle();

        if (records[i].getIsReturned())
        {
            cout << left << setw(11) << "Returned"
                 << left << setw(11) << records[i].getDaysKept()
                 << left << setw(12) << fixed << setprecision(2) << records[i].getFine()
                 << endl;
        }
        else
        {
            cout << left << setw(11) << "Borrowed"
                 << left << setw(11) << "-"
                 << left << setw(12) << "-"
                 << endl;
        }
    }
    cout << string(90, '=') << endl;
}

void saveBooks(const vector<Books>& list) {
    ofstream file("data/books.txt");

    if (!file) {
        cout<< "Error opening books file!" <<endl;
        return;
    }

    for (size_t i = 0; i < list.size(); i++) {
        file << list[i].getId() <<endl;
        file << list[i].getTitle() <<endl;
        file << list[i].getAuthor() <<endl;
        file << list[i].getQuantity() <<endl;
    }

    file.close();

    cout<< "Books saved successfully!" <<endl;

}

void loadBooks(vector<Books>& list) {
    ifstream file("data/books.txt");

    if (!file) {
        cout<< "No saved book file found. Using default books." <<endl;
        return;
    }

    list.clear();

    int id;
    string title;
    string author;
    int quantity;

    while(file >> id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(file, title);
        getline(file, author);

        file >> quantity;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        Books newBook(id, title, author, quantity);
        list.push_back(newBook);
    }

    file.close();

    cout<< "Books loaded successfully!" <<endl;
}

void saveBorrowRecords(const vector<BorrowRecord>& records) {
    ofstream file("data/borrow_records.txt");

    if(!file) {
        cout<< "Error opening borrowing records file!" <<endl;
        return;
    }

    for (size_t i = 0; i < records.size(); i++) {
        file << records[i].getStudentId() <<endl;
        file << records[i].getBookId() <<endl;
        file << records[i].getBookTitle() <<endl;
        file << records[i].getDaysKept() <<endl;
        file << records[i].getFine() <<endl;
        file << records[i].getIsReturned() <<endl;
    }

    file.close();

    cout<< "Borrowing records saved successfully!" <<endl;
}

void loadBorrowRecords(vector<BorrowRecord>& records) {
    ifstream file("data/borrow_records.txt");

    if(!file) {
        cout<< "No saved borrowing records found!" <<endl;
        return;
    }

    records.clear();

    string studentId;
    int bookId;
    string bookTitle;
    int daysKept;
    double fine;
    int returned;

    while (getline(file, studentId)) {
        if (!(file >> bookId)) {
            break;
        }

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(file, bookTitle)) {
            break;
        }
        if (!(file >> daysKept >> fine >> returned)) {
            break;
        }

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        BorrowRecord record(studentId, bookId, bookTitle);

        record.setDaysKept(daysKept);
        record.setFine(fine);
        record.setIsReturned(returned != 0);

        records.push_back(record);
    }

    file.close();

    cout<< "Borrowing records loaded successfully!" <<endl;
}
