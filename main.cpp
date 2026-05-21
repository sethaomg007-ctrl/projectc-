#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "AuthManager.hpp"
#include "ExcelUtils.hpp"
#include "MenuUtils.hpp"
#include "StudentUtils.hpp"

using namespace std;

int main() {
  system("clear");
  string filename = "studentdata.xlsx";

  // ── Login loop ────────────────────────────────────────────
  while (loggedInUser == nullptr) {
    bool success = login();
    if (!success) {
      cout << "Try again? (y/n) : ";
      char choice;
      cin >> choice;
      if (tolower(choice) != 'y')
        return 0;
    }
  }

  // ── Load data from Excel ──────────────────────────────────
  vector<Student> studentLists = readStudentsFromExcel(filename);

  // ── Menus ─────────────────────────────────────────────────
  vector<string> adminMenu = {
      "Enter new student", // 1
      "Edit Student info", // 2
      "Delete Student",    // 3
      "Show All Students", // 4
      "Search Student",    // 5
      "Sort Students",     // 6
      "Logout"             // 7
  };

  vector<string> studentMenu = {
      "Show All Students", // 1
      "Search Student",    // 2
      "Sort Students",     // 3
      "Logout"             // 4
  };

  bool isAdmin = (loggedInUser->getRole() == "admin" ||
                  loggedInUser->getRole() == "teacher");
  int option;

  do {
    system("clear");
    cout << "Logged in as: " << loggedInUser->getUsername() << " ["
         << loggedInUser->getRole() << "]" << endl
         << endl;

    if (isAdmin) {
      // ── Admin / Teacher menu ────────────────────────────
      printMenu(adminMenu);
      cout << "Choose your option : ";
      cin >> option;

      switch (option) {

      case 1: { // Insert
        string id, name, gender;
        int age;
        cout << "Enter Student ID: ";
        cin >> id;
        cout << "Enter Student Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Student Age : ";
        cin >> age;
        cout << "Enter Student Gender : ";
        cin >> gender;
        studentLists.push_back(Student(id, name, age, gender));
        writeVectorToExcel(filename, studentLists);
      } break;

      case 2: { // Edit
        int row;
        cout << "Enter row to edit : ";
        cin >> row;
        if (row < 1 || row > (int)studentLists.size()) {
          cout << "Invalid row number ❌" << endl;
          break;
        }
        string id, name, gender;
        int age;
        cout << "Enter new Student ID: ";
        cin >> id;
        cout << "Enter new Student Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter new Student Age : ";
        cin >> age;
        cout << "Enter new Student Gender : ";
        cin >> gender;
        studentLists[row - 1].setId(id);
        studentLists[row - 1].setName(name);
        studentLists[row - 1].setAge(age);
        studentLists[row - 1].setGender(gender);
        writeVectorToExcel(filename, studentLists);
      } break;

      case 3: { // Delete
        string studentName;
        cout << "Enter student name to delete : ";
        cin.ignore();
        getline(cin, studentName);
        auto it = find_if(
            studentLists.begin(), studentLists.end(),
            [&](const Student &obj) { return obj.getName() == studentName; });
        if (it != studentLists.end()) {
          studentLists.erase(it);
          writeVectorToExcel(filename, studentLists);
          cout << "Student deleted successfully ✅" << endl;
        } else {
          cout << "Student not found ❌" << endl;
        }
      } break;

      case 4: {
        printStudentTable(studentLists);
      } break; // Show all
      case 5: {
        searchStudent(studentLists);
      } break;  // Search
      case 6: { // Sort
        sortStudents(studentLists);
        writeVectorToExcel(filename, studentLists);
      } break;
      case 7: {
        logout();
      } break; // Logout

      default:
        cout << "Invalid option ❌" << endl;
      }

    } else {
      // ── Student menu ────────────────────────────────────
      printMenu(studentMenu);
      cout << "Choose your option : ";
      cin >> option;

      switch (option) {
      case 1: {
        printStudentTable(studentLists);
      } break; // Show all
      case 2: {
        searchStudent(studentLists);
      } break; // Search
      case 3: {
        sortStudents(studentLists);
      } break; // Sort
      case 4: {
        logout();
      } break; // Logout
      default:
        cout << "Invalid option ❌" << endl;
      }
    }

    // ── After logout: offer re-login ──────────────────────
    if (loggedInUser == nullptr) {
      cout << "Login again? (Y/N): ";
      char c;
      cin >> c;
      if (tolower(c) == 'y') {
        while (loggedInUser == nullptr) {
          bool ok = login();
          if (!ok) {
            cout << "Try again? (Y/N): ";
            cin >> c;
            if (tolower(c) != 'y')
              return 0;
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
      cin.ignore();
      cin.get();
    }

  } while (loggedInUser != nullptr);

  return 0;
}