#pragma once
/*
 * Student.hpp
 * ──────────────────────────────────────────────
 * Declares the Student class using OOP encapsulation.
 * - Private fields: id, name, age, gender, subjects
 * - subjects is a map of subject name → score (e.g. "Math" → 90)
 * - getGPA() auto-calculates GPA from all subject scores
 * - Used throughout the program to represent one student record
 */
#include <string>
#include <map>
using namespace std;

class Student {
private:
  string id;                  // Student ID (e.g. "S001")
  string name;                // Full name
  int    age;                 // Age in years
  string gender;              // Gender (e.g. "M" or "F")
  map<string, float> subjects; // Subject name → score (e.g. "Math" → 90.0)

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
  // Average score → 4.0 scale:
  //   90-100 = A (4.0) | 80-89 = B (3.0)
  //   70-79  = C (2.0) | 60-69 = D (1.0) | below 60 = F (0.0)
  float getGPA() const;

  // Encode subjects to a single string for Excel storage
  // Format: "Math:90,English:85,Science:78"
  string subjectsToString() const;

  // Decode subjects from Excel string back to map
  // Parses "Math:90,English:85" → map entries
  void subjectsFromString(const string& data);
};