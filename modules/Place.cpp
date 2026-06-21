#include "Place.h"
#include <iostream>
using namespace std;

int Place::totalPlaces = 0;

Place::Place() : id(0), name(""), city(""), type(""), description(""), rating(0), visitCount(0) {}

Place::Place(int i, string n, string c, string t, string d, int r)
    : id(i), name(n), city(c), type(t), description(d), rating(r), visitCount(0) {
    totalPlaces++;
}

void Place::displayInfo() {
    cout << "ID: " << id << " | Name: " << name << " | City: " << city
         << " | Type: " << type << "\nDescription: " << description
         << "\nRating: " << rating << "/5 | Visits: " << visitCount << endl;
}

