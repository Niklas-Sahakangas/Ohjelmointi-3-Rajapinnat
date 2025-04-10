#ifndef RECTANGLE_HH
#define RECTANGLE_HH
#include "shape.hh"


class Rectangle : public Shape
{
public:
    Rectangle(char color, double width, double height);
    virtual ~Rectangle();

    double virtual area() override;

    double virtual circumference() override;

    virtual void print(int running_number) override;

private:

    double width_;
    double height_;
    double area_;
    double circumference_;
};


#endif // RECTANGLE_HH
