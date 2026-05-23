/*
 * main.cpp
 * ──────────────────────────────────────────────
 * Entry point of the Student Management System.
 *
 * Program flow:
 *   1. Login loop    → must authenticate before anything
 *   2. Load Excel    → read existing student data from file
 *   3. Show menu     → admin/teacher (9 options) vs student (5 options)
 *   4. Handle option → calls right function from utility files
 *   5. After logout  → offer re-login or exit
 *
 * Admin/Teacher menu:    Student menu:
 *   1. Enter student       1. Show All Students
 *   2. Edit student        2. Search Student
 *   3. Delete student      3. Sort Students
 *   4. Show All Students   4. View Score / GPA
 *   5. Search Student      5. Logout
 *   6. Sort Students
 *   7. Add Subject Score
 *   8. View Score / GPA
 *   9. Logout
 */
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

#include "AuthManager.hpp"
#include "ExcelUtils.hpp"
#include "MenuUtils.hpp"
#include "StudentSort.hpp"

using namespace std;

int main() {
  system("clear");
  string filename = "studentdata.xlsx";

  // ── Step 1: Login loop ────────────────────────────────────
  while (loggedInUser == nullptr) {
    bool success = login();
    if (!success) {
      cout << "Try again? (y/n) : ";
      char choice; cin >> choice;
      if (tolower(choice) != 'y') return 0;
    }
  }

  // ── Step 2: Load student data from Excel ──────────────────
  vector<Student> studentLists = readStudentsFromExcel(filename);

  // ── Step 3: Build menus ───────────────────────────────────
  vector<string> adminMenu = {
      "Enter new student",   // 1 - Insert new record
      "Edit Student info",   // 2 - Update existing record
      "Delete Student",      // 3 - Remove a record
      "Show All Students",   // 4 - View with pagination + GPA
      "Search Student",      // 5 - Find by name
      "Sort Students",       // 6 - Sort by name or age
      "Add Subject Score",   // 7 - Add subject score to a student (NEW)
      "View Score / GPA",    // 8 - View subjects and GPA (NEW)
      "Logout"               // 9
  };

  vector<string> studentMenu = {
      "Show All Students",   // 1 - View with pagination + GPA
      "Search Student",      // 2 - Find by name
      "Sort Students",       // 3 - Sort by name or age
      "View Score / GPA",    // 4 - View own subjects and GPA (NEW)
      "Logout"               // 5
  };

  bool isAdmin = (loggedInUser->getRole() == "admin" ||
                  loggedInUser->getRole() == "teacher");
  int option;

  // ── Step 4: Main program loop ─────────────────────────────
  do {
    system("clear");
    cout << "Logged in as: " << loggedInUser->getUsername()
         << " [" << loggedInUser->getRole() << "]" << endl << endl;

    if (isAdmin) {
      // ── Admin / Teacher menu ──────────────────────────────
      printMenu(adminMenu);
      cout << "Choose your option : ";
      cin >> option;

      switch (option) {

      case 1: { // Insert new student
        string id, name, gender; int age;
        cout << "Enter Student ID: ";       cin >> id;
        cout << "Enter Student Name: ";     cin.ignore(); getline(cin, name);
        cout << "Enter Student Age : ";     cin >> age;
        cout << "Enter Student Gender : ";  cin >> gender;
        studentLists.push_back(Student(id, name, age, gender));
        writeVectorToExcel(filename, studentLists);
      } break;

      case 2: { // Edit student
        int row;
        cout << "Enter row to edit : "; cin >> row;
        if (row < 1 || row > (int)studentLists.size()) {
          cout << "Invalid row number ❌" << endl; break;
        }
        string id, name, gender; int age;
        cout << "Enter new Student ID: ";      cin >> id;
        cout << "Enter new Student Name: ";    cin.ignore(); getline(cin, name);
        cout << "Enter new Student Age : ";    cin >> age;
        cout << "Enter new Student Gender : "; cin >> gender;
        studentLists[row-1].setId(id);
        studentLists[row-1].setName(name);
        studentLists[row-1].setAge(age);
        studentLists[row-1].setGender(gender);
        writeVectorToExcel(filename, studentLists);
      } break;

      case 3: { // Delete student
        string studentName;
        cout << "Enter student name to delete : ";
        cin.ignore(); getline(cin, studentName);
        auto it = find_if(studentLists.begin(), studentLists.end(),
            [&](const Student& obj) { return obj.getName() == studentName; });
        if (it != studentLists.end()) {
          studentLists.erase(it);
          writeVectorToExcel(filename, studentLists);
          cout << "Student deleted successfully ✅" << endl;
        } else {
          cout << "Student not found ❌" << endl;
        }
      } break;

      case 4: { printStudentTable(studentLists); }               break; // Show all
      case 5: { searchStudent(studentLists); }                   break; // Search
      case 6: { // Sort and save
        sortStudents(studentLists);
        writeVectorToExcel(filename, studentLists);
      } break;
      case 7: { addSubjectScore(studentLists, filename); }       break; // Add score (NEW)
      case 8: { viewScoreGPA(studentLists); }                    break; // View GPA (NEW)
      case 9: { logout(); }                                      break; // Logout

      default: cout << "Invalid option ❌" << endl;
      }

    } else {
      // ── Student menu (read-only + view score) ─────────────
      printMenu(studentMenu);
      cout << "Choose your option : ";
      cin >> option;

      switch (option) {
      case 1: { printStudentTable(studentLists); } break; // Show all
      case 2: { searchStudent(studentLists); }     break; // Search
      case 3: { sortStudents(studentLists); }      break; // Sort
      case 4: { viewScoreGPA(studentLists); }      break; // View GPA (NEW)
      case 5: { logout(); }                        break; // Logout
      default: cout << "Invalid option ❌" << endl;
      }
    }

    // ── Step 5: After logout — offer re-login ─────────────
    if (loggedInUser == nullptr) {
      cout << "Login again? (Y/N): ";
      char c; cin >> c;
      if (tolower(c) == 'y') {
        while (loggedInUser == nullptr) {
          bool ok = login();
          if (!ok) {
            cout << "Try again? (Y/N): "; cin >> c;
            if (tolower(c) != 'y') return 0;
          }
        }
        isAdmin = (loggedInUser->getRole() == "admin" ||
                   loggedInUser->getRole() == "teacher");
        option = 0;
      } else {
        break;
      }
    }

    if (loggedInUser != nullptr) {
      cout << "\nPress Enter to continue...";
      cin.ignore(); cin.get();
    }

  } while (loggedInUser != nullptr);

  return 0;
}