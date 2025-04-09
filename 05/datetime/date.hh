#ifndef DATE_HH
#define DATE_HH
#include "dateexception.hh"

#include <string>

using namespace std;

class Date
{
public:
    Date(int year, int month, int day);

    int getYear();
    int getMonth();
    int getDay();
    bool isLeapYear(int year);
    int daysInMonth(int year, int month);
    virtual string toString();

private:
    int year_;
    int month_;
    int day_;
};

#endif // DATE_HH
