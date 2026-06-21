#include "Tour.h"
#include <iostream>
using namespace std;

int Tour::totalTours = 0;

Tour::Tour() : id(0), name(""), guideId(-1), startDate(""), endDate(""), status("Upcoming"), bookingCount(0) {}

Tour::Tour(int i, string n, int g, string sd, string ed)
    : id(i), name(n), guideId(g), startDate(sd), endDate(ed), status("Upcoming"), bookingCount(0) {
    totalTours++;
}

void Tour::addPlace(int placeId) {
    placeIds.insert(placeId);
}

void Tour::displayInfo() {
    cout << "Tour ID: " << id << " | Name: " << name << " | Guide ID: " << guideId
         << "\nDates: " << startDate << " to " << endDate
         << " | Status: " << status << " | Bookings: " << bookingCount << endl;
}
