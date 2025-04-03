#ifndef PROGRAMMER_HH
#define PROGRAMMER_HH
#include "role.hh"
#include "vector"

using namespace std;


class Programmer : public Role
{
public:
    Programmer(int from_year);
    virtual ~Programmer();
    void add_skill(const std::string& skill);
    void print(std::ostream& output) const;

private:
    vector<string>skills_;
};

#endif // PROGRAMMER_HH
