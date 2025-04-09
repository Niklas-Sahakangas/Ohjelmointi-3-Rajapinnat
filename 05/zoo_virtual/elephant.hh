#ifndef ELEPHANT_HH
#define ELEPHANT_HH
#include "mammal.hh"

class Elephant: public Mammal
{
public:
    Elephant();

    virtual void vocalize(std::ostream& output) const;

private:

};

#endif // ELEPHANT_HH
