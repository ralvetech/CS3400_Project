#ifndef BORROWINGHISTORY_H
#define BORROWINGHISTORY_H

#include "Date.h"
#include "Book.h"
#include "Student.h"
#include <vector>
#include <iostream>
#include <string>

using namespace std;

class BorrowingHistory {
private:
    struct BorrowRecord {
        string student_id;
        string book_title;
        Date borrow_date;
        Date return_date;
        bool returned;
        
        BorrowRecord(string sid, string btitle, Date bdate) 
            : student_id(sid), book_title(btitle), borrow_date(bdate), returned(false) {}
    };
    
    vector<BorrowRecord> records;
    
public:
    void addBorrowRecord(string student_id, string book_title) {
        records.emplace_back(student_id, book_title, Date::now());
    }
    
    void markAsReturned(string student_id, string book_title) {
        for (auto& record : records) {
            if (record.student_id == student_id && record.book_title == book_title && !record.returned) {
                record.returned = true;
                record.return_date = Date::now();
                return;
            }
        }
    }
    
    void displayStudentBorrowingHistory(string student_id) {
        cout << "=== BORROWING HISTORY FOR STUDENT: " << student_id << " ===" << endl;
        bool found = false;
        for (const auto& record : records) {
            if (record.student_id == student_id) {
                cout << "Book: " << record.book_title 
                     << " | Borrowed: " << record.borrow_date.toReadableString()
                     << " | Returned: " << (record.returned ? record.return_date.toReadableString() : "Not returned yet") << endl;
                found = true;
            }
        }
        if (!found) cout << "No borrowing history found." << endl;
    }
    
    void displayOverdueBooks() {
        Date twoWeeksAgo = Date::now().addDays(-14);
        cout << "=== OVERDUE BOOKS ===" << endl;
        bool found = false;
        
        for (const auto& record : records) {
            if (!record.returned && record.borrow_date < twoWeeksAgo) {
                int daysOverdue = twoWeeksAgo.daysDifference(record.borrow_date);
                cout << "Book: " << record.book_title 
                     << " | Student: " << record.student_id 
                     << " | Days overdue: " << abs(daysOverdue) << endl;
                found = true;
            }
        }
        if (!found) cout << "No overdue books found." << endl;
    }
    
    bool isBookBorrowed(string book_title) {
        for (const auto& record : records) {
            if (record.book_title == book_title && !record.returned) return true;
        }
        return false;
    }
    
    string getCurrentBorrower(string book_title) {
        for (const auto& record : records) {
            if (record.book_title == book_title && !record.returned) return record.student_id;
        }
        return "";
    }
};

#endif