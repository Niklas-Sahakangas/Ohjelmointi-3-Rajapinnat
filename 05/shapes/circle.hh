#ifndef CIRCLE_HH
#define CIRCLE_HH
#include "shape.hh"

const double PI = 3.14159;


class Circle : public Shape
{
public:
    Circle(char color, double radius);
    virtual ~Circle();

    double virtual area() override;

    double virtual circumference() override;

    virtual void print(int running_number);

private:

    double radius_;
    double area_;
    double circumference_;
};

#endif // CIRCLE_HH
