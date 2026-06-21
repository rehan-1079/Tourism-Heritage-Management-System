#ifndef HERITAGESITE_H
#define HERITAGESITE_H

#include "Place.h"

class HeritageSite : public Place {
private:
    string builtYear;
    string unescoStatus;
public:
    HeritageSite();
    HeritageSite(int i, string n, string c, string d, int r, string y, string u);
    void displayInfo() override;
};

#endif
