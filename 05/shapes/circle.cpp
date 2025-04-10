#include "circle.hh"
#include <cmath>
#include <iostream>

Circle::Circle(char color, double radius) : Shape(color), radius_(radius)
{

}

Circle::~Circle()
{

}

double Circle::area()
{
    return  PI * radius_ * radius_;
}

double Circle::circumference()
{
    return 2 * PI *radius_;
}

void Circle::print(int running_number)
{
    Shape::print(running_number);

    std::cout << COLOR_NAMES.at(Shape::get_color()) <<" circle with radius "<< radius_ << std::endl;
    std::cout << "Area: " << area() << std::endl;
    std::cout << "Circumference: " << circumference() << std::endl;

}
