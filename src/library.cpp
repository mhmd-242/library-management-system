#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

class Books{
    private:
        int ID;
        string bookTitle;
        string bookAuthor;
        int quantity;

    public:
        Books(int id, string bkTitle, string bkAuthor, int qtty){
            ID = id;
            bookTitle = bkTitle;
            bookAuthor = bkAuthor;
            if(qtty >= 0){
                quantity = qtty;
            }
            else{
                cout << "Invalid quantity number for the book " << bookTitle << ". The quantity is set to 0." << endl;
                quantity = 0;
            }
        }
        int getId(){
          return ID;
        }
        string getTitle(){
          return bookTitle;
        }
        string getAuthor(){
          return bookAuthor;
        }
        int getQuantity(){
          return quantity;
        }
};

void mainMenu(Books list[], int count);
void librarian(Books list[], int count);
void student(Books list[], int count);
void displayBooks(Books list[], int count);

int main(){
    int bookCount = 4;
    Books booksList[4] = {
      Books(101, "The C++ Programming Language","Bjarne Stroustrup", 5),
      Books(102, "Clean Code", "Robert C. Martin", 3),
      Books(103, "Introduction to Algorithms", "Thomas H. Cormen", 2),
      Books(104, "Design Patterns", "Erich Gamma", 0)
    };
    mainMenu(booksList, bookCount);

    return 0;
}

void mainMenu(Books list[], int count){
    int mainMenuChoice = 0;
    
    do{
        cout << "==============================" << endl;
        cout << "Main Menu" << endl;
        cout << "Please choose your service" << endl;
        cout << "1. Librarian" << endl;
        cout << "2. Student" << endl;
        cout << "3. Exit system" << endl;
        cin >> mainMenuChoice;
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a valid input." << endl;
            continue;
        }
        switch(mainMenuChoice){
            case 1: 
                librarian(list, count);
                break;
            case 2:
                student(list, count);
                break;
            case 3:
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
                break;
            
        }
    }
    while(!(mainMenuChoice == 3));
}

void librarian(Books list[], int count){
  int librarianMenuChoice = 0;

  do{
    cout << "==============================" << endl;
    cout << "Librarian Menu" << endl;
    cout << "Please choose your service" << endl;
    cout << "1. Add book" << endl;
    cout << "2. Delete book" << endl;
    cout << "3. Display all books" << endl;
    cout << "4. View borrow records" << endl;
    cout << "5. Log out" << endl;
    cin  >> librarianMenuChoice;
    if(cin.fail()){
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid input! Please input a valid input." << endl;
      continue;
    }
    switch(librarianMenuChoice){
      case 1:
        cout << "Add book" << endl;
        break;
      case 2:
        cout << "Delete book" << endl;
        break;
      case 3:
        displayBooks(list, count);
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
  }
  while(!(librarianMenuChoice == 5));
}

void student(Books list[], int count){
  int studentMenuChoice = 0;

  do{
    cout << "==============================" << endl;
    cout << "Student Menu" << endl;
    cout << "Please choose your service." << endl;
    cout << "1. Display all books" << endl;
    cout << "2. Search for a book" << endl;
    cout << "3. Borrow a book" << endl;
    cout << "4. Return a book" << endl;
    cout << "5. Back to main menu" << endl;
    cin >> studentMenuChoice;
    if(cin.fail()){
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid input! Please input a valid input." << endl;
      continue; 
    }

    switch(studentMenuChoice){
      case 1: 
        displayBooks(list, count);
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
    }
  }
  while(!(studentMenuChoice == 5));
}
void displayBooks(Books list[], int count){
  cout << string(85, '=') << endl;
  cout << left << setw(6) << "ID"
       << left << setw(32) << "Title"
       << left << setw(22) << "Author"
       << left << setw(10) << "Quantity"
       << left << setw(15) << "Status"
       << endl;
  cout << string(85, '-')<< endl;

  for(int i = 0; i < count; i++){
    cout << left << setw(6) << list[i].getId();
    cout << left << setw(32) << list[i].getTitle();
    cout << left << setw(22) << list[i].getAuthor();
    cout << left << setw(10) << list[i].getQuantity();
    
    if(list[i].getQuantity() > 0){
      cout << left << setw(15) << "Available" << endl;
    }
    else{
      cout << left << setw(15) << "Not available" << endl;
    }
  }
  cout << string(85, '=') << endl;
}
