#include "datetime.hh"
#include <iostream>
#include <sstream>
#include <iomanip>


DateTime::DateTime(int year, int month, int day, int hour, int minute, int second):
    Date(year, month, day), hour_(hour), minute_(minute), second_(second)
{
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59 || second < 0 || second > 59) {
        std::stringstream ss;
        ss << "Illegal time ";
        ss << std::setw(2) << std::setfill('0') << hour << ":"
           << std::setw(2) << std::setfill('0') << minute << ":"
           << std::setw(2) << std::setfill('0') << second;
        throw DateException(ss.str().c_str());
    }
}


int DateTime::getHour()
{
    return hour_;
}

int DateTime::getMinute()
{
    return minute_;
}

int DateTime::getSecond()
{
    return second_;
}

string DateTime::toString()
{
    std::stringstream ss;
    ss << Date::toString() << " ";
    ss.width(2); ss.fill('0'); ss << hour_ << ":";
    ss.width(2); ss.fill('0'); ss << minute_ << ":";
    ss.width(2); ss.fill('0'); ss << second_;
    return ss.str();
}
