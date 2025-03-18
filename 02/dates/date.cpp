#include "date.hh"

TODO: Implement other functions here

Date::Date(int year, int month, int day)
{

}

Date::~Date()
{

}

int Date::getYear() const
{

}

int Date::getMonth() const
{

}

int Date::getDay() const
{

}

std::string Date::toString() const
{

}

std::string Date::toIsoFormat() const
{

}

bool Date::isLeapYear() const
{
    return (year_ % 4 == 0) and ((year_ % 100 != 0) or (year_ % 400 == 0));
}

bool Date::isLegal() const
{

}

