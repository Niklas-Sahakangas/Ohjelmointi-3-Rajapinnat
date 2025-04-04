#ifndef DATE_HH
#define DATE_HH
#include "dateexception.hh"

#include <string>

using namespace std;

class Date
{
public:
    Date(int year, int month, int day);

    int get_year();
    int get_month();
    int get_day();
    virtual string toString();

private:
    int year_;
    int month_;
    int day_;
};

#endif // DATE_HH
