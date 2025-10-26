#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class Date {
private:
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int second;

    bool isLeapYear(int y) const {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    int daysInMonth(int m, int y) const {
        switch (m) {
            case 1: case 3: case 5: case 7: case 8: case 10: case 12: return 31;
            case 4: case 6: case 9: case 11: return 30;
            case 2: return isLeapYear(y) ? 29 : 28;
            default: return 0;
        }
    }

    bool isValidDate(int d, int m, int y) const {
        if (y < 1900 || y > 2100) return false;
        if (m < 1 || m > 12) return false;
        if (d < 1 || d > daysInMonth(m, y)) return false;
        return true;
    }

    bool isValidTime(int h, int m, int s) const {
        return (h >= 0 && h <= 23) && (m >= 0 && m <= 59) && (s >= 0 && s <= 59);
    }

public:
    Date() : day(1), month(1), year(1900), hour(0), minute(0), second(0) {}
    
    Date(int d, int m, int y) : day(d), month(m), year(y), hour(0), minute(0), second(0) {
        if (!isValidDate(d, m, y)) { day = 1; month = 1; year = 1900; }
    }
    
    Date(int d, int m, int y, int h, int min, int s) 
        : day(d), month(m), year(y), hour(h), minute(min), second(s) {
        if (!isValidDate(d, m, y) || !isValidTime(h, min, s)) {
            day = 1; month = 1; year = 1900; hour = 0; minute = 0; second = 0;
        }
    }

    static Date now() {
        return Date(26, 10, 2023, 14, 30, 45);
    }

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }

    bool operator==(const Date& other) const {
        return year == other.year && month == other.month && day == other.day &&
               hour == other.hour && minute == other.minute && second == other.second;
    }

    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        if (day != other.day) return day < other.day;
        if (hour != other.hour) return hour < other.hour;
        if (minute != other.minute) return minute < other.minute;
        return second < other.second;
    }

    bool operator>(const Date& other) const { return other < *this; }
    bool operator<=(const Date& other) const { return !(other < *this); }
    bool operator>=(const Date& other) const { return !(*this < other); }

    Date addDays(int days) const {
        Date result = *this;
        while (days > 0) {
            int daysInCurrentMonth = daysInMonth(result.month, result.year);
            if (result.day + days <= daysInCurrentMonth) {
                result.day += days;
                break;
            } else {
                days -= (daysInCurrentMonth - result.day + 1);
                result.day = 1;
                result.month = (result.month == 12) ? 1 : result.month + 1;
                if (result.month == 1) result.year++;
            }
        }
        return result;
    }

    int daysDifference(const Date& other) const {
        int days1 = day + month * 30 + year * 365;
        int days2 = other.day + other.month * 30 + other.year * 365;
        return days1 - days2;
    }

    string toString() const {
        stringstream ss;
        ss << setw(2) << setfill('0') << day << "/" 
           << setw(2) << setfill('0') << month << "/" 
           << year;
        return ss.str();
    }

    string toLongString() const {
        stringstream ss;
        ss << setw(2) << setfill('0') << day << "/" 
           << setw(2) << setfill('0') << month << "/" 
           << year << " " 
           << setw(2) << setfill('0') << hour << ":" 
           << setw(2) << setfill('0') << minute << ":" 
           << setw(2) << setfill('0') << second;
        return ss.str();
    }

    string toReadableString() const {
        string monthNames[12] = {"January", "February", "March", "April", "May", "June",
                                "July", "August", "September", "October", "November", "December"};
        stringstream ss;
        ss << monthNames[month - 1] << " " << day << ", " << year 
           << " at " << setw(2) << setfill('0') << hour << ":" 
           << setw(2) << setfill('0') << minute;
        return ss.str();
    }

    bool isPast() const { return *this < now(); }
    bool isFuture() const { return *this > now(); }

    friend ostream& operator<<(ostream& os, const Date& date) {
        os << date.toLongString();
        return os;
    }
};

#endif