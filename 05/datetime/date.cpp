#include "date.hh"
#include "sstream"
#include <iomanip>

using namespace std;

Date::Date(int year, int month, int day): year_(year), month_(month), day_(day)
{
    // Validate day
    if (day < 1 || day > Date::daysInMonth(year, month) or month < 1 || month > 12 or year< 1000) {
        std::stringstream ss;
        ss << "Illegal date ";
        ss << std::setw(2) << std::setfill('0') << day << "."
           << std::setw(2) << std::setfill('0') << month << "."
           << std::setw(2) << std::setfill('0') << year;
        throw DateException(ss.str().c_str());
    }
}

int Date::getYear()
{
    return year_;
}

int Date::getMonth()
{
    return month_;
}

int Date::getDay()
{
    return day_;
}
bool Date::isLeapYear(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int Date::daysInMonth(int year, int month) {
    static const int days[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}
string Date::toString()
{
    stringstream ss;
    ss.width(2); ss.fill('0'); ss << day_ << ".";
    ss.width(2); ss.fill('0'); ss << month_ << ".";
    ss.width(2); ss.fill('0'); ss << year_;

    return ss.str();
}
