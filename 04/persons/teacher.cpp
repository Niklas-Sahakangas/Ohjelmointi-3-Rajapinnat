#include "teacher.hh"
#include <algorithm>

Teacher::Teacher(const std::string& name, int age,
                 const std::string office_num) : Person(name, age), office_num_(office_num)
{
    std::cout << "Teacher created: " << Person::get_name() << std::endl;
}

Teacher::~Teacher()
{
    std::cout << "Teacher destructed: " << Person::get_name() << std::endl;
}

void Teacher::change_room(const string &new_room)
{
    office_num_ = new_room;
}

void Teacher::add_new_course(const string &course)
{
    courses_.push_back(course);
}

void Teacher::remove_course(const string &course)
{
    if(find(courses_.begin(),courses_.end(), course) != courses_.end()){
        courses_.erase(remove(courses_.begin(), courses_.end(), course), courses_.end());
    }
}

void Teacher::print(ostream &output)
{
    Person::print(output);
    output <<"*** " << office_num_ << ": ";

    sort(courses_.begin(), courses_.end());
    if (courses_.empty()){
        output << "No responsibilities" << endl;
    }
    else{
        for (const auto &course : courses_){
            if (course == courses_.at(0)){
                output << course;
            }
            else{
                output << ", " << course;
            }
        }
        output << endl;
    }
}
