#include "Booking.h"
#include <iostream>
using namespace std;

int Booking::totalBookings = 0;

Booking::Booking() : id(0), touristId(0), tourId(0), bookingDate(""), status("Confirmed") {}

Booking::Booking(int i, int tId, int tourI, string date)
    : id(i), touristId(tId), tourId(tourI), bookingDate(date), status("Confirmed") {
    totalBookings++;
}

void Booking::displayInfo() {
    cout << "Booking ID: " << id << " | Tourist ID: " << touristId
         << " | Tour ID: " << tourId << " | Date: " << bookingDate
         << " | Status: " << status << endl;
}
