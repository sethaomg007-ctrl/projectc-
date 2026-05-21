#include "StudentUtils.hpp"
#include <iostream>
#include <algorithm>
using namespace std;

void searchStudent(vector<Student>& students) {
  string searchName;
  cout << "Enter Student Name to search : ";
  cin.ignore();
  getline(cin, searchName);

  bool found = false;
  for (Student& student : students) {
    if (student.getName() == searchName) {
      cout << "Student Found ✅" << endl;
      cout << "ID     : " << student.getId()     << endl;
      cout << "Name   : " << student.getName()   << endl;
      cout << "Age    : " << student.getAge()     << endl;
      cout << "Gender : " << student.getGender() << endl;
      found = true;
      break;
    }
  }
  if (!found) cout << "Student Not Found ❌" << endl;
}

void sortStudents(vector<Student>& students) {
  cout << "Sort by:" << endl;
  cout << "1. Name (A-Z)"       << endl;
  cout << "2. Name (Z-A)"       << endl;
  cout << "3. Age (Low to High)"  << endl;
  cout << "4. Age (High to Low)"  << endl;
  cout << "Choose your option : ";

  int option;
  cin >> option;

  switch (option) {
  case 1:
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) {
           return a.getName() < b.getName(); });
    cout << "Sorted by Name A-Z ✅" << endl; break;
  case 2:
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) {
           return a.getName() > b.getName(); });
    cout << "Sorted by Name Z-A ✅" << endl; break;
  case 3:
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) {
           return a.getAge() < b.getAge(); });
    cout << "Sorted by Age Low→High ✅" << endl; break;
  case 4:
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) {
           return a.getAge() > b.getAge(); });
    cout << "Sorted by Age High→Low ✅" << endl; break;
  default:
    cout << "Invalid choice ❌" << endl;
  }
}
