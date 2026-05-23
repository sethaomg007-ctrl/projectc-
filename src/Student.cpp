/*
 * Student.cpp
 * ──────────────────────────────────────────────
 * Implements the Student class methods.
 * - Constructor sets all 4 basic fields using this->
 * - Getters return each private field (read-only, const)
 * - Setters update each private field (used in Edit)
 * - addSubject() adds or updates a subject score in the map
 * - getGPA() calculates average score and converts to 4.0 scale
 * - subjectsToString() encodes map to "Math:90,English:85" for Excel
 * - subjectsFromString() decodes "Math:90,English:85" back to map
 */
#include "Student.hpp"
#include <sstream>
#include <numeric>
using namespace std;

// Constructor
Student::Student(string id, string name, int age, string gender) {
  this->id     = id;
  this->name   = name;
  this->age    = age;
  this->gender = gender;
}

// ── Getters ───────────────────────────────────────────────────
string Student::getId()     const { return id; }
string Student::getName()   const { return name; }
int    Student::getAge()    const { return age; }
string Student::getGender() const { return gender; }
map<string, float> Student::getSubjects() const { return subjects; }

// ── Setters ───────────────────────────────────────────────────
void Student::setId(string id)         { this->id     = id; }
void Student::setName(string name)     { this->name   = name; }
void Student::setAge(int age)          { this->age    = age; }
void Student::setGender(string gender) { this->gender = gender; }

// ── Add or update a subject score ─────────────────────────────
void Student::addSubject(string subject, float score) {
  subjects[subject] = score; // map auto-replaces if subject already exists
}

// ── Calculate GPA from all subject scores ─────────────────────
float Student::getGPA() const {
  if (subjects.empty()) return 0.0f; // No subjects = 0.0 GPA

  // Calculate average score
  float total = 0.0f;
  for (auto& pair : subjects) {
    total += pair.second; // Add each score
  }
  float average = total / subjects.size();

  // Convert average to 4.0 GPA scale
  if      (average >= 90) return 4.0f;
  else if (average >= 80) return 3.0f;
  else if (average >= 70) return 2.0f;
  else if (average >= 60) return 1.0f;
  else                    return 0.0f;
}

// ── Encode subjects map to string for Excel ───────────────────
// Output: "Math:90.0,English:85.5,Science:78.0"
string Student::subjectsToString() const {
  if (subjects.empty()) return "";

  string result = "";
  bool first = true;
  for (auto& pair : subjects) {
    if (!first) result += ",";
    result += pair.first + ":" + to_string(pair.second);
    first = false;
  }
  return result;
}

// ── Decode subjects string from Excel back to map ─────────────
// Input: "Math:90.0,English:85.5,Science:78.0"
void Student::subjectsFromString(const string& data) {
  if (data.empty()) return;

  subjects.clear(); // Clear existing subjects first
  stringstream ss(data);
  string token;

  // Split by comma → each token is "Subject:Score"
  while (getline(ss, token, ',')) {
    size_t colon = token.find(':');
    if (colon == string::npos) continue; // Skip malformed tokens

    string subject = token.substr(0, colon);           // Before ':'
    float  score   = stof(token.substr(colon + 1));    // After ':'
    subjects[subject] = score;
  }
}