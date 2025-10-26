#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H

#include "BookIndex.h"
#include "HashTable.h"
#include "Reservation.h"
#include "BorrowingHistory.h"
#include "Transaction.h"
#include "Student.h"
#include "Book.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class LibrarySystem {
private:
    BookIndex bookIndex;
    HashTable<string, Reservation*> reservations;
    HashTable<string, Student> registeredStudents;
    HashTable<string, vector<Book>> authorIndex;
    BorrowingHistory borrowingHistory;
    TransactionHistory transactionHistory;
    
public:
    
    ~LibrarySystem() {
        auto allTitles = reservations.keys();
        for (const auto& title : allTitles) {
            Reservation** res = reservations.get(title);
            if (res) 
				delete *res;
        }
    }

    void addBook(Book book) {
        bookIndex.addBook(book);
        vector<Book>* authorBooks = authorIndex.get(book.get_author());
        if (authorBooks)
		 authorBooks->push_back(book);
        else { 
            vector<Book> newAuthorBooks{book}; 
            authorIndex.insert(book.get_author(), newAuthorBooks); 
        }
        cout << " Book added successfully: " << book.get_title() << endl;
    }
    
    void registerStudent(Student student) {
        registeredStudents.insert(student.get_student_id(), student);
        cout << " Student registered: " << student.get_name() << endl;
    }
    
    void borrowBook(string student_id, string book_title) {
        if (!registeredStudents.contains(student_id)) {
            cout << " Student not registered!" << endl; return;
        }
        
        Book* book = bookIndex.searchBook(book_title);
        if (!book) { 
			cout << " Book not found!" << endl; 
			return; 
		}
        
        if (borrowingHistory.isBookBorrowed(book_title)) {
            cout << "Book is currently borrowed. Adding to reservation queue..." << endl;
            reserveBook(student_id, book_title);
        } else {
            borrowingHistory.addBorrowRecord(student_id, book_title);
            transactionHistory.addTransaction(TransactionType::BORROW, student_id, book_title);
            cout << "Book borrowed successfully!" << endl;
        }
    }
    
    void returnBook(string student_id, string book_title) {
        borrowingHistory.markAsReturned(student_id, book_title);
        transactionHistory.addTransaction(TransactionType::RETURN, student_id, book_title);
        
        Reservation** resPtr = reservations.get(book_title);
        if (resPtr && (*resPtr)->hasReservations()) {
            string nextStudent = (*resPtr)->getNextInQueue();
            cout << "Book returned. Notifying next in queue: " << nextStudent << endl;
            (*resPtr)->removeNextReservation();
            if (!nextStudent.empty()) 
				borrowBook(nextStudent, book_title);
        } else {
            cout << " Book returned successfully!" << endl;
        }
    }
    
    void reserveBook(string student_id, string book_title) {
        if (!registeredStudents.contains(student_id)) {
            cout << " Student not registered!" << endl; 
			return;
        }
        
        Book* book = bookIndex.searchBook(book_title);
        if (!book) { 
			cout << "Book not found!" << endl; return;
		}
        
        Reservation** resPtr = reservations.get(book_title);
        if (resPtr) 
			(*resPtr)->addReservation(student_id);
        else { 
            Reservation* newRes = new Reservation(book_title); 
            newRes->addReservation(student_id); 
            reservations.insert(book_title, newRes); 
        }
        
        transactionHistory.addTransaction(TransactionType::RESERVE, student_id, book_title);
        cout << "Reservation added successfully!" << endl;
    }
    
    void searchBookByTitle(string title) {
        Book* book = bookIndex.searchBook(title);
        if (book) {
            cout << " Book found:" << endl;
            book->display();
            cout << "Status: " << (borrowingHistory.isBookBorrowed(title) ? "Borrowed" : "Available") << endl;
            
            Reservation** resPtr = reservations.get(title);
            if (resPtr) (*resPtr)->displayQueue();
        } else cout << " Book not found!" << endl;
    }
    
    void searchBooksByAuthor(string author) {
        vector<Book>* authorBooks = authorIndex.get(author);
        if (authorBooks && !authorBooks->empty()) {
            cout << "=== BOOKS BY " << author << " ===" << endl;
            for (const auto& book : *authorBooks) {
                cout << "Title: " << book.get_title() 
                     << " | Year: " << book.get_year() 
                     << " | Status: " << (borrowingHistory.isBookBorrowed(book.get_title()) ? "Borrowed" : "Available") << endl;
            }
        } else cout << " No books found by author: " << author << endl;
    }
    
    void displayAllBooks() { bookIndex.displayAllBooks(); }
    
    void displayAllStudents() {
        cout << "=== REGISTERED STUDENTS ===" << endl;
        auto studentIDs = registeredStudents.keys();
        if (studentIDs.empty()) { 
			cout << "No students registered." << endl; return;
		}
        for (const auto& id : studentIDs) {
            Student* student = registeredStudents.get(id);
            if (student) student->display();
        }
    }
    
    void displayAllTransactions() { 
		transactionHistory.displayAllTransactions();
	}
    
    void displayStudentHistory(string student_id) {
        if (!registeredStudents.contains(student_id)) {
            cout << " Student not registered!" << endl; return;
        }
        transactionHistory.displayStudentTransactions(student_id);
        borrowingHistory.displayStudentBorrowingHistory(student_id);
    }
    
    void displayOverdueBooks() { 
		borrowingHistory.displayOverdueBooks(); 
	}
    
    void displayReservationQueue(string book_title) {
        Reservation** resPtr = reservations.get(book_title);
        if (resPtr) (*resPtr)->displayQueue();
        else cout << "No reservations for book: " << book_title << endl;
    }
    
    bool isStudentRegistered(string student_id) { 
		return registeredStudents.contains(student_id); 
	}
    bool isBookAvailable(string book_title) { 
		return !borrowingHistory.isBookBorrowed(book_title); 
	}
};

#endif