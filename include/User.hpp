#pragma once
#include <string>
using namespace std;

class User {
private:
  string username;
  string password;
  string role;

public:
  User(string username, string password, string role);

  string getUsername() const;
  string getPassword() const;
  string getRole()     const;
};
