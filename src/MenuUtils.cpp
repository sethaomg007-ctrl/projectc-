#include "MenuUtils.hpp"
#include <iostream>
#include <algorithm>
#include <tabulate/table.hpp>
using namespace std;
using namespace tabulate;

void printMenu(vector<string> MenuList) {
  Table table;
  table.add_row({"NO", "Menu"});
  for (int i = 0; i < (int)MenuList.size(); i++) {
    table.add_row({to_string(i + 1), MenuList[i]});
  }
  table[0].format().font_style({FontStyle::bold});
  cout << table << endl;
}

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
    table.add_row({"#", "ID", "Name", "Age", "Gender"});
    table[0].format().font_style({FontStyle::bold});

    for (int i = start; i < end; i++) {
      table.add_row({
          to_string(i + 1),
          studentsList[i].getId(),
          studentsList[i].getName(),
          to_string(studentsList[i].getAge()),
          studentsList[i].getGender()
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
