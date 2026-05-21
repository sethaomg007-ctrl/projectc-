#include "ExcelUtils.hpp"
#include <iostream>
#include <xlnt/xlnt.hpp>
using namespace std;

void writeVectorToExcel(string filename, vector<Student> students) {
  xlnt::workbook wb;
  auto ws = wb.active_sheet();
  ws.title("Sheet1");

  // Header row
  ws.cell("A1").value("ID");
  ws.cell("B1").value("Name");
  ws.cell("C1").value("Age");
  ws.cell("D1").value("Gender");

  // Data rows
  int row = 2;
  for (auto student : students) {
    ws.cell("A" + to_string(row)).value(student.getId());
    ws.cell("B" + to_string(row)).value(student.getName());
    ws.cell("C" + to_string(row)).value(student.getAge());
    ws.cell("D" + to_string(row)).value(student.getGender());
    row++;
  }

  wb.save(filename);
  cout << "Successfully saved to Excel file ✅" << endl;
}

vector<Student> readStudentsFromExcel(const string& filename) {
  vector<Student> students;
  xlnt::workbook wb;

  try {
    wb.load(filename);
  } catch (...) {
    cout << "Excel file not found, starting fresh." << endl;
    return students;
  }

  xlnt::worksheet ws = wb.active_sheet();
  for (auto row : ws.rows(false)) {
    // Skip header
    if (row[0].to_string() == "ID") continue;

    // Skip empty rows
    if (row[0].to_string().empty() ||
        row[1].to_string().empty() ||
        row[2].to_string().empty() ||
        row[3].to_string().empty()) continue;

    // Protect against bad data
    try {
      string id     = row[0].to_string();
      string name   = row[1].to_string();
      int    age    = stoi(row[2].to_string());
      string gender = row[3].to_string();
      students.push_back(Student(id, name, age, gender));
    } catch (...) {
      cout << "Skipping bad data row ⚠️" << endl;
      continue;
    }
  }
  return students;
}
