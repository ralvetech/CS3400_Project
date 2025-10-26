#ifndef TRANSACTIONHISTORY_H
#define TRANSACTIONHISTORY_H

#include "Date.h"
#include "Student.h"
#include "Book.h"
#include <iostream>
#include <string>

using namespace std;
enum class TransactionType { BORROW, RETURN, RESERVE, CANCEL_RESERVATION };

struct TransactionNode {
    TransactionType type;
    string student_id;
    string book_title;
    Date timestamp;
    TransactionNode* next;
    
    TransactionNode(TransactionType t, string sid, string btitle, Date ts) 
        : type(t), student_id(sid), book_title(btitle), timestamp(ts), next(nullptr) {}
};

class TransactionHistory {
private:
    TransactionNode* head;
    TransactionNode* tail;
    int size;
    
    string transactionTypeToString(TransactionType type) {
        switch (type) {
            case TransactionType::BORROW: return "BORROW";
            case TransactionType::RETURN: return "RETURN";
            case TransactionType::RESERVE: return "RESERVE";
            case TransactionType::CANCEL_RESERVATION: return "CANCEL_RESERVATION";
            default: return "UNKNOWN";
        }
    }
    
    void clear() {
        while (head) {
            TransactionNode* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr; size = 0;
    }
    
public:
    TransactionHistory() : head(nullptr), tail(nullptr), size(0) {}
    
    ~TransactionHistory() { clear(); }
    
    void addTransaction(TransactionType type, string student_id, string book_title) {
        Date now = Date::now();
        TransactionNode* newNode = new TransactionNode(type, student_id, book_title, now);
        
        if (!head) head = tail = newNode;
        else { tail->next = newNode; tail = newNode; }
        size++;
    }
    
    void displayAllTransactions() {
        TransactionNode* current = head;
        cout << "=== TRANSACTION HISTORY ===" << endl;
        if (!current) cout << "No transactions recorded." << endl;
        while (current) {
            cout << "Type: " << transactionTypeToString(current->type) 
                 << " | Student: " << current->student_id 
                 << " | Book: " << current->book_title 
                 << " | Time: " << current->timestamp.toReadableString() << endl;
            current = current->next;
        }
    }
    
    void displayStudentTransactions(string student_id) {
        TransactionNode* current = head;
        cout << "=== TRANSACTIONS FOR STUDENT: " << student_id << " ===" << endl;
        bool found = false;
        while (current) {
            if (current->student_id == student_id) {
                cout << "Type: " << transactionTypeToString(current->type) 
                     << " | Book: " << current->book_title 
                     << " | Time: " << current->timestamp.toString() << endl;
                found = true;
            }
            current = current->next;
        }
        if (!found) cout << "No transactions found." << endl;
    }
};

#endif