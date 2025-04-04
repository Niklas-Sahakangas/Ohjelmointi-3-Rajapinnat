#include "date.hh"
#include "sstream"

using namespace std;

Date::Date(int year, int month, int day): year_(year), month_(month), day_(day)
{
    if (day < 0 || day > 31 || month < 0 || month > 12) {
        std::stringstream ss;
        ss << "Illegal time " << day << "." << month << "." << year;
        throw DateException(ss.str().c_str());
    }
}

int Date::get_year()
{
    return year_;
}

int Date::get_month()
{
    return month_;
}

int Date::get_day()
{
    return day_;
}

string Date::toString()
{
    stringstream ss;
    ss.width(2); ss.fill('0'); ss << day_ << ".";
    ss.width(2); ss.fill('0'); ss << month_ << ".";
    ss.width(2); ss.fill('0'); ss << year_;
    return ss.str();
}
