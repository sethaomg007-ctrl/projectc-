#pragma once
#include <string>
using namespace std;

class Student {
private:
  string id;
  string name;
  int age;
  string gender;

public:
  Student(string id, string name, int age, string gender);

  string getId()     const;
  string getName()   const;
  int    getAge()    const;
  string getGender() const;

  void setId(string id);
  void setName(string name);
  void setAge(int age);
  void setGender(string gender);
};
