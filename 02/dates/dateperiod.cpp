#include "dateperiod.hh"

DatePeriod::DatePeriod(Date start, Date end): start_(start), end_(end)
{

}

DatePeriod::~DatePeriod()
{

}

string DatePeriod::getStart()
{
    return start_.toIsoFormat();
}

string DatePeriod::getEnd()
{
    return end_.toIsoFormat();
}

string DatePeriod::getDiff()
{
    auto calculateDays = [](const Date& date) -> int {
        int days = date.getYear() * 365 + date.getDay();

        for (int i = 0; i < date.getMonth() - 1; ++i) {
            days += MONTH_SIZES[i];
        }

        for (int year = 1; year < date.getYear(); ++year) {
            if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
                days += 1;
            }
        }

        if (date.isLeapYear() && date.getMonth() > 2) {
            days += 1;
        }

        return days;
    };

    int start_days = calculateDays(start_);
    int end_days = calculateDays(end_);

    return to_string(end_days- start_days);
}

