#include "student.hh"

Student::Student(const string &name, int age, const string student_num): Person(name, age), student_num_(student_num)
{

}

Student::~Student()
{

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
