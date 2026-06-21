#include "Admin.h"
#include <iostream>
using namespace std;

Admin::Admin() : User() {}

Admin::Admin(int i, string u, string p, string e)
    : User(i, "Admin", u, p, e) {}

void Admin::displayInfo() {
    User::displayInfo();
    cout << " ADMIN PRIVILEGES " << endl;
}
