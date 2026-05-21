#include "AuthManager.hpp"
#include <iostream>
#include <tabulate/table.hpp>
using namespace std;
using namespace tabulate;

// Define globals here (declared extern in header)
User* loggedInUser = nullptr;

vector<User> userDatabase = {
    User("admin",   "admin123",   "admin"),
    User("student", "student123", "student"),
    User("teacher", "teacher123", "teacher")
};

bool login() {
  system("clear");

  Table banner;
  banner.add_row({"Student Management System"});
  banner[0].format()
      .font_style({FontStyle::bold})
      .font_color(Color::blue);
  cout << banner << endl;

  cout << "====== Login ======" << endl;
  string username, password;
  cout << "Username: "; cin >> username;
  cout << "Password: "; cin >> password;

  for (auto& user : userDatabase) {
    if (user.getUsername() == username &&
        user.getPassword() == password) {
      loggedInUser = &user;
      cout << "Login successful!! ✅" << endl;
      return true;
    }
  }
  cout << "Invalid username or password!! ❌" << endl;
  return false;
}

void logout() {
  cout << "Logging out " << loggedInUser->getUsername()
       << "... 👋" << endl;
  loggedInUser = nullptr;
}
