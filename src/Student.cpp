#include "Student.hpp"

Student::Student(string id, string name, int age, string gender) {
  this->id     = id;
  this->name   = name;
  this->age    = age;
  this->gender = gender;
}

string Student::getId()     const { return id; }
string Student::getName()   const { return name; }
int    Student::getAge()    const { return age; }
string Student::getGender() const { return gender; }

void Student::setId(string id)         { this->id     = id; }
void Student::setName(string name)     { this->name   = name; }
void Student::setAge(int age)          { this->age    = age; }
void Student::setGender(string gender) { this->gender = gender; }
