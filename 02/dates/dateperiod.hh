#ifndef DATEPERIOD_HH
#define DATEPERIOD_HH

#include "date.hh"
#include <string>

using namespace std;

class DatePeriod
{
public:
    DatePeriod(Date start, Date end);
    virtual ~DatePeriod();
    string getStart();
    string getEnd();
    string getDiff();
private:
    Date start_;
    Date end_;

};

#endif // DATEPERIOD_HH
