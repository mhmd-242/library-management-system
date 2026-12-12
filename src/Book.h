#ifndef BOOK_H
#define BOOK_H

#include <string>

class Books {
private:
    int ID;
    std::string bookTitle;
    std::string bookAuthor;
    int quantity;

public:
    Books();
    Books(int id, std::string bkTitle, std::string bkAuthor, int qtty);

    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getQuantity() const;

    void setId(int id);
    void setTitle(std::string bkTitle);
    void setAuthor(std::string bkAuthor);
    void setQuantity(int qtty);
};

#endif
