#include <iostream>
#include <string>
#include "LibrarySystem.h"

using namespace std;

int main() {
    LibrarySystem library;
    int choice;
    
    cout << " Welcome to NUL Smart Library System!" << endl;
    cout << "Initializing with sample data..." << endl;
    
    do {
         cout << "\n=== NUL SMART LIBRARY SYSTEM ===" << endl;
		 cout << "1.  Add Book" << endl;
		 cout << "2.  Register Student" << endl;
		 cout << "3.  Display All Books" << endl;
		 cout << "4.  Display All Students" << endl;
		 cout << "5.  Search Book by Title" << endl;
		 cout << "6.  Search Books by Author" << endl;
		 cout << "7.  Borrow Book" << endl;
		 cout << "8.  Return Book" << endl;
		 cout << "9.  Reserve Book" << endl;
		 cout << "10. Display Reservation Queue" << endl;
		 cout << "11. Display Student History" << endl;
		 cout << "12. Display All Transactions" << endl;
		 cout << "13. Display Overdue Books" << endl;
		 cout << "14. Exit" << endl;
		 cout << "Enter your choice (1-14): ";
        cin >> choice;
        switch (choice) {
            case 1: {
                string title, author;
                int year;
                cout << "Enter book title: ";
				cin>>title;
                cout << "Enter author: "; 
				cin>>author;
                cout << "Enter publication year: "; 
				cin >> year;
                library.addBook(Book(title, author, year));
                break;
            }
            
            case 2: {
                string name, id;
                cout << "Enter student name: ";
				cin>>name;
                cout << "Enter student ID: ";
				cin>>id;
                library.registerStudent(Student(name, id, student_status::REGISTERED));
                break;
            }
            
            case 3:
                library.displayAllBooks();
                break;
                
            case 4:
                library.displayAllStudents();
                break;
                
            case 5: {
                string title;
                cout << "Enter book title to search: "; 
				cin>>title;
                library.searchBookByTitle(title);
                break;
            }
            
            case 6: {
                string author;
                cout << "Enter author name: "; 
				cin>>author;
                library.searchBooksByAuthor(author);
                break;
            }
            
            case 7: {
                string student_id, book_title;
                cout << "Enter student ID: "; 
				cin>>student_id;
                cout << "Enter book title: "; 
				cin>>book_title;
                library.borrowBook(student_id, book_title);
                break;
            }
            
            case 8: {
                string student_id, book_title;
                cout << "Enter student ID: ";
                cin>>student_id;
                cout << "Enter book title: "; 
				cin>>book_title;
                library.returnBook(student_id, book_title);
                break;
            }
            
            case 9: {
                string student_id, book_title;
                cout << "Enter student ID: "; 
			    cin>>student_id;
                cout << "Enter book title: "; 
				cin>>book_title;
                library.reserveBook(student_id, book_title);
                break;
            }
            
            case 10: {
                string book_title;
                cout << "Enter book title: "; 
				cin>>book_title;
                library.displayReservationQueue(book_title);
                break;
            }
            
            case 11: {
                string student_id;
                cout << "Enter student ID: "; 
				cin>>student_id;
                library.displayStudentHistory(student_id);
                break;
            }
            
            case 12:
                library.displayAllTransactions();
                break;
                
            case 13:
                library.displayOverdueBooks();
                break;
                
            case 14:
                cout << "Exiting...... " << endl;
                break;
                
            default:
                cout << " Invalid choice! Please enter 1-14." << endl;
        }
        
        if (choice != 14) {
            cout << "\nPress Enter to continue...";
            cin.get();
        }
        
    } while (choice != 14);
    
    return 0;
}