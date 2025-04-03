#ifndef STUDENT_HH
#define STUDENT_HH
#include "person.hh"
#include "vector"

using namespace std;

class Student: public Person
{
public:
    Student(const std::string& name, int age, const std::string student_num);

    virtual ~Student();

    void complete_course(const std::string& course);

    void print(std::ostream& output);

private:

    string student_num_;
    vector<string> courses_;

};

#endif // STUDENT_HH
