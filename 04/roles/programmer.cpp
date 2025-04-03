#include "programmer.hh"
#include <iostream>
#include <algorithm>

Programmer::Programmer(int from_year): Role(from_year)
{

}

Programmer::~Programmer()
{

}

void Programmer::add_skill(const std::string& skill) {
    if (find(skills_.begin(), skills_.end(), skill) == skills_.end()) {

        skills_.push_back(skill);
        sort(skills_.begin(), skills_.end()); // Aakkosjärjestykseen
    }
}

void Programmer::print(ostream &output) const
{
    if (skills_.empty()) {
        output << "No skills" << std::endl;
    } else {
        output << "Skills: ";
        for (size_t i = 0; i < skills_.size(); ++i) {
            output << skills_[i];
            if (i != skills_.size() - 1) {
                output << " ";
            }
        }
        output << std::endl;
    }
}
