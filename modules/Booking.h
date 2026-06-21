#ifndef BOOKING_H
#define BOOKING_H

#include <string>
using namespace std;

class Booking {
private:
    int id;
    int touristId;
    int tourId;
    string bookingDate;
    string status;
    static int totalBookings;
public:
    Booking();
    Booking(int i, int tId, int tourId, string date);
    void displayInfo();

    void cancelBooking() { 
        status = "Cancelled"; 
    }

    int getId() { 
        return id; 
    }

    int getTouristId() { 
        return touristId; 
    }

    int getTourId() { 
        return tourId; 
    }

    string getStatus() { 
        return status; 
    }

    static int getTotalBookings() { 
        return totalBookings; 
    }

    static void incrementBookings() { 
        totalBookings++; 
    }

    string getDateBooked() const { 
        return bookingDate; 
    }

};

#endif
