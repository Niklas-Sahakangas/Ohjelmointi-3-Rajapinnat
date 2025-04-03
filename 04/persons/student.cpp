#include "student.hh"

Student::Student(const string &name, int age, const string student_num): Person(name, age), student_num_(student_num)
{
    std::cout << "Student created: " << Person::get_name() << std::endl;
}

Student::~Student()
{
    std::cout << "Student destructed: " << Person::get_name() << std::endl;
}

void Student::complete_course(const std::string &course)
{
    courses_.push_back(course);
}

void Student::print(std::ostream &output)
{
    Person::print(output);
    output <<"+++ " << student_num_ << ": ";

    if (courses_.empty()){
        output << "No courses completed" << endl;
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
