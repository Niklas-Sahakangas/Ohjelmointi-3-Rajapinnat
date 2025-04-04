#ifndef DATEEXCEPTION_HH
#define DATEEXCEPTION_HH
#include <stdexcept>
#include <string>

using namespace std;

class DateException : public domain_error
{
public:
    DateException(const char* message);
    virtual ~DateException();


private:

};

#endif // DATEEXCEPTION_HH
