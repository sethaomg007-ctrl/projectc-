#pragma once
/*
 * StudentSort.hpp
 * ──────────────────────────────────────────────
 * Declares search, sort, subject score, and GPA view functions.
 *
 * searchStudent() → find student by name, print all info
 * sortStudents()  → sort by name or age (4 modes)
 * addSubjectScore() → pick a student, add subject + score
 * viewScoreGPA()    → pick a student, show all subjects + GPA
 */
#include <string>
#include <vector>
#include "Student.hpp"
using namespace std;

// Search student by name — shows ID, Name, Age, Gender, GPA
void searchStudent(vector<Student>& students);

// Sort student list by name or age (4 modes)
void sortStudents(vector<Student>& students);

// Add a subject and score to a specific student
// Admin and Teacher only
void addSubjectScore(vector<Student>& students, const string& filename);

// View all subjects and GPA for a specific student
// Available to all roles
void viewScoreGPA(vector<Student>& students);