#include "rectangle.hh"
#include "iostream"

Rectangle::Rectangle(char color, double width, double height): Shape(color), width_(width), height_(height)
{

}

Rectangle::~Rectangle()
{

}

double Rectangle::area()
{
    return width_ * height_;
}

double Rectangle::circumference()
{
    return width_ * 2 + height_ * 2;
}

void Rectangle::print(int running_number)
{
    Shape::print(running_number);

    std::cout << COLOR_NAMES.at(Shape::get_color()) <<" rectangle with width "<< width_ << " and height "  << height_ << std::endl;
    std::cout << "Area: " << area() << std::endl;
    std::cout << "Circumference: " << circumference() << std::endl;

}

