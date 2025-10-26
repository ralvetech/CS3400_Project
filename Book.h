#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>

using namespace std;

class Book {
    string title;
    string author;
    int publicationYear;
public:
    Book() : title(""), author(""), publicationYear(0) {}
    Book(string title_in, string author_in, int year_in) 
        : title(title_in), author(author_in), publicationYear(year_in) {}
    
    string get_title() const { return title; }
    string get_author() const { return author; }
    int get_year() const { return publicationYear; }
    
    Book& operator=(const Book& other) {
        if(this == &other) return *this;
        this->author = other.get_author();
        this->publicationYear = other.get_year();
        this->title = other.get_title();
        return *this;
    }
    
    void display() const {
         cout<< "Title: " << title << " | Author: " << author <<endl;
         cout << " | Year: " << publicationYear << endl;
    }
};

#endif