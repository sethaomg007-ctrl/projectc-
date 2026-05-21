#pragma once
#include <vector>
#include "User.hpp"
using namespace std;

// Global logged-in user
extern User* loggedInUser;

// Predefined user database
extern vector<User> userDatabase;

// Login and logout functions
bool login();
void logout();
