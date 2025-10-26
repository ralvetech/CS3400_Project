#ifndef RESERVATION_H
#define RESERVATION_H

#include <iostream>
#include <string>
#include <queue>

using namespace std;

class Reservation {
private:
    string book_title;
    queue<string> waiting_queue;
    
public:
    Reservation(string title) : book_title(title) {}
    
    void addReservation(string student_id) {
        waiting_queue.push(student_id);
    }
    
    string getNextInQueue() {
        return waiting_queue.empty() ? "" : waiting_queue.front();
    }
    
    void removeNextReservation() {
        if (!waiting_queue.empty()) waiting_queue.pop();
    }
    
    bool hasReservations() const { return !waiting_queue.empty(); }
    
    void displayQueue() {
        if (waiting_queue.empty()) {
            cout << "No reservations for book: " << book_title << endl;
            return;
        }
        
        cout << "Reservation queue for " << book_title << ":" << endl;
        queue<string> temp = waiting_queue;
        int position = 1;
        while (!temp.empty()) {
            cout << position << ". Student ID: " << temp.front() << endl;
            temp.pop();
            position++;
        }
    }
    
    string getBookTitle() const { return book_title; }
    int getQueueSize() const { return waiting_queue.size(); }
};

#endif