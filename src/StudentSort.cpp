/*
 * StudentSort.cpp
 * ──────────────────────────────────────────────
 * Implements search, sort, subject score entry, and GPA view.
 *
 * addSubjectScore():
 *   - User types student NAME (not number)
 *   - Only 1 subject allowed per student
 *   - If student already has a subject → reject with message
 *
 * viewScoreGPA():
 *   - User types student NAME to view their score
 */
#include "StudentSort.hpp"
#include "ExcelUtils.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <tabulate/table.hpp>
using namespace std;
using namespace tabulate;

// ── Search ────────────────────────────────────────────────────
void searchStudent(vector<Student>& students) {
  string searchName;
  cout << "Enter Student Name to search : ";
  cin.ignore();
  getline(cin, searchName);

  bool found = false;
  for (Student& student : students) {
    if (student.getName() == searchName) {
      ostringstream gpa;
      gpa << fixed << setprecision(1) << student.getGPA();

      cout << "Student Found ✅"                   << endl;
      cout << "ID     : " << student.getId()       << endl;
      cout << "Name   : " << student.getName()     << endl;
      cout << "Age    : " << student.getAge()      << endl;
      cout << "Gender : " << student.getGender()   << endl;
      cout << "GPA    : " << gpa.str()             << endl;
      found = true;
      break;
    }
  }
  if (!found) cout << "Student Not Found ❌" << endl;
}

// ── Sort ──────────────────────────────────────────────────────
void sortStudents(vector<Student>& students) {
  cout << "Sort by:"              << endl;
  cout << "1. Name (A-Z)"        << endl;
  cout << "2. Name (Z-A)"        << endl;
  cout << "3. Age (Low to High)" << endl;
  cout << "4. Age (High to Low)" << endl;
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

// ── Add Subject Score ─────────────────────────────────────────
void addSubjectScore(vector<Student>& students, const string& filename) {
  if (students.empty()) {
    cout << "No students available ❌" << endl;
    return;
  }

  // Ask for student NAME instead of number
  string searchName;
  cout << "Enter Student Name : ";
  cin.ignore();
  getline(cin, searchName);

  // Find the student by name
  Student* target = nullptr;
  for (Student& student : students) {
    if (student.getName() == searchName) {
      target = &student;
      break;
    }
  }

  // Student not found
  if (target == nullptr) {
    cout << "Student not found ❌" << endl;
    return;
  }

  // Check if student already has a subject — only 1 allowed
  if (!target->getSubjects().empty()) {
    auto existing = target->getSubjects();
    cout << "❌ This student already has a subject!" << endl;
    cout << "   Subject : " << existing.begin()->first  << endl;
    cout << "   Score   : " << existing.begin()->second << endl;
    cout << "Only 1 subject per student is allowed." << endl;
    return;
  }

  // Get subject name and score
  string subject;
  float  score;
  cout << "Enter Subject Name : ";
  getline(cin, subject);
  cout << "Enter Score (0-100) : ";
  cin >> score;

  // Validate score range
  if (score < 0 || score > 100) {
    cout << "Score must be between 0 and 100 ❌" << endl;
    return;
  }

  // Add subject and save
  target->addSubject(subject, score);
  writeVectorToExcel(filename, students);
  cout << "Subject score added successfully ✅" << endl;
}

// ── View Score and GPA ────────────────────────────────────────
void viewScoreGPA(vector<Student>& students) {
  if (students.empty()) {
    cout << "No students available ❌" << endl;
    return;
  }

  // Ask for student NAME instead of number
  string searchName;
  cout << "Enter Student Name : ";
  cin.ignore();
  getline(cin, searchName);

  // Find the student by name
  Student* target = nullptr;
  for (Student& student : students) {
    if (student.getName() == searchName) {
      target = &student;
      break;
    }
  }

  if (target == nullptr) {
    cout << "Student not found ❌" << endl;
    return;
  }

  cout << "\n========== Score Report ==========" << endl;
  cout << "Name : " << target->getName() << endl;
  cout << "ID   : " << target->getId()   << endl;
  cout << "==================================" << endl;

  auto subjectMap = target->getSubjects();

  if (subjectMap.empty()) {
    cout << "No subjects recorded yet ❌" << endl;
    return;
  }

  // Build score table
  Table table;
  table.add_row({"Subject", "Score", "Grade"});
  table[0].format().font_style({FontStyle::bold});

  for (auto& pair : subjectMap) {
    string grade;
    float  sc = pair.second;
    if      (sc >= 90) grade = "A";
    else if (sc >= 80) grade = "B";
    else if (sc >= 70) grade = "C";
    else if (sc >= 60) grade = "D";
    else               grade = "F";

    ostringstream scoreStr;
    scoreStr << fixed << setprecision(1) << sc;
    table.add_row({pair.first, scoreStr.str(), grade});
  }
  cout << table << endl;

  // Show GPA
  ostringstream gpa;
  gpa << fixed << setprecision(1) << target->getGPA();

  string gpaLetter;
  float g = target->getGPA();
  if      (g >= 4.0) gpaLetter = "A";
  else if (g >= 3.0) gpaLetter = "B";
  else if (g >= 2.0) gpaLetter = "C";
  else if (g >= 1.0) gpaLetter = "D";
  else               gpaLetter = "F";

  cout << "══════════════════════════════════" << endl;
  cout << "GPA : " << gpa.str() << " / 4.0"
       << "  →  Grade " << gpaLetter << endl;
  cout << "══════════════════════════════════" << endl;
}