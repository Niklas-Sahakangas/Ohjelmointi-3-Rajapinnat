#ifndef OWL_HH
#define OWL_HH
#include"bird.hh"

class Owl: public Bird
{
public:
    Owl();
    virtual ~Owl();
    virtual void vocalize();
private:
    // attributes
};

#endif // OWL_HH
