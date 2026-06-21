#include "Guide.h"
#include <iostream>
using namespace std;

Guide::Guide() : User(), specialization(""), toursAssigned(0) {}

Guide::Guide(int i, string u, string p, string e, string s)
    : User(i, "Guide", u, p, e), specialization(s), toursAssigned(0) {}

void Guide::displayInfo() {
    User::displayInfo();
    cout << "Specialization: " << specialization << " | Tours Assigned: " << toursAssigned << endl;
}
