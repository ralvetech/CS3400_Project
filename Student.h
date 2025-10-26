#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>

using namespace std;

enum class student_status { REGISTERED, UNREGISTERED };

class Student {
    string name;
    string student_id;
    student_status status;
public:
    Student() : name(""), student_id(""), status(student_status::REGISTERED) {}
    Student(string name_in, string id_in, student_status status_in)
        : name(name_in), student_id(id_in), status(status_in) {}
    
    string get_name() const { return name; }
    string get_student_id() const { return student_id; }
    student_status get_status() const { return status; }
    
    Student& operator=(const Student& other) {
        if(this == &other) return *this;
        this->name = other.get_name();
        this->student_id = other.get_student_id();
        this->status = other.get_status();
        return *this;
    }
    
    void display() const {
        cout << "ID: " << student_id << " | Name: " << name 
             << " | Status: " << (status == student_status::REGISTERED ? "Registered" : "Unregistered") << endl;
    }
};

#endif