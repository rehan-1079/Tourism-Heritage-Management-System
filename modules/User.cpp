#include "User.h"
#include <iostream>
using namespace std;

int User::totalUsers = 0;

User::User() : id(0), role(""), username(""), password(""), email(""), status("Active") {}

User::User(int i, string r, string u, string p, string e)
    : id(i), role(r), username(u), password(p), email(e), status("Active") {
    totalUsers++;
}

void User::displayInfo() {
    cout << "ID: " << id << " | Role: " << role << " | Username: " << username
         << " | Email: " << email << " | Status: " << status << endl;
}
