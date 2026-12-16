#include "BorrowRecord.h"

using namespace std;

BorrowRecord::BorrowRecord() {
    studentId = "";
    bookId = 0;
    bookTitle = "";
    daysKept = 0;
    fine = 0.0;
    isReturned = false;
}

BorrowRecord::BorrowRecord(string stuId, int bkId, string bkTitle) {
    studentId = stuId;
    bookId = bkId;
    bookTitle = bkTitle;
    daysKept = 0;
    fine = 0.0;
    isReturned = false;
}

string BorrowRecord::getStudentId() const {
    return studentId;
}

int BorrowRecord::getBookId() const {
    return bookId;
}

string BorrowRecord::getBookTitle() const {
    return bookTitle;
}

int BorrowRecord::getDaysKept() const {
    return daysKept;
}

double BorrowRecord::getFine() const {
    return fine;
}

bool BorrowRecord::getIsReturned() const {
    return isReturned;
}

void BorrowRecord::setStudentId(string stuId) {
    studentId = stuId;
}

void BorrowRecord::setBookId(int bkId) {
    bookId = bkId;
}

void BorrowRecord::setBookTitle(string bkTitle) {
    bookTitle = bkTitle;
}

void BorrowRecord::setDaysKept(int days) {
    if (days >= 0) {
        daysKept = days;
    } else {
        daysKept = 0;
    }
}

void BorrowRecord::setFine(double fineAmount) {
    if (fineAmount >= 0.0) {
        fine = fineAmount;
    } else {
        fine = 0.0;
    }
}

void BorrowRecord::setIsReturned(bool returned) {
    isReturned = returned;
}
