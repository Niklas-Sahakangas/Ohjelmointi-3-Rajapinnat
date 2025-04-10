#include "shape.hh"
#include <iostream>

Shape::Shape(char color)
{
    paint(color);
}

Shape::~Shape()
{

}

void Shape::paint(char color)
{
    if(COLOR_CODES.find(color) == COLOR_CODES.end())
    {
        std::cout << "Wrong color" << std::endl;
    }
    for(auto color_code : COLOR_CODES)
    {
        if(color_code.first == color)
        {
            color_ = color_code.second;
        }
    }
}

std::string Shape::get_color()
{
    return COLOR_NAMES.at(color_);
}


void Shape::print(int running_number)
{
    std::cout << "Shape " << running_number << ":"<< std::endl;
}


