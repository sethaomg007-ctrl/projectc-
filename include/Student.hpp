#pragma once

#include <string>
#include <map>
using namespace std;

class Student {
private:
  string id;                  // Student ID 
  string name;                // Full name
  int    age;                 // Age 
  string gender;              // Gender 
  map<string, float> subjects; // Subject name and score 

public:
  // Constructor — creates a student with all 4 basic fields
  Student(string id, string name, int age, string gender);

  // Getters — read private fields
  string getId()     const;
  string getName()   const;
  int    getAge()    const;
  string getGender() const;

  // Setters — update private fields (used in Edit)
  void setId(string id);
  void setName(string name);
  void setAge(int age);
  void setGender(string gender);

  // Subject methods
  void  addSubject(string subject, float score); // Add or update a subject score
  map<string, float> getSubjects() const;        // Get all subjects and scores

  // GPA calculation

  float getGPA() const;

  string subjectsToString() const;

  void subjectsFromString(const string& data);
};