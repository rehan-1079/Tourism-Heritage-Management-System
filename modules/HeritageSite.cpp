#include "HeritageSite.h"
#include <iostream>
using namespace std;

HeritageSite::HeritageSite() : Place(), builtYear(""), unescoStatus("") {}

HeritageSite::HeritageSite(int i, string n, string c, string d, int r, string y, string u)
    : Place(i, n, c, "Heritage", d, r), builtYear(y), unescoStatus(u) {}

void HeritageSite::displayInfo() {
    Place::displayInfo();
    cout << "Built Year: " << builtYear << " | UNESCO Status: " << unescoStatus << endl;
}
