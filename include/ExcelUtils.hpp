#pragma once
#include <string>
#include <vector>
#include "Student.hpp"
using namespace std;

// Save all students to Excel file
void writeVectorToExcel(string filename, vector<Student> students);

// Load all students from Excel file
vector<Student> readStudentsFromExcel(const string& filename);
