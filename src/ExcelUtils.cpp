/*
 * ExcelUtils.cpp
 * ──────────────────────────────────────────────
 * Excel layout — one row per subject:
 *
 *   A=ID | B=Name | C=Age | D=Gender | E=Subject | F=Score | G=Grade
 *   S001 | John   | 20   | M        | English   | 100     | A
 *   S001 | John   | 20   | M        | Math      | 85      | B
 */
#include "ExcelUtils.hpp"
#include <iostream>
#include <map>
#include <xlnt/xlnt.hpp>
using namespace std;

// ── Helper: score → letter grade ─────────────────────────────
string getGrade(float score) {
  if      (score >= 90) return "A";
  else if (score >= 80) return "B";
  else if (score >= 70) return "C";
  else if (score >= 60) return "D";
  else                  return "F";
}

// ── Write ─────────────────────────────────────────────────────
void writeVectorToExcel(string filename, vector<Student> students) {
  xlnt::workbook wb;
  auto ws = wb.active_sheet();
  ws.title("Sheet1");

  ws.cell("A1").value("ID");
  ws.cell("B1").value("Name");
  ws.cell("C1").value("Age");
  ws.cell("D1").value("Gender");
  ws.cell("E1").value("Subject");
  ws.cell("F1").value("Score");
  ws.cell("G1").value("Grade");

  int row = 2;
  for (auto& student : students) {
    auto subjects = student.getSubjects();

    if (subjects.empty()) {
      ws.cell("A" + to_string(row)).value(student.getId());
      ws.cell("B" + to_string(row)).value(student.getName());
      ws.cell("C" + to_string(row)).value(student.getAge());
      ws.cell("D" + to_string(row)).value(student.getGender());
      ws.cell("E" + to_string(row)).value("");
      ws.cell("F" + to_string(row)).value("");
      ws.cell("G" + to_string(row)).value("");
      row++;
    } else {
      for (auto& pair : subjects) {
        float score = pair.second;
        ws.cell("A" + to_string(row)).value(student.getId());
        ws.cell("B" + to_string(row)).value(student.getName());
        ws.cell("C" + to_string(row)).value(student.getAge());
        ws.cell("D" + to_string(row)).value(student.getGender());
        ws.cell("E" + to_string(row)).value(pair.first);
        ws.cell("F" + to_string(row)).value(score);
        ws.cell("G" + to_string(row)).value(getGrade(score));
        row++;
      }
    }
  }

  wb.save(filename);
  cout << "Successfully saved to Excel file ✅" << endl;
}

// ── Read ──────────────────────────────────────────────────────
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
  map<string, Student> studentMap;
  vector<string> idOrder;

  bool firstRow = true;
  for (auto row : ws.rows(false)) {
    if (firstRow) { firstRow = false; continue; }

    if (row[0].to_string().empty() ||
        row[1].to_string().empty() ||
        row[2].to_string().empty() ||
        row[3].to_string().empty()) continue;

    try {
      string id     = row[0].to_string();
      string name   = row[1].to_string();
      int    age    = stoi(row[2].to_string());
      string gender = row[3].to_string();

      if (studentMap.find(id) == studentMap.end()) {
        studentMap.emplace(id, Student(id, name, age, gender));
        idOrder.push_back(id);
      }

      if (row.length() > 4) {
        string subject  = row[4].to_string();
        string scoreStr = row.length() > 5 ? row[5].to_string() : "";
        if (!subject.empty() && !scoreStr.empty()) {
          try {
            float score = stof(scoreStr);
            studentMap.at(id).addSubject(subject, score);
          } catch (...) {}
        }
      }

    } catch (...) {
      cout << "Skipping bad data row ⚠️" << endl;
      continue;
    }
  }

  for (auto& id : idOrder) {
    students.push_back(studentMap.at(id));
  }

  return students;
}