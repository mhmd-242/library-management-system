#ifndef BORROW_RECORD_H
#define BORROW_RECORD_H

#include <string>

class BorrowRecord {
private:
    std::string studentId;
    int bookId;
    std::string bookTitle;
    int daysKept;
    double fine;
    bool isReturned;

public:
    BorrowRecord();
    BorrowRecord(std::string stuId, int bkId, std::string bkTitle);

    std::string getStudentId() const;
    int getBookId() const;
    std::string getBookTitle() const;
    int getDaysKept() const;
    double getFine() const;
    bool getIsReturned() const;

    void setStudentId(std::string stuId);
    void setBookId(int bkId);
    void setBookTitle(std::string bkTitle);
    void setDaysKept(int days);
    void setFine(double fineAmount);
    void setIsReturned(bool returned);
};

#endif
