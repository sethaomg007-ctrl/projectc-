/*
 * MenuUtils.cpp
 * ──────────────────────────────────────────────
 * Table columns match Excel layout:
 *   # | ID | Name | Age | Gender | Subject | Score | Grade | GPA
 */
#include "MenuUtils.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <tabulate/table.hpp>
using namespace std;
using namespace tabulate;

// ── Print Menu ────────────────────────────────────────────────
void printMenu(vector<string> MenuList) {
  Table table;
  table.add_row({"NO", "Menu"});
  for (int i = 0; i < (int)MenuList.size(); i++) {
    table.add_row({to_string(i + 1), MenuList[i]});
  }
  table[0].format().font_style({FontStyle::bold});
  cout << table << endl;
}

// ── Print Student Table with Pagination ───────────────────────
void printStudentTable(vector<Student> studentsList) {
  int pageSize    = 3;
  int TotalPages  = ((int)studentsList.size() + pageSize - 1) / pageSize;
  int currentPage = 1;

  if (studentsList.empty()) {
    cout << "No student data available!! ❌" << endl;
    return;
  }

  while (true) {
    system("clear");

    int start = (currentPage - 1) * pageSize;
    int end   = min(start + pageSize, (int)studentsList.size());

    Table table;
    // Columns match Excel: # | ID | Name | Age | Gender | Subject | Score | Grade | GPA
    table.add_row({"#", "ID", "Name", "Age", "Gender", "Subject", "Score", "Grade", "GPA"});
    table[0].format().font_style({FontStyle::bold});

    for (int i = start; i < end; i++) {
      Student& s = studentsList[i];

      // Get subject info (only 1 subject per student)
      string subjectName = "-";
      string scoreStr    = "-";
      string grade       = "-";

      auto subjects = s.getSubjects();
      if (!subjects.empty()) {
        auto& pair  = *subjects.begin();
        float score = pair.second;
        subjectName = pair.first;

        ostringstream ss;
        ss << fixed << setprecision(1) << score;
        scoreStr = ss.str();

        if      (score >= 90) grade = "A";
        else if (score >= 80) grade = "B";
        else if (score >= 70) grade = "C";
        else if (score >= 60) grade = "D";
        else                  grade = "F";
      }

      // Format GPA
      ostringstream gpa;
      if (subjects.empty()) {
        gpa << "-";
      } else {
        gpa << fixed << setprecision(1) << s.getGPA();
      }

      table.add_row({
          to_string(i + 1),
          s.getId(),
          s.getName(),
          to_string(s.getAge()),
          s.getGender(),
          subjectName,
          scoreStr,
          grade,
          gpa.str()
      });
    }
    cout << table << endl;

    cout << "Page " << currentPage << " of " << TotalPages << endl;
    cout << "[N]: Next Page | [P]: Previous Page | [Q]: Quit" << endl;
    cout << "Choose your option : ";

    char nav;
    cin >> nav;
    nav = tolower(nav);

    if      (nav == 'n' && currentPage < TotalPages) currentPage++;
    else if (nav == 'p' && currentPage > 1)          currentPage--;
    else if (nav == 'q')                             break;
  }
}