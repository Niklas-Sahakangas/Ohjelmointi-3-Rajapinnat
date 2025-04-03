#include "programmer.hh"
#include <iostream>
#include <algorithm>

Programmer::Programmer(int from_year): Role(from_year)
{

}

Programmer::~Programmer()
{

}

void Programmer::add_skill(const string &skill)
{
    skills_.push_back(skill);
}

void Programmer::print(ostream &output) const
{
    if (skills_.empty()){
        output << "No skills" << endl;
    }

    output << "Skills: ";
    std::vector<std::string> sortedSkills = skills_;
    std::sort(sortedSkills.begin(), sortedSkills.end());
    for (const string &skill : sortedSkills){
        if (skill == sortedSkills.at(0)){
            output << skill;
        }
        else{
            output << " " << skill;
        }
    }
    output << endl;
}
