#include "date.hh"
#include "string"
#include "tuple"


using namespace std;

Date::Date(int year, int month, int day): year_(year), month_(month), day_(day)
{

}

Date::~Date()
{

}

int Date::getYear() const {return year_;}
int Date::getMonth() const {return month_;}
int Date::getDay() const {return  day_;}

std::string Date::toString() const
{
    string day;
    string month;
    string year = to_string(year_);

    if (day_< 10){
        day = "0" + to_string(day_);
    }
    else{
        day = to_string(day_);
    }
    if(month_<10){
        month = "0" + to_string(month_);
    }
    else{
        month = to_string(month_);
    }    return day + "-" + month + "-" + year;
}

std::string Date::toIsoFormat() const
{
    string day;
    string month;
    string year = to_string(year_);

    if (day_< 10){
        day = "0" + to_string(day_);
    }
    else{
        day = to_string(day_);
    }
    if(month_<10){
        month = "0" + to_string(month_);
    }
    else{
        month = to_string(month_);
    }
    return year + "-" + month + "-" + day;
}

bool Date::isLeapYear() const
{
    return (year_ % 4 == 0) and ((year_ % 100 != 0) or (year_ % 400 == 0));
}
bool Date::operator<(const Date& other) const {
    return tie(year_, month_, day_) < tie(other.year_, other.month_, other.day_);
}

bool Date::operator==(const Date& other) const {
    return tie(year_, month_, day_) == tie(other.year_, other.month_, other.day_);
}

bool Date::isLegal() const
{
    if (day_ < 1 or day_ > 31){
        return false;
    }
    if (month_ == 2) {
        if (isLeapYear()) {
            if (day_ > 29) return false;
        } else {
            if (day_ > 28) return false;
        }
    }
    if (month_ < 1 or month_ > 12){
        return false;
    }
    if (year_ < 1000 or year_ > 9999){
        return false;
    }

    return true;
}

