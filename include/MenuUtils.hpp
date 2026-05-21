#pragma once
#include <string>
#include <vector>
#include "Student.hpp"
using namespace std;

// Print numbered menu table
void printMenu(vector<string> MenuList);

// Print student table with pagination
void printStudentTable(vector<Student> studentsList);
